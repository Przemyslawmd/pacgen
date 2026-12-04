
#pragma once

#include "defines/packetData.h"
#include "tab/tabApp.h"
#include "tab/tabLink.h"
#include "tab/tabInternet.h"
#include "tab/tabTransport.h"


class PacketPanel
{
public:
    PacketPanel() = default;

    QTabWidget* init();

    PacketData getPacketData();

    std::unique_ptr<std::map<std::string, std::string>> getWidgetValues();
    void fillWidgetValues(const std::map<std::string, std::string>&);

private:
    std::unique_ptr<TabLink> tabLink;
    std::unique_ptr<TabInternet> tabInternet;
    std::unique_ptr<TabTransport> tabTransport;
    std::unique_ptr<TabApp> tabApp;
};

