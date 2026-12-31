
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


    void checkbytes(const uint8_t* buffer, const std::vector<uint8_t>& testData, const size_t offset, const size_t count)
    {
        for (size_t i = 0; i < count; i++) {
            ASSERT_EQ(buffer[i + offset], testData[i]);
        }
    }

    void makeDefaultDataForLink(LinkLayer& link)
    {
        link.macSrc = toBytes<MAC_BYTES>({ 0x00, 0x11, 0x22, 0x33, 0x44, 0x55 });
        link.macDst = toBytes<MAC_BYTES>({ 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF });
        link.ethType = EthTypeVal.at(EthType::IPV4);
    }

    void makeDefaultDataForIPv4(InternetLayer& internet)
    {
        internet.ttl = 64;
        internet.v4 = std::make_unique<V4>(V4{ .ipSrc = 0xC0A8010A, .ipDst = 0xC0A80114 }); // 192.168.1.10 -> 192.168.1.20
        internet.protocol = ProtocolVal.at(Protocol::TCP);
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

        packet.app = std::make_unique<std::vector<uint8_t>>(100);
        return packet;
    }
}


TEST(CreatePacketTest, EthernetHeader)
{
    const auto packetData = makeDefaultPacketV4TCP();
    const auto [buffer, size] = createPacket(packetData);
    const uint8_t* buf = buffer.get();

    checkbytes(buf, { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, LINK_MAC_DST_POS, LINK_MAC_DST_SIZE);
    checkbytes(buf, { 0x00, 0x11, 0x22, 0x33, 0x44, 0x55 }, LINK_MAC_SRC_POS, LINK_MAC_SRC_SIZE);
    checkbytes(buf, { 0x08, 0x00 }, LINK_ETH_TYPE_POS, LINK_ETH_TYPE_SIZE);
}


TEST(CreatePacketTest, Internet_4_Header)
{
    const auto packetData = makeDefaultPacketV4TCP();
    const auto [buffer, size] = createPacket(packetData);
    const uint8_t* buf = buffer.get();
    constexpr unsigned int ethHdrOffset = LINK_HDR_SIZE;

    ASSERT_EQ(buffer[ethHdrOffset], 0x45);
    ASSERT_EQ(buffer[ethHdrOffset + 1], 0x00);

    checkbytes(buf, { 0x00, 0x8C }, ethHdrOffset + 2, 2);
}

