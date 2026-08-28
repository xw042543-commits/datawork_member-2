#include "ledgerkv/store.hpp"

#include <chrono>
#include <iostream>
#include <sstream>
#include <string>

namespace {

void print_help() {
    std::cout << "Commands:\n"
              << "  put <key> <value>\n"
              << "  putttl <key> <ttl_ms> <value>\n"
              << "  get <key>\n"
              << "  delete <key>\n"
              << "  size\n"
              << "  stats\n"
              << "  compact\n"
              << "  help\n"
              << "  exit\n";
}

std::string remaining_text(std::istringstream& input) {
    std::string value;
    std::getline(input >> std::ws, value);
    return value;
}

}

int main(int argc, char* argv[]) {
    const std::string path = argc > 1 ? argv[1] : "ledgerkv.wal";

    try {
        ledgerkv::Store store(path);
        std::cout << "LedgerKV opened " << path << '\n';
        print_help();

        for (std::string line; std::cout << "> " && std::getline(std::cin, line);) {
            std::istringstream input(line);
            std::string command;
            input >> command;
            try {
                if (command == "put") {
                    std::string key;
                    input >> key;
                    store.put(key, remaining_text(input));
                    std::cout << "OK\n";
                } else if (command == "putttl") {
                    std::string key;
                    long long ttl_ms{};
                    input >> key >> ttl_ms;
                    store.put(key, remaining_text(input), std::chrono::milliseconds{ttl_ms});
                    std::cout << "OK\n";
                } else if (command == "get") {
                    std::string key;
                    input >> key;
                    const auto value = store.get(key);
                    std::cout << (value ? *value : "(nil)") << '\n';
                } else if (command == "delete") {
                    std::string key;
                    input >> key;
                    std::cout << (store.erase(key) ? "1" : "0") << '\n';
                } else if (command == "size") {
                    std::cout << store.size() << '\n';
                } else if (command == "stats") {
                    const auto stats = store.stats();
                    std::cout << "keys=" << stats.live_keys << " writes=" << stats.writes
                              << " deletes=" << stats.deletes << " expired=" << stats.expired
                              << " recovered=" << stats.recovered_records << '\n';
                } else if (command == "compact") {
                    store.compact();
                    std::cout << "OK\n";
                } else if (command == "help") {
                    print_help();
                } else if (command == "exit" || command == "quit") {
                    break;
                } else if (!command.empty()) {
                    std::cout << "Unknown command. Type help.\n";
                }
            } catch (const std::exception& error) {
                std::cout << "ERROR: " << error.what() << '\n';
            }
        }
    } catch (const std::exception& error) {
        std::cerr << "LedgerKV failed: " << error.what() << '\n';
        return 1;
    }
}
