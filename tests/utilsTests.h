
#pragma once

#include <array>

constexpr unsigned int LINK_MAC_DST_POS = 0;
constexpr unsigned int LINK_MAC_DST_SIZE = 6;

constexpr unsigned int LINK_MAC_SRC_POS = 6;
constexpr unsigned int LINK_MAC_SRC_SIZE = 6;

constexpr unsigned int LINK_ETH_TYPE_POS = 12;
constexpr unsigned int LINK_ETH_TYPE_SIZE = 2;


template <unsigned int N>
constexpr std::array<std::byte, N> toBytes(const std::array<uint8_t, N>& in)
{
    std::array<std::byte, N> out {};
    for (unsigned int i = 0; i < N; i++) {
        out[i] = static_cast<std::byte>(in[i]);
    }
    return out;
}

