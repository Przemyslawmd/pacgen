
#include "tabInternet.h"

#include <algorithm>
#include <cctype>
#include <regex>

#include <QButtonGroup>
#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QVBoxLayout>

#include "errorStorage.h"
#include "tabUtils.h"


void TabInternet::init()
{
    auto* layMain = new QVBoxLayout(this);

    auto* layUpper = new QHBoxLayout();
    layMain->addLayout(layUpper);

    auto* frameIPv4 = createFrame("frameIPv4");
    auto* frameIPv6 = createFrame("frameIPv6");

    auto* layIPv4 = new QVBoxLayout(frameIPv4);
    radioIPv4 = new QRadioButton("IPv4");
    layIPv4->addWidget(radioIPv4);
    layIPv4->addStretch();

    auto* layIPv6 = new QVBoxLayout(frameIPv6);
    radioIPv6 = new QRadioButton("IPv6");
    layIPv6->addWidget(radioIPv6);
    layIPv6->addStretch();

    auto* radioGroup = new QButtonGroup();
    radioGroup->addButton(radioIPv4, 1);
    radioGroup->addButton(radioIPv6, 2);
    radioIPv4->setChecked(true);

    layUpper->addWidget(frameIPv4, 1);
    layUpper->addWidget(frameIPv6, 1);

    auto* grid = createGrid();

    ipSrc = new QLineEdit();
    ipSrc->setFixedWidth(120);
    ipDst = new QLineEdit();
    ipDst->setFixedWidth(120);
    grid->addWidget(new QLabel("Source IP"), 0, 0);
    grid->addWidget(ipSrc, 0, 1);
    grid->addWidget(new QLabel("Destination IP"), 1, 0);
    grid->addWidget(ipDst, 1, 1);

    using enum Protocol;
    protocol = new QComboBox();
    protocol->setFixedWidth(120);
    protocol->addItem("TCP", ProtocolVal.at(TCP));
    protocol->addItem("UDP", ProtocolVal.at(UDP));
    protocol->addItem("ICMP", ProtocolVal.at(ICMP));
    protocol->addItem("IGMP", ProtocolVal.at(IGMP));
    protocol->addItem("IPv6", ProtocolVal.at(IPv6));
    protocol->addItem("GRE", ProtocolVal.at(GRE));
    protocol->addItem("ESP", ProtocolVal.at(ESP));
    protocol->addItem("AH", ProtocolVal.at(AH));
    protocol->addItem("ICMPv6", ProtocolVal.at(ICMPv6));
    protocol->addItem("OSPF", ProtocolVal.at(OSPF));
    protocol->addItem("SCTP", ProtocolVal.at(SCTP));
    grid->addWidget(new QLabel("Protocol"), 2, 0);
    grid->addWidget(protocol, 2, 1);

    ttl = new QLineEdit();
    ttl->setFixedWidth(120);
    grid->addWidget(new QLabel("TTL"), 3, 0);
    grid->addWidget(ttl, 3, 1);

    auto *spacer = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);
    grid->addItem(spacer, 0, 2);

    layMain->addLayout(grid);
}


std::unique_ptr<InternetLayer> TabInternet::getData()
{
    auto internetLayer = std::make_unique<InternetLayer>();

    if (radioIPv4->isChecked()) {
        if (!validateV4()) {
            return nullptr;
        }
        internetLayer->v4 = getDataV4();
    } else {
        if (!validateV6()) {
            return nullptr;
        }
        internetLayer->v6 = getDataV6();
    }
    internetLayer->ttl = ttl->text().toInt();
    return internetLayer;
}


std::unique_ptr<V4> TabInternet::getDataV4()
{
    const auto getIP = [](const std::string& ipStr) -> uint32_t
    {
        auto ipView = ipStr | std::views::split('.');
        uint8_t octet;
        uint32_t ip = 0;
        for (const auto& v : ipView) {
            std::string_view segment(v);
            std::from_chars(segment.data(), segment.data() + segment.size(), octet);
            ip = (ip << 8) | octet;
        }
        return ip;
    };

    auto v4 = std::make_unique<V4>();
    v4->ipSrc = getIP(ipSrc->text().toStdString());
    v4->ipDst = getIP(ipDst->text().toStdString());
    return v4;
}


