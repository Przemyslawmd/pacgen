#include <gtest/gtest.h>

#include <map>
#include <string>

#include <QRadioButton>

#include "errorStorage.h"
#include "defines/layer/internet.h"
#include "gui/tab/tabInternet.h"


class TabInternetTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        ErrorStorage::getError();
        tab.init();
    }

    QRadioButton* findRadio(const QString& text) const
    {
        for (auto* button : tab.findChildren<QRadioButton*>()) {
            if (button->text() == text) {
                return button;
            }
        }
        return nullptr;
    }

    void checkRadio(const std::string& ipVer)
    {
        auto* button = findRadio(ipVer.data());
        ASSERT_NE(button, nullptr);
        button->setChecked(true);
    }

    TabInternet tab;
};


TEST_F(TabInternetTest, ValidDataV4)
{
    checkRadio("IPv4");
    tab.fillWidgetValues({
                         { KEY_INTERNET_IP_SRC.data(), "192.168.1.10" },
                         { KEY_INTERNET_IP_DST.data(), "192.200.1.12" },
                         { KEY_INTERNET_TTL.data(),  "64" }});
    const auto internet = tab.getData();
    ASSERT_NE(internet, nullptr);
    ASSERT_NE(internet->v4, nullptr);
    ASSERT_EQ(internet->v6, nullptr);
    ASSERT_EQ(internet->v4->ipSrc, 0xC0A8010A);
    ASSERT_EQ(internet->v4->ipDst, 0xC0C8010C);
    ASSERT_EQ(internet->ttl, 64);
    ASSERT_EQ(ErrorStorage::getError(), ErrorCode::OK);
}


TEST_F(TabInternetTest, ImproperIPSrcV4)
{
    checkRadio("IPv4");
    tab.fillWidgetValues({
                         { KEY_INTERNET_IP_SRC.data(), "192.168.1." },
                         { KEY_INTERNET_IP_DST.data(), "192.200.1.12" },
                         { KEY_INTERNET_TTL.data(),  "64" }});
    const auto internet = tab.getData();
    ASSERT_EQ(internet, nullptr);
    ASSERT_EQ(ErrorStorage::getError(), ErrorCode::PAN_IP4_SRC);
}


TEST_F(TabInternetTest, ImproperIPDstV4)
{
    checkRadio("IPv4");
    tab.fillWidgetValues({
                         { KEY_INTERNET_IP_SRC.data(), "192.168.1.10" },
                         { KEY_INTERNET_IP_DST.data(), "192.300.1.12" },
                         { KEY_INTERNET_TTL.data(),  "64" }});
    const auto internet = tab.getData();
    ASSERT_EQ(internet, nullptr);
    ASSERT_EQ(ErrorStorage::getError(), ErrorCode::PAN_IP4_DST);
}


TEST_F(TabInternetTest, ImproperTTLV4)
{
    checkRadio("IPv4");
    tab.fillWidgetValues({
                         { KEY_INTERNET_IP_SRC.data(), "192.168.1.10" },
                         { KEY_INTERNET_IP_DST.data(), "192.200.1.12" },
                         { KEY_INTERNET_TTL.data(),  "256" }});
    const auto internet = tab.getData();
    ASSERT_EQ(internet, nullptr);
    ASSERT_EQ(ErrorStorage::getError(), ErrorCode::PAN_TTL);
}

