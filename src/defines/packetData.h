
#pragma once

#include <memory>
#include <vector>

#include "layer/internet.h"
#include "layer/link.h"
#include "layer/transport.h"


struct PacketData
{
    std::unique_ptr<LinkLayer> link;
    std::unique_ptr<InternetLayer> internet;
    std::unique_ptr<TransportData> transport;
    std::unique_ptr<std::vector<uint8_t>> app;
};

