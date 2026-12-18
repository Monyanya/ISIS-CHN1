#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace comm_poc {

constexpr std::size_t kMaxPacketBytes = 2048;

struct RxDatagram {
    std::array<uint8_t, kMaxPacketBytes> data{};
    std::size_t len = 0;
    bool truncated = false;
};


class PacketTransport {
public:
    virtual ~PacketTransport() = default;


    virtual bool poll(int timeout_ms) = 0;


    virtual int receive(RxDatagram* out, int max_count) = 0;



    virtual void send_batch(const uint8_t* const* data,
                            const std::size_t* lengths, int count) = 0;

    virtual int fd() const = 0;
};

}
