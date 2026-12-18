#include "crash_test.hpp"

#include <cstdlib>

namespace comm_poc {

[[noreturn]] void crash_for_demo() {



    volatile int* null_pointer = nullptr;
    *null_pointer = 42;
    std::abort();
}

}