std::unique_ptr<V6> TabInternet::getDataV6()
{
    const auto getIP = [](const std::string& ipStr) -> std::array<std::byte, 16>
    {
        const auto parseGroups = [](std::string_view part)
        {
            std::vector<uint16_t> groups;
            if (part.empty()) {
                return groups;
            }
            for (const auto& g : part | std::views::split(':')) {
                std::string_view segment(g);
                uint16_t value = 0;
                std::from_chars(segment.data(), segment.data() + segment.size(), value, 16);
                groups.push_back(value);
            }
            return groups;
        };

        const std::string_view ipView(ipStr);
        std::vector<uint16_t> head;
        std::vector<uint16_t> tail;
        if (const auto pos = ipView.find("::"); pos != std::string_view::npos) {
            head = parseGroups(ipView.substr(0, pos));
            tail = parseGroups(ipView.substr(pos + 2));
        } else {
            head = parseGroups(ipView);
        }

        std::array<uint16_t, 8> groups{};
        std::ranges::copy(head, groups.begin());
        std::ranges::copy(tail, groups.end() - tail.size());

        std::array<std::byte, 16> ip{};
        for (size_t i = 0; i < groups.size(); ++i) {
            ip[2 * i]     = static_cast<std::byte>(groups[i] >> 8);
            ip[2 * i + 1] = static_cast<std::byte>(groups[i] & 0xFF);
        }
        return ip;
    };

    auto v6 = std::make_unique<V6>();
    v6->ipSrc = getIP(ipSrc->text().toStdString());
    v6->ipDst = getIP(ipDst->text().toStdString());
    return v6;
}


bool TabInternet::validateV4() const
{
    const std::regex macRegex(
        R"(^(?:(?:25[0-5]|2[0-4][0-9]|1[0-9][0-9]|[1-9]?[0-9])\.){3}(?:25[0-5]|2[0-4][0-9]|1[0-9][0-9]|[1-9]?[0-9])$)",
        std::regex::optimize);

    const std::string& src = ipSrc->text().toStdString();
    if (src.empty() || !std::regex_match(src.begin(), src.end(), macRegex)) {
        ErrorStorage::putError(PAN_IP4_SRC);
        return false;
    }

    const std::string& dst = ipDst->text().toStdString();
    if (dst.empty() || !std::regex_match(dst.begin(), dst.end(), macRegex)) {
        ErrorStorage::putError(PAN_IP4_DST);
        return false;
    }

    const std::string& ttlStr = ttl->text().toStdString();
    if (ttlStr.empty() || !std::ranges::all_of(ttlStr, [](unsigned char c) { return std::isdigit(c); })) {
        ErrorStorage::putError(PAN_TTL);
        return false;
    }
    if (std::stoi(ttlStr) > MAX_TTL) {
        ErrorStorage::putError(PAN_TTL);
        return false;
    }
    return true;
}


bool TabInternet::validateV6() const
{
    const std::regex macRegex(
        R"(^(?:[0-9a-fA-F]{1,4}:){1,7}:|^(?:[0-9a-fA-F]{1,4}:){7}[0-9a-fA-F]{1,4}$|^(?:[0-9a-fA-F]{1,4}:){1,6}:
            [0-9a-fA-F]{1,4}$|^(?:[0-9a-fA-F]{1,4}:){1,5}(?::[0-9a-fA-F]{1,4}){1,2}$|^(?:[0-9a-fA-F]{1,4}:){1,4}
            (?::[0-9a-fA-F]{1,4}){1,3}$|^(?:[0-9a-fA-F]{1,4}:){1,3}(?::[0-9a-fA-F]{1,4}){1,4}$|^(?:[0-9a-fA-F]{1,4}:)
            {1,2}(?::[0-9a-fA-F]{1,4}){1,5}$|^[0-9a-fA-F]{1,4}:(?::[0-9a-fA-F]{1,4}){1,6}$|^:(?::[0-9a-fA-F]{1,4}){1,7}$|^::$)",
        std::regex::optimize);

    const std::string& src = ipSrc->text().toStdString();
    if (src.empty() || !std::regex_match(src.begin(), src.end(), macRegex)) {
        ErrorStorage::putError(PAN_IP6_SRC);
        return false;
    }

    const std::string& dst = ipDst->text().toStdString();
    if (dst.empty() || !std::regex_match(dst.begin(), dst.end(), macRegex)) {
        ErrorStorage::putError(PAN_IP6_DST);
        return false;
    }
    return true;
}


void TabInternet::getWidgetValues(std::map<std::string, std::string>& values) const
{
    if (!ipSrc->text().isEmpty()) {
        values.emplace(KEY_INTERNET_IP_SRC, ipSrc->text().toStdString());
    }
    if (!ipDst->text().isEmpty()) {
        values.emplace(KEY_INTERNET_IP_DST, ipDst->text().toStdString());
    }
    if (!ttl->text().isEmpty()) {
        values.emplace(KEY_INTERNET_TTL, ttl->text().toStdString());
    }
}


void TabInternet::fillWidgetValues(const std::map<std::string, std::string>& values)
{
    fillWidgets(values, {{ KEY_INTERNET_IP_SRC, ipSrc }, { KEY_INTERNET_IP_DST, ipDst }, { KEY_INTERNET_TTL, ttl }});
}

