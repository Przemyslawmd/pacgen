
#pragma once

#include <cstdint>


constexpr unsigned int MAX_PORT = 65535;


enum class TransportProtocol
{
    TCP,
    UDP
};


struct TransportDataUDP
{
    uint16_t dataLen;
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

