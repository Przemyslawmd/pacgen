
#pragma once

#include <array>


template <unsigned int N>
constexpr std::array<std::byte, N> toBytes(const std::array<uint8_t, N>& in)
{
    std::array<std::byte, N> out {};
    for (unsigned int i = 0; i < N; i++) {
        out[i] = static_cast<std::byte>(in[i]);
    }
    return out;
}

