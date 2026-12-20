
#pragma once

#include <array>
#include <arpa/inet.h>
#include <cstring>
#include <linux/if_ether.h>
#include <memory>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <tuple>

#include "defines/layer/internet.h"
#include "defines/layer/transport.h"


inline unsigned short calculateCRC(unsigned short *ptr, int nbytes) {
    long sum = 0;
    unsigned short oddByte;
    short crc;

    while (nbytes > 1) {
        sum += *ptr++;
        nbytes -= 2;
    }
    if (nbytes == 1) {
        oddByte = 0;
        *((unsigned char* )&oddByte) = *(unsigned char *)ptr;
        sum += oddByte;
    }

    sum = (sum >> 16) + (sum & 0xffff);
    sum = sum + (sum >> 16);
    return static_cast<short>(~sum);
}


inline void createTransportTCP(uint8_t* buffer, const TransportData& data, const size_t payloadSize)
{
    auto* const tcp = reinterpret_cast<tcphdr*>(buffer + sizeof(ethhdr) + sizeof(iphdr));
    tcp->source = htons(data.portSrc);
    tcp->dest = htons(data.portDst);
    tcp->window = htons(sizeof(tcphdr) + payloadSize);
    tcp->check = 0;
}


inline void createTransportUDP(uint8_t* buffer, const TransportData& data, const size_t payloadSize)
{
    auto* const udp = reinterpret_cast<udphdr*>(buffer + sizeof(ethhdr) + sizeof(iphdr));
    udp->source = htons(data.portSrc);
    udp->dest = htons(data.portDst);
    udp->len = htons(sizeof(udphdr) + payloadSize);
    udp->check = 0;
    size_t dataSize = data.udp->dataSize.has_value() ? data.udp->dataSize.value() : UDP_HEADER_SIZE + payloadSize;
    udp->len = htons(dataSize);
}


inline std::tuple<std::unique_ptr<uint8_t[]>, int> createPacket(const PacketData& packet)
{
    auto buffer = std::make_unique<uint8_t[]>(1522);

    auto* const eth = reinterpret_cast<ethhdr*>(buffer.get());
    const auto& link = *packet.link;
    memcpy(eth->h_source, link.macSrc.data(), MAC_BYTES);
    memcpy(eth->h_dest, link.macDst.data(), MAC_BYTES);
    eth->h_proto = htons(link.ethType);

    auto* const iph = reinterpret_cast<iphdr*>(buffer.get() + sizeof(ethhdr));
    const auto& internet = *packet.internet;
    iph->ihl = IP_HDR_LEN_IN_WORDS_DEFAULT;
    iph->version = internet.ver;
    iph->ttl = internet.ttl;
    iph->saddr = htonl(internet.v4->ipSrc);
    iph->daddr = htonl(internet.v4->ipDst);

    uint8_t* const data = buffer.get() + sizeof(ethhdr) + sizeof(iphdr) + sizeof(udphdr);

    memcpy(data, packet.app->data(), packet.app->size());
    size_t payloadSize = packet.app->size();

    iph->tos = 0;
    iph->tot_len = htons(sizeof(iphdr) + sizeof(udphdr) + payloadSize);
    iph->id = htons(54321);
    iph->frag_off = 0;

    iph->protocol = IPPROTO_UDP;
    // Zero before CRC calculation
    iph->check = 0;
    iph->check = calculateCRC((unsigned short *)iph, sizeof(iphdr));

    const auto& transport = *packet.transport;
    if (transport.protocol == TransportProtocol::TCP) {
        createTransportTCP(buffer.get(), transport, payloadSize);
    }
    else {
        createTransportUDP(buffer.get(), transport, payloadSize);
    }

    int totalSize = sizeof(struct ethhdr) + sizeof(struct iphdr) + sizeof(struct udphdr) + payloadSize;
    return { std::move(buffer), totalSize };
}

