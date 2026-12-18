#pragma once

#include <cstddef>
#include <cstdint>

namespace comm_poc {

constexpr std::size_t kChainDataMax = 1400;



void fill_chain_data(uint32_t cycle_id, std::size_t len, uint8_t* out);




uint64_t chain_process(const uint8_t* data, std::size_t len, uint64_t seed,
                       int iterations);


uint64_t chain_fold_partials(const uint64_t* partials, std::size_t count);


uint64_t chain_final(const uint8_t* data, std::size_t len, const uint64_t* partials,
                     std::size_t count, int iterations);


uint64_t chain_combine(const uint8_t* data, std::size_t len, uint64_t result2,
                       int iterations);

}
