
#pragma once

#include <map>
#include <string>


enum class ErrorCode
{
    OK,

    CON_FILE,
    CON_STREAM,

    FILE_NO_MAC_STR,
    FILE_NO_MAC_DST,
    FILE_NO_ETH_TYPE,

    FILE_NO_IP_SRC,
    FILE_NO_IP_DST,
    FILE_NO_TTL,

    PAN_MAC_SRC,
    PAN_MAC_DST,
    PAN_IP4_SRC,
    PAN_IP4_DST,
    PAN_IP6_SRC,
    PAN_IP6_DST,
    PAN_TTL,
    PAN_TRANSPORT_PORT,

    SEN_SOCK_FAIL,
    SEN_SEND_ERROR,
};


using enum ErrorCode;
const std::map<ErrorCode, std::string> ErrorDesc
{
    { CON_STREAM, "Controller: File stream error" },
    { CON_FILE, "Controller: File read error" },

    { FILE_NO_MAC_STR, "File: No source MAC address in the file" },
    { FILE_NO_MAC_DST, "File: No destination MAC address in the file" },
    { FILE_NO_ETH_TYPE, "File: No Eth Type in the file" },

    { FILE_NO_IP_SRC, "File: No source IP in the file" },
    { FILE_NO_IP_DST, "File: No destination IP in the file" },
    { FILE_NO_TTL, "File: No TTL in the file" },

    { PAN_MAC_SRC, "Improper source MAC address, a proper pattern is XX:XX:XX:XX:XX:XX" },
    { PAN_MAC_DST, "Improper destination MAC address, a proper pattern is XX:XX:XX:XX:XX:XX" },
    { PAN_IP4_SRC, "Improper source IPv4 address" },
    { PAN_IP4_DST, "Improper destination IPv4 address" },
    { PAN_IP6_SRC, "Improper source IPv6 address" },
    { PAN_IP6_DST, "Improper destination IPv6 address" },
    { PAN_TTL, "Improper TTL value, it must be integer in range { 0 - 255 }" },
    { PAN_TRANSPORT_PORT, "Improper port value, it must be integer in range { 0 - 65535 }" },

    { SEN_SOCK_FAIL, "Sender: Socker error" },
    { SEN_SEND_ERROR, "Sender: Sending packet error" },
};

