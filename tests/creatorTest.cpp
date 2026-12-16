
#include <gtest/gtest.h>

#include <array>
#include <memory>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "utilsTests.h"

#include "defines/packetData.h"
#include "defines/layer/link.h"
#include "defines/layer/internet.h"
#include "defines/layer/transport.h"
#include "cretator.h"


namespace
{
    // Bytes of the buffer in range [offset, offset + count)
    std::vector<uint8_t> bytesAt(const char* buffer, size_t offset, size_t count)
    {
        const auto* p = reinterpret_cast<const uint8_t*>(buffer) + offset;
        return { p, p + count };
    }

    uint16_t be16At(const char* buffer, size_t offset)
    {
        const auto b = bytesAt(buffer, offset, 2);
        return static_cast<uint16_t>((b[0] << 8) | b[1]);
    }


    void makeDefaultDataForLink(LinkLayer& link)
    {
        link.macSrc = toBytes<MAC_BYTES>({ 0x00, 0x11, 0x22, 0x33, 0x44, 0x55 });
        link.macDst = toBytes<MAC_BYTES>({ 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF });
        link.ethType = EthTypeVal.at(EthType::IPV4);
    }


    void makeDefaultDataForIPv4(InternetLayer& internet)
    {
        internet.ver = VER_IP_V4;
        internet.ttl = 64;
        internet.v4 = std::make_unique<V4>(V4{ .ipSrc = 0xC0A8010A, .ipDst = 0xC0A80114 }); // 192.168.1.10 -> 192.168.1.20
    }


    void makeDefaultDataForTCP(TransportData& transport)
    {
        transport.protocol = TransportProtocol::TCP;
        transport.portSrc = 1234;
        transport.portDst = 80;
        transport.tcp = std::make_unique<TransportDataTCP>();
    }


    PacketData makeDefaultPacketV4TCP()
    {
        PacketData packet;

        packet.link = std::make_unique<LinkLayer>();
        makeDefaultDataForLink(*packet.link);

        packet.internet = std::make_unique<InternetLayer>();
        makeDefaultDataForIPv4(*packet.internet);

        packet.transport = std::make_unique<TransportData>();
        makeDefaultDataForTCP(*packet.transport);

        packet.app = std::make_unique<std::vector<uint8_t>>();
        return packet;
    }
}


TEST(CreatePacketTest, EthernetHeader)
{
    const auto packetData = makeDefaultPacketV4TCP();
    const auto [buffer, size] = createPacket(packetData);
    const char* buf = buffer.get();

    EXPECT_EQ(bytesAt(buf, 0, 6), (std::vector<uint8_t>{ 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }));  // dst
    EXPECT_EQ(bytesAt(buf, 6, 6), (std::vector<uint8_t>{ 0x00, 0x11, 0x22, 0x33, 0x44, 0x55 }));  // src
    EXPECT_EQ(be16At(buf, 12), 0x0800);
}


