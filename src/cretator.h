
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


inline void createTransportTCP(char* buffer, const TransportData& data, const size_t payloadSize)
{
    auto* const tcp = reinterpret_cast<tcphdr*>(buffer + sizeof(ethhdr) + sizeof(iphdr));
    tcp->source = htons(data.portSrc);
    tcp->dest = htons(data.portDst);
    tcp->window = htons(sizeof(tcphdr) + payloadSize);
    tcp->check = 0;
}


inline void createTransportUDP(char* buffer, const TransportData& data, const size_t payloadSize)
{
    auto* const udp = reinterpret_cast<udphdr*>(buffer + sizeof(ethhdr) + sizeof(iphdr));
    udp->source = htons(data.portSrc);
    udp->dest = htons(data.portDst);
    udp->len = htons(sizeof(udphdr) + payloadSize);
    udp->check = 0;
}


inline std::tuple<std::unique_ptr<char[]>, int> createPacket(const LinkLayer& link,
                                                             const InternetLayer& internet,
                                                             const TransportData& transport,
                                                             const std::vector<uint8_t>& app)
{
    auto buffer = std::make_unique<char[]>(1522);

    auto* const eth = reinterpret_cast<ethhdr*>(buffer.get());
    memcpy(eth->h_source, link.macSrc.data(), MAC_BYTES);
    memcpy(eth->h_dest, link.macDst.data(), MAC_BYTES);
    eth->h_proto = htons(link.ethType);

    auto* const iph = reinterpret_cast<iphdr*>(buffer.get() + sizeof(ethhdr));
    iph->ihl = IP_HDR_LEN_IN_WORDS_DEFAULT;
    iph->version = internet.ver;
    iph->ttl = internet.ttl;
    iph->saddr = htonl(internet.v4->ipSrc);
    iph->daddr = htonl(internet.v4->ipDst);

    char* const data = buffer.get() + sizeof(ethhdr) + sizeof(iphdr) + sizeof(udphdr);

    memcpy(data, app.data(), app.size());
    size_t payloadLen = app.size();

    iph->tos = 0;
    iph->tot_len = htons(sizeof(iphdr) + sizeof(udphdr) + payloadLen);
    iph->id = htons(54321);
    iph->frag_off = 0;

    iph->protocol = IPPROTO_UDP;
    // Zero before CRC calculation
    iph->check = 0;
    iph->check = calculateCRC((unsigned short *)iph, sizeof(iphdr));

    if (transport.protocol == TransportProtocol::TCP) {
        createTransportTCP(buffer.get(), transport, payloadLen);
    }
    else {
        createTransportUDP(buffer.get(), transport, payloadLen);
    }

    int totalSize = sizeof(struct ethhdr) + sizeof(struct iphdr) + sizeof(struct udphdr) + payloadLen;
    return { std::move(buffer), totalSize };
}

