#include "ledgerkv/store.hpp"

#include <array>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <system_error>
#include <utility>
#include <vector>

namespace ledgerkv {
namespace {

constexpr std::uint32_t record_magic = 0x4C4B5631;
constexpr std::uint32_t max_field_size = 16U * 1024U * 1024U;

template <typename T>
void write_value(std::ostream& output, const T& value) {
    output.write(reinterpret_cast<const char*>(&value), sizeof(T));
}

template <typename T>
bool read_value(std::istream& input, T& value) {
    input.read(reinterpret_cast<char*>(&value), sizeof(T));
    return input.gcount() == static_cast<std::streamsize>(sizeof(T));
}

std::uint32_t checksum(std::uint8_t operation,
                       std::int64_t expiry,
                       const std::string& key,
                       const std::string& value) {
    std::uint32_t hash = 2166136261U;
    const auto consume = [&hash](const char* data, std::size_t size) {
        for (std::size_t index = 0; index < size; ++index) {
            hash ^= static_cast<unsigned char>(data[index]);
            hash *= 16777619U;
        }
    };

    consume(reinterpret_cast<const char*>(&operation), sizeof(operation));
    consume(reinterpret_cast<const char*>(&expiry), sizeof(expiry));
    consume(key.data(), key.size());
    consume(value.data(), value.size());
    return hash;
}

}

Store::Store(std::filesystem::path wal_path, std::chrono::milliseconds cleanup_interval)
    : wal_path_(std::move(wal_path)), cleanup_interval_(cleanup_interval) {
    if (wal_path_.empty()) {
        throw std::invalid_argument("WAL path cannot be empty");
    }
    if (cleanup_interval_ <= std::chrono::milliseconds::zero()) {
        throw std::invalid_argument("cleanup interval must be positive");
    }

    if (wal_path_.has_parent_path()) {
        std::filesystem::create_directories(wal_path_.parent_path());
    }
    recover();
    cleanup_thread_ = std::thread(&Store::cleanup_loop, this);
}

Store::~Store() {
    {
        std::lock_guard lock(cleanup_mutex_);
        stopping_ = true;
    }
    cleanup_cv_.notify_one();
    if (cleanup_thread_.joinable()) {
        cleanup_thread_.join();
    }
}

void Store::put(std::string key,
                std::string value,
                std::optional<std::chrono::milliseconds> ttl) {
    validate_key(key);
    if (value.size() > max_field_size) {
        throw std::invalid_argument("value exceeds 16 MiB limit");
    }
    if (ttl && *ttl <= std::chrono::milliseconds::zero()) {
        throw std::invalid_argument("TTL must be positive");
    }

    const auto expiry = ttl ? now_ms() + ttl->count() : 0;
    std::lock_guard wal_lock(wal_mutex_);
    std::unique_lock data_lock(data_mutex_);
    append_record(Operation::put, key, value, expiry, wal_path_);
    entries_.insert_or_assign(std::move(key), Entry{std::move(value), expiry});
    ++writes_;
}

std::optional<std::string> Store::get(const std::string& key) const {
    std::shared_lock lock(data_mutex_);
    const auto found = entries_.find(key);
    if (found == entries_.end() || is_expired(found->second, now_ms())) {
        return std::nullopt;
    }
    return found->second.value;
}

bool Store::erase(const std::string& key) {
    validate_key(key);
    std::lock_guard wal_lock(wal_mutex_);
    std::unique_lock data_lock(data_mutex_);
    const auto found = entries_.find(key);
    if (found == entries_.end() || is_expired(found->second, now_ms())) {
        return false;
    }
    append_record(Operation::erase, key, {}, 0, wal_path_);
    entries_.erase(found);
    ++deletes_;
    return true;
}

std::size_t Store::size() const {
    const auto now = now_ms();
    std::shared_lock lock(data_mutex_);
    std::size_t total = 0;
    for (const auto& [key, entry] : entries_) {
        static_cast<void>(key);
        if (!is_expired(entry, now)) {
            ++total;
        }
    }
    return total;
}

StoreStats Store::stats() const {
    return StoreStats{
        size(), writes_.load(), deletes_.load(), expired_.load(), recovered_records_.load()};
}

void Store::compact() {
    std::lock_guard wal_lock(wal_mutex_);
    std::unique_lock data_lock(data_mutex_);

    const auto now = now_ms();
    for (auto iterator = entries_.begin(); iterator != entries_.end();) {
        if (is_expired(iterator->second, now)) {
            iterator = entries_.erase(iterator);
            ++expired_;
        } else {
            ++iterator;
        }
    }

    auto temporary = wal_path_;
    temporary += ".compact";
    {
        std::ofstream reset(temporary, std::ios::binary | std::ios::trunc);
        if (!reset) {
            throw std::runtime_error("cannot create compacted WAL");
        }
    }
    try {
        for (const auto& [key, entry] : entries_) {
            append_record(Operation::put, key, entry.value, entry.expires_at_ms, temporary);
        }
        std::filesystem::rename(temporary, wal_path_);
    } catch (...) {
        std::error_code ignored;
        std::filesystem::remove(temporary, ignored);
        throw;
    }
}

std::int64_t Store::now_ms() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::system_clock::now().time_since_epoch())
        .count();
}

