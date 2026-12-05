
#include "packetPanel.h"


QTabWidget* PacketPanel::init()
{
    auto* tabWidget = new QTabWidget();

    tabLink = std::make_unique<TabLink>();
    tabLink->init();

    tabInternet = std::make_unique<TabInternet>();
    tabInternet->init();

    tabTransport = std::make_unique<TabTransport>();
    tabTransport->init();

    tabApp = std::make_unique<TabApp>();
    tabApp->init();

    tabWidget->addTab(tabLink.get(), "Link Layer");
    tabWidget->addTab(tabInternet.get(), "Internet Layer");
    tabWidget->addTab(tabTransport.get(), "Transport Layer");
    tabWidget->addTab(tabApp.get(), "Application Layer");
    return tabWidget;
}


PacketData PacketPanel::getPacketData()
{
    auto linkData = tabLink->getLinkLayerData();
    auto internetData = tabInternet->getInternetLayerData();
    auto transportData = tabTransport->getData();
    auto appData = tabApp->getAppLayerData();

    return
    {
        .link = std::move(linkData),
        .internet = std::move(internetData),
        .transport = std::move(transportData),
        .app = std::move(appData)
    };
}


std::unique_ptr<std::map<std::string, std::string>> PacketPanel::getWidgetValues()
{
    auto values = std::make_unique<std::map<std::string, std::string>>();
    tabLink->getWidgetValues(*values);
    tabInternet->getWidgetValues(*values);
    tabTransport->getWidgetValues(*values);
    return values;
}


void PacketPanel::fillWidgetValues(const std::map<std::string, std::string>& val)
{
    tabLink->fillWidgetValues(val);
    tabInternet->fillWidgetValues(val);
    tabTransport->fillWidgetValues(val);
}

