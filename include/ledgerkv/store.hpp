#pragma once

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <filesystem>
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <string>
#include <thread>
#include <unordered_map>

namespace ledgerkv {

struct StoreStats {
    std::size_t live_keys{};
    std::uint64_t writes{};
    std::uint64_t deletes{};
    std::uint64_t expired{};
    std::uint64_t recovered_records{};
};

class Store {
public:
    explicit Store(std::filesystem::path wal_path,
                   std::chrono::milliseconds cleanup_interval = std::chrono::milliseconds{250});
    ~Store();

    Store(const Store&) = delete;
    Store& operator=(const Store&) = delete;

    void put(std::string key,
             std::string value,
             std::optional<std::chrono::milliseconds> ttl = std::nullopt);
    [[nodiscard]] std::optional<std::string> get(const std::string& key) const;
    bool erase(const std::string& key);
    [[nodiscard]] std::size_t size() const;
    [[nodiscard]] StoreStats stats() const;
    void compact();

private:
    struct Entry {
        std::string value;
        std::int64_t expires_at_ms{};
    };

    enum class Operation : std::uint8_t {
        put = 1,
        erase = 2
    };

    std::filesystem::path wal_path_;
    mutable std::shared_mutex data_mutex_;
    std::mutex wal_mutex_;
    std::unordered_map<std::string, Entry> entries_;

    std::atomic<std::uint64_t> writes_{0};
    std::atomic<std::uint64_t> deletes_{0};
    std::atomic<std::uint64_t> expired_{0};
    std::atomic<std::uint64_t> recovered_records_{0};

    std::chrono::milliseconds cleanup_interval_;
    std::mutex cleanup_mutex_;
    std::condition_variable cleanup_cv_;
    bool stopping_{false};
    std::thread cleanup_thread_;

    static std::int64_t now_ms();
    static void validate_key(const std::string& key);
    static bool is_expired(const Entry& entry, std::int64_t now);

    void recover();
    void append_record(Operation operation,
                       const std::string& key,
                       const std::string& value,
                       std::int64_t expires_at_ms,
                       const std::filesystem::path& destination) const;
    void cleanup_loop();
    void purge_expired();
};

}