void Store::validate_key(const std::string& key) {
    if (key.empty()) {
        throw std::invalid_argument("key cannot be empty");
    }
    if (key.size() > max_field_size) {
        throw std::invalid_argument("key exceeds 16 MiB limit");
    }
}

bool Store::is_expired(const Entry& entry, std::int64_t now) {
    return entry.expires_at_ms != 0 && entry.expires_at_ms <= now;
}

void Store::recover() {
    if (!std::filesystem::exists(wal_path_)) {
        return;
    }

    std::ifstream input(wal_path_, std::ios::binary);
    if (!input) {
        throw std::runtime_error("cannot open WAL for recovery");
    }

    while (true) {
        std::uint32_t magic{};
        input.read(reinterpret_cast<char*>(&magic), sizeof(magic));
        if (input.gcount() == 0) {
            break;
        }
        if (input.gcount() != static_cast<std::streamsize>(sizeof(magic))) {
            break;
        }

        std::uint8_t operation{};
        std::uint32_t key_size{};
        std::uint32_t value_size{};
        std::int64_t expiry{};
        std::uint32_t expected_checksum{};
        if (magic != record_magic || !read_value(input, operation) ||
            !read_value(input, key_size) || !read_value(input, value_size) ||
            !read_value(input, expiry) || !read_value(input, expected_checksum)) {
            if (magic != record_magic) {
                throw std::runtime_error("invalid WAL record header");
            }
            break;
        }
        if (key_size == 0 || key_size > max_field_size || value_size > max_field_size) {
            throw std::runtime_error("invalid WAL field size");
        }

        std::string key(key_size, '\0');
        std::string value(value_size, '\0');
        input.read(key.data(), static_cast<std::streamsize>(key.size()));
        if (input.gcount() != static_cast<std::streamsize>(key.size())) {
            break;
        }
        input.read(value.data(), static_cast<std::streamsize>(value.size()));
        if (input.gcount() != static_cast<std::streamsize>(value.size())) {
            break;
        }
        if (checksum(operation, expiry, key, value) != expected_checksum) {
            throw std::runtime_error("WAL checksum mismatch");
        }

        if (operation == static_cast<std::uint8_t>(Operation::put)) {
            entries_.insert_or_assign(std::move(key), Entry{std::move(value), expiry});
        } else if (operation == static_cast<std::uint8_t>(Operation::erase)) {
            entries_.erase(key);
        } else {
            throw std::runtime_error("unknown WAL operation");
        }
        ++recovered_records_;
    }

    const auto now = now_ms();
    for (auto iterator = entries_.begin(); iterator != entries_.end();) {
        if (is_expired(iterator->second, now)) {
            iterator = entries_.erase(iterator);
        } else {
            ++iterator;
        }
    }
}

void Store::append_record(Operation operation,
                          const std::string& key,
                          const std::string& value,
                          std::int64_t expires_at_ms,
                          const std::filesystem::path& destination) const {
    std::ofstream output(destination, std::ios::binary | std::ios::app);
    if (!output) {
        throw std::runtime_error("cannot open WAL for writing");
    }

    const auto operation_value = static_cast<std::uint8_t>(operation);
    const auto key_size = static_cast<std::uint32_t>(key.size());
    const auto value_size = static_cast<std::uint32_t>(value.size());
    const auto record_checksum = checksum(operation_value, expires_at_ms, key, value);
    write_value(output, record_magic);
    write_value(output, operation_value);
    write_value(output, key_size);
    write_value(output, value_size);
    write_value(output, expires_at_ms);
    write_value(output, record_checksum);
    output.write(key.data(), static_cast<std::streamsize>(key.size()));
    output.write(value.data(), static_cast<std::streamsize>(value.size()));
    output.flush();
    if (!output) {
        throw std::runtime_error("failed to persist WAL record");
    }
}

void Store::cleanup_loop() {
    std::unique_lock lock(cleanup_mutex_);
    while (!cleanup_cv_.wait_for(lock, cleanup_interval_, [this] { return stopping_; })) {
        lock.unlock();
        purge_expired();
        lock.lock();
    }
}

void Store::purge_expired() {
    const auto now = now_ms();
    std::unique_lock lock(data_mutex_);
    for (auto iterator = entries_.begin(); iterator != entries_.end();) {
        if (is_expired(iterator->second, now)) {
            iterator = entries_.erase(iterator);
            ++expired_;
        } else {
            ++iterator;
        }
    }
}

}
