
#include <gtest/gtest.h>

#include <array>
#include <memory>
#include <cstdint>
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
    void checkbytes(const uint8_t* buffer, const std::vector<uint8_t>& testData, const uint8_t offset, const uint8_t count)
    {
        for (uint8_t i = 0; i < count; i++) {
            ASSERT_EQ(buffer[i + offset], testData[i]);
        }
    }

    void makeDefaultDataForLink(LinkLayer& link)
    {
        link.macSrc = toBytes<MAC_BYTES>({ 0x00, 0x11, 0x22, 0x33, 0x44, 0x55 });
        link.macDst = toBytes<MAC_BYTES>({ 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF });
        link.ethType = EthTypeVal.at(EthType::IPV4);
    }

    void makeDefaultDataForIPv4(InternetLayer& internet, uint8_t protocol)
    {
        internet.ttl = 64;
        internet.v4 = std::make_unique<V4>(V4{ .ipSrc = 0xC0A8010A, .ipDst = 0xC0A80114 }); // 192.168.1.10 -> 192.168.1.20
        internet.protocol = protocol;
    }

    void makeDefaultDataForTCP(TransportData& transport)
    {
        transport.protocol = TransportProtocol::TCP;
        transport.portSrc = 1234;
        transport.portDst = 80;

        transport.tcp = std::make_unique<TransportDataTCP>();
        transport.tcp->seqNum = 1000;
        transport.tcp->ackNum = 0;
    }

    PacketData makeDefaultPacketV4TCP()
    {
        PacketData packet;

        packet.link = std::make_unique<LinkLayer>();
        makeDefaultDataForLink(*packet.link);

        packet.internet = std::make_unique<InternetLayer>();
        makeDefaultDataForIPv4(*packet.internet, ProtocolVal.at(Protocol::TCP));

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

    constexpr uint8_t VERSION_IHL = 1;
    constexpr uint8_t DSCP_ECN = 1;
    constexpr uint8_t TOTAL_LENGTH = 2;
    constexpr uint8_t ID = 2;
    constexpr uint8_t FLAGS_FRAG_OFF = 2;
    constexpr uint8_t TTL = 1;
    constexpr uint8_t PROTOCOL = 1;
    constexpr uint8_t CHECKSUM = 2;
    constexpr uint8_t IP_SRC = 4;
    constexpr uint8_t IP_DST = 4;

    checkbytes(buf, { 0x45 }, ethHdrOffset, VERSION_IHL);
    checkbytes(buf, { 0x00 }, ethHdrOffset + 1, DSCP_ECN);
    checkbytes(buf, { 0x00, 0x8C }, ethHdrOffset + 2, TOTAL_LENGTH);
    checkbytes(buf, { 0x00, 0x00 }, ethHdrOffset + 4, ID);
    checkbytes(buf, { 0x00, 0x00 }, ethHdrOffset + 6, FLAGS_FRAG_OFF);
    checkbytes(buf, { 0x40 }, ethHdrOffset + 8, TTL);
    checkbytes(buf, { 0x06 }, ethHdrOffset + 9, PROTOCOL);
    checkbytes(buf, { 0xF6, 0xFD }, ethHdrOffset + 10, CHECKSUM);
    checkbytes(buf, { 0xC0, 0xA8, 0x01, 0x0A }, ethHdrOffset + 12, IP_SRC);
    checkbytes(buf, { 0xC0, 0xA8, 0x01, 0x14 }, ethHdrOffset + 16, IP_DST);
}


TEST(CreatePacketTest, Transport_TCP_Header)
{
    const auto packetData = makeDefaultPacketV4TCP();
    const auto [buffer, size] = createPacket(packetData);
    const uint8_t* buf = buffer.get();
    constexpr unsigned int offset = LINK_HDR_SIZE + IP_HDR_DEFAULT_SIZE;

    constexpr uint8_t PORT_SRC = 2;
    constexpr uint8_t PORT_DST = 2;
    constexpr uint8_t SEQ_NUM = 4;
    constexpr uint8_t ACK_NUM = 4;

    checkbytes(buf, { 0x04, 0xD2 }, offset, PORT_SRC);
    checkbytes(buf, { 0x00, 0x50 }, offset + 2, PORT_DST);
    checkbytes(buf, { 0x00, 0x00, 0x03, 0xE8 }, offset + 4, SEQ_NUM);
    checkbytes(buf, { 0x00, 0x00, 0x00, 0x00 }, offset + 8, ACK_NUM);
}

