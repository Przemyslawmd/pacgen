
#pragma once

#include <array>
#include <cstdint>
#include <map>
#include <string_view>


constexpr unsigned int MAC_BYTES = 6;
constexpr unsigned int LINK_HDR_SIZE = 14;

constexpr std::string_view KEY_LINK_MAC_SRC = "MAC_SRC";
constexpr std::string_view KEY_LINK_MAC_DST = "MAC_DST";
constexpr std::string_view KEY_LINK_ETH_TYPE = "ETH_TYPE";


enum class EthType
{
    IPV4,
    IPV6,
    ARP,
    IEEE_802_1AD,
};


inline const std::map<EthType, uint16_t> EthTypeVal
{
    { EthType::IPV4,         0x0800 },
    { EthType::IPV6,         0x86DD },
    { EthType::ARP,          0x0806 },
    { EthType::IEEE_802_1AD, 0x88A8 }
};


struct LinkLayer
{
    std::array<std::byte, MAC_BYTES> macSrc;
    std::array<std::byte, MAC_BYTES> macDst;
    uint16_t ethType;
};

