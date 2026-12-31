
#pragma once

#include <cstdint>
#include <optional>


constexpr unsigned int MAX_PORT = 65535;
constexpr unsigned int UDP_HEADER_SIZE = 8;
constexpr unsigned int TCP_HDR_DEFAULT_SIZE = 20;


enum class TransportProtocol
{
    TCP,
    UDP
};


struct TransportDataUDP
{
    std::optional<uint16_t> dataSize;
};


struct TransportDataTCP
{
    uint32_t seqNum;
    uint32_t ackNum;
    uint16_t window;
};


struct TransportData
{
    TransportProtocol protocol;

    uint16_t portSrc;
    uint16_t portDst;
    uint16_t checkSum;

    std::unique_ptr<TransportDataTCP> tcp;
    std::unique_ptr<TransportDataUDP> udp;
};

