#include "ledgerkv/store.hpp"

#include <chrono>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

int main(int argc, char* argv[]) {
    const int thread_count = argc > 1 ? std::stoi(argv[1]) : 4;
    const int operations_per_thread = argc > 2 ? std::stoi(argv[2]) : 2500;
    if (thread_count <= 0 || operations_per_thread <= 0) {
        std::cerr << "thread and operation counts must be positive\n";
        return 1;
    }

    const auto wal = std::filesystem::temp_directory_path() / "ledgerkv-benchmark.wal";
    std::error_code ignored;
    std::filesystem::remove(wal, ignored);

    {
        ledgerkv::Store store(wal);
        std::vector<std::thread> workers;
        const auto started = std::chrono::steady_clock::now();
        for (int worker = 0; worker < thread_count; ++worker) {
            workers.emplace_back([worker, operations_per_thread, &store] {
                for (int index = 0; index < operations_per_thread; ++index) {
                    store.put("key-" + std::to_string(worker) + "-" + std::to_string(index),
                              "payload-" + std::to_string(index));
                }
            });
        }
        for (auto& worker : workers) {
            worker.join();
        }
        const auto elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - started);
        const auto operations = static_cast<long long>(thread_count) * operations_per_thread;
        std::cout << "threads       : " << thread_count << '\n'
                  << "writes        : " << operations << '\n'
                  << "elapsed       : " << std::fixed << std::setprecision(3) << elapsed.count()
                  << " s\n"
                  << "throughput    : " << static_cast<long long>(operations / elapsed.count())
                  << " writes/s\n"
                  << "persisted keys: " << store.size() << '\n';
    }

    std::filesystem::remove(wal, ignored);
}
