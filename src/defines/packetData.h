
#pragma once

#include <memory>

#include "layer/internet.h"
#include "layer/link.h"
#include "layer/transport.h"


struct PacketData
{
    std::unique_ptr<LinkLayer> link;
    std::unique_ptr<InternetLayer> internet;
    std::unique_ptr<TransportData> transport;
};

