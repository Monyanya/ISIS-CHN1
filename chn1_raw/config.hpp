#pragma once

#include <cstdint>
#include <optional>
#include <string>

namespace comm_poc {



constexpr uint8_t kMaxNodes = 10;

enum class Role {
    Node,
    Sender,
    Receiver,
};

const char* role_name(Role role);

struct Config {
    Role role = Role::Node;
    uint8_t node_id = 0;
    int node_count = 10;
    bool node_count_set = false;

    std::string group = "239.0.0.1";
    uint16_t port = 5000;
    std::string iface;

    int period_ms = 20;
    int duration_s = 5;
    int payload_bytes = 64;
    int drop_tx_every = 0;

    int ttl = 1;
    bool loop = true;

    bool busy_poll = false;
    int busy_poll_us = 50;

    int start_delay_ms = 500;
    std::optional<int64_t> start_at_ms;
    int stats_interval_ms = 1000;
    int drain_ms = 300;

    int rcvbuf = 4 * 1024 * 1024;
    int sndbuf = 1 * 1024 * 1024;


    int iterations = 100000;
    int warmup = 1000;
    int process_ms = 1;
    int exchange_timeout_ms = 50;
    int progress_every = 10000;
    std::string out_dir = "timing_out";
    std::string clock = "monotonic";
    bool use_ptp = false;


    int chain_role = 0;
    std::string transport = "af_packet";
    std::string peer_dir = "config";
    int chain_payload_size = 1024;
    int cpu = -1;
    int process_iters = 4;
    int cycle_timeout_us = 2000;
    int ready_timeout_ms = 3000;
    int csv_every = 50;
    bool stop_on_over_200us = true;
    bool spin = true;
    int rt_priority = 0;

    bool quiet = false;
    bool help = false;
    bool crash_test = false;
};



Config parse_cli(int argc, char** argv);



Config load_config(const std::string& path);


void apply_config_file(const std::string& path, Config& cfg);

void print_usage(const char* argv0);

}
