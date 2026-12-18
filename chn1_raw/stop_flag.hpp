#pragma once

#include <csignal>

namespace comm_poc {


inline volatile std::sig_atomic_t g_stop_requested = 0;

}
