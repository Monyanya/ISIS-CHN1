#include "config.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <unistd.h>

namespace {
constexpr unsigned seed = 42;
constexpr int runs = 10000;

struct InvalidCase {
    const char* line;
    const char* diagnostic;
};

constexpr InvalidCase invalid[] = {
    {"payload_size=1401", "outside [1, 1400]"},
    {"process_iters=0", "outside [1, 10000000]"},
    {"spin=maybe", "expected 0/1/true/false"},
    {"csv_every 50", "expected key=value"},
    {"unknown_key=42", "unknown config key"},
};

void check(const char* path, std::mt19937& rng, int index) {
    const int size = std::uniform_int_distribution<int>(1, 1400)(rng);
    const int passes = std::uniform_int_distribution<int>(1, 32)(rng);
    const int step = std::uniform_int_distribution<int>(1, 1000)(rng);
    const bool spin = rng() % 2;
    const std::string flag = spin ? (rng() % 2 ? "YES" : "1") : (rng() % 2 ? "off" : "0");
    const std::string key = rng() % 2 ? "payload_size" : "chain-payload-size";
    const std::string sep = rng() % 2 ? "=" : " = ";
    std::array<std::string, 5> lines = {
        "node_count=3", key + sep + std::to_string(size),
        "process_iters" + sep + std::to_string(passes),
        "csv_every" + sep + std::to_string(step), "SPIN" + sep + flag
    };
    std::shuffle(lines.begin(), lines.end(), rng);


    const bool reject = index % 2 != 0;
    const auto& error = invalid[(index / 2) % std::size(invalid)];
    std::ofstream file;
    file.exceptions(std::ios::failbit | std::ios::badbit);
    file.open(path);
    file << "# CHN1\n\n";
    for (const auto& line : lines) {
        file << line << (rng() % 2 ? " # comment\n" : "\r\n");
    }
    if (reject) file << error.line << '\n';
    file.close();

    comm_poc::Config cfg;
    try {
        cfg = comm_poc::load_config(path);
    } catch (const std::runtime_error& e) {
        const std::string message = e.what();
        if (reject && message.find(":8: ") != std::string::npos &&
            message.find(error.diagnostic) != std::string::npos) return;
        throw;
    }
    if (reject) throw std::runtime_error("invalid setting accepted");
    if (cfg.node_count != 3 || !cfg.node_count_set || cfg.chain_payload_size != size ||
        cfg.process_iters != passes || cfg.csv_every != step || cfg.spin != spin) {
        throw std::runtime_error("parsed values differ from generated values");
    }
}
}

int main() {
    char path[] = "/tmp/chn1-config-XXXXXX";
    const int fd = mkstemp(path);
    if (fd < 0) {
        std::perror("mkstemp");
        return 1;
    }
    close(fd);
    std::mt19937 rng(seed);
    for (int i = 0; i < runs; ++i) {
        try {
            check(path, rng, i);
        } catch (const std::exception& e) {
            std::cerr << "seed=" << seed << " case=" << i << " input=" << path
                      << " error=" << e.what() << '\n';
            return 1;
        }
    }
    std::remove(path);
    std::cout << "config_fuzz PASS seed=" << seed << " runs=" << runs
              << " accepted=" << runs / 2 << " rejected=" << runs / 2 << '\n';
}
