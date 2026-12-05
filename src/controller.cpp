
#include "controller.h"

#include <iostream>
#include <iterator>
#include <fstream>
#include <sstream>
#include <string>
#include <ranges>

#include "defines/common.h"
#include "errorStorage.h"
#include "defines/errors.h"
#include "cretator.h"
#include "sender.h"


void Controller::preparePacket() const
{
    messagePanel.clear();

    auto data = packetPanel.getPacketData();
    if (!data.link || !data.internet || !data.transport) {
        const ErrorCode error = ErrorStorage::getError();
        messagePanel.setMessage(ErrorDesc.at(error));
        return;
    }
    auto [buf, size] = createPacket(*data.link, reinterpret_cast<InternetV4Layer&>(*data.internet), *data.transport, *data.app);
    auto error = sendPacket(buf.get(), size);
    if (error == SEN_SEND_ERROR) {
        messagePanel.setMessage("SENDING ERROR");
    }
}


void Controller::writePacket(const std::string& file)
{
    messagePanel.clear();
    std::ofstream ofs(file);
    if (!ofs) {
        messagePanel.setMessage(ErrorDesc.at(CON_STREAM));
        return;
    }

    const auto values = packetPanel.getWidgetValues();
    std::array<std::string_view, 8> keys =
    {
        KEY_LINK_MAC_SRC, KEY_LINK_MAC_DST, KEY_LINK_ETH_TYPE,
        KEY_INTERNET_IP_SRC, KEY_INTERNET_IP_DST, KEY_INTERNET_TTL,
        KEY_TRANSPORT_PORT_SRC, KEY_TRANSPORT_PORT_DST
    };

    for (auto&& key : keys) {
        if (values->contains(key.data())) {
            ofs << key << " " << values->at(key.data()) << END_LINE;
        }
    }
    ofs.close();
}


void Controller::readPacket(const std::string& file)
{
    messagePanel.clear();
    std::ifstream ifs(file);
    if (!ifs) {
        messagePanel.setMessage(ErrorDesc.at(CON_STREAM));
        return;
    }

    auto values = std::make_unique<std::map<std::string, std::string>>();
    std::stringstream buffer;
    buffer << ifs.rdbuf();

    const auto isSpace = [](const char c){
        return std::isspace(static_cast<unsigned char>(c));
    };

    auto view = buffer.str()
        | std::views::chunk_by([&](const char a, const char b) { return isSpace(a) == isSpace(b); })
        | std::views::filter([&](auto chunk) { return !isSpace(chunk.front()); });

    for (auto it = view.begin(); it != view.end();) {
        if (std::next(it) == view.end()) {
            messagePanel.setMessage(ErrorDesc.at(CON_FILE));
            return;
        }
        std::string key((*it).begin(), (*it).end());
        std::string val((*std::next(it)).begin(), (*std::next(it)).end());
        values->insert_or_assign(key, val);
        std::advance(it, 2);
    }
    packetPanel.fillWidgetValues(*values);
}

