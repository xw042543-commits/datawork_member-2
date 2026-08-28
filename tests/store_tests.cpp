#include "ledgerkv/store.hpp"

#include <atomic>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

namespace {

class TemporaryWal {
public:
    TemporaryWal()
        : path_(std::filesystem::temp_directory_path() /
                ("ledgerkv-test-" + std::to_string(
                                        std::chrono::steady_clock::now().time_since_epoch().count()) +
                 ".wal")) {}

    ~TemporaryWal() {
        std::error_code ignored;
        std::filesystem::remove(path_, ignored);
        std::filesystem::remove(path_.string() + ".compact", ignored);
    }

    const std::filesystem::path& path() const { return path_; }

private:
    std::filesystem::path path_;
};

void require(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void basic_operations() {
    TemporaryWal wal;
    ledgerkv::Store store(wal.path());
    store.put("language", "C++20");
    require(store.get("language") == "C++20", "put/get failed");
    store.put("language", "modern C++");
    require(store.get("language") == "modern C++", "update failed");
    require(store.erase("language"), "delete failed");
    require(!store.get("language"), "deleted key remained visible");
    require(!store.erase("missing"), "missing delete should return false");
}

void recovery() {
    TemporaryWal wal;
    {
        ledgerkv::Store store(wal.path());
        store.put("region", "Malaysia");
        store.put("role", "software engineer");
        store.erase("region");
    }
    {
        ledgerkv::Store restored(wal.path());
        require(!restored.get("region"), "deleted key recovered");
        require(restored.get("role") == "software engineer", "value was not recovered");
        require(restored.stats().recovered_records == 3, "unexpected recovery count");
    }
}

void truncated_tail_recovery() {
    TemporaryWal wal;
    {
        ledgerkv::Store store(wal.path());
        store.put("stable", "record");
    }
    {
        std::ofstream output(wal.path(), std::ios::binary | std::ios::app);
        const char partial_record[]{'L', 'K', 'V'};
        output.write(partial_record, sizeof(partial_record));
    }

    ledgerkv::Store restored(wal.path());
    require(restored.get("stable") == "record", "valid data was lost after a truncated tail");
    require(restored.stats().recovered_records == 1, "partial WAL record was replayed");
}

void expiration() {
    using namespace std::chrono_literals;
    TemporaryWal wal;
    ledgerkv::Store store(wal.path(), 10ms);
    store.put("session", "temporary", 35ms);
    require(store.get("session") == "temporary", "TTL value missing too early");
    std::this_thread::sleep_for(60ms);
    require(!store.get("session"), "expired value remained visible");
    require(store.size() == 0, "expired value counted in size");
}

void compaction() {
    TemporaryWal wal;
    std::uintmax_t before{};
    {
        ledgerkv::Store store(wal.path());
        for (int version = 0; version < 50; ++version) {
            store.put("config", "version-" + std::to_string(version));
        }
        store.put("keep", "yes");
        store.put("remove", "no");
        store.erase("remove");
        before = std::filesystem::file_size(wal.path());
        store.compact();
        require(std::filesystem::file_size(wal.path()) < before, "compaction did not shrink WAL");
    }
    ledgerkv::Store restored(wal.path());
    require(restored.get("config") == "version-49", "latest value lost during compaction");
    require(restored.get("keep") == "yes", "live key lost during compaction");
    require(restored.size() == 2, "compacted store has wrong size");
}

void concurrent_writes() {
    TemporaryWal wal;
    ledgerkv::Store store(wal.path());
    constexpr int thread_count = 6;
    constexpr int keys_per_thread = 150;
    std::vector<std::thread> workers;

    for (int worker = 0; worker < thread_count; ++worker) {
        workers.emplace_back([worker, &store] {
            for (int index = 0; index < keys_per_thread; ++index) {
                const auto key = "worker-" + std::to_string(worker) + "-" + std::to_string(index);
                store.put(key, std::to_string(index));
            }
        });
    }
    for (auto& worker : workers) {
        worker.join();
    }

    require(store.size() == thread_count * keys_per_thread, "concurrent writes were lost");
    require(store.get("worker-4-149") == "149", "concurrent value mismatch");
}

void validation() {
    TemporaryWal wal;
    ledgerkv::Store store(wal.path());
    bool rejected_empty_key = false;
    try {
        store.put("", "value");
    } catch (const std::invalid_argument&) {
        rejected_empty_key = true;
    }
    require(rejected_empty_key, "empty key was accepted");

    bool rejected_ttl = false;
    try {
        store.put("key", "value", std::chrono::milliseconds{0});
    } catch (const std::invalid_argument&) {
        rejected_ttl = true;
    }
    require(rejected_ttl, "non-positive TTL was accepted");
}

}

int main() {
    const std::vector<std::pair<std::string, void (*)()>> tests{
        {"basic operations", basic_operations},
        {"WAL recovery", recovery},
        {"truncated WAL tail", truncated_tail_recovery},
        {"TTL expiration", expiration},
        {"WAL compaction", compaction},
        {"concurrent writes", concurrent_writes},
        {"input validation", validation},
    };

    for (const auto& [name, test] : tests) {
        try {
            test();
            std::cout << "[PASS] " << name << '\n';
        } catch (const std::exception& error) {
            std::cerr << "[FAIL] " << name << ": " << error.what() << '\n';
            return 1;
        }
    }
    std::cout << tests.size() << " tests passed\n";
}
