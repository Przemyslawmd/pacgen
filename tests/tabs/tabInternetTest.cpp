#include <gtest/gtest.h>

#include <map>
#include <string>

#include <QRadioButton>

#include "../utilsTests.h"

#include "errorStorage.h"
#include "defines/layer/internet.h"
#include "gui/tab/tabInternet.h"


class TabInternetTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        ErrorStorage::clear();
        tab.init();
    }

    void checkRadio(const std::string& ipVer)
    {
        const auto findRadio = [](const TabInternet& tab, const QString& text) -> QRadioButton*
        {
            for (auto* button : tab.findChildren<QRadioButton*>()) {
                if (button->text() == text) {
                    return button;
                }
            }
            return nullptr;
        };
        auto* button = findRadio(tab, ipVer.data());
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


TEST_F(TabInternetTest, ValidDataV6)
{
    checkRadio("IPv6");
    tab.fillWidgetValues({
                         { KEY_INTERNET_IP_SRC.data(),  "2001:0db8:85a3:0000:0000:8a2e:0370:7334" },
                         { KEY_INTERNET_IP_DST.data(), "fe80:0:0:0:0:0:0:1" } ,
                         { KEY_INTERNET_TTL.data(), "64" }});
    const auto internet = tab.getData();
    ASSERT_NE(internet, nullptr);
    EXPECT_NE(internet->v6, nullptr);
    EXPECT_EQ(internet->v4, nullptr);

    EXPECT_EQ(internet->v6->ipSrc,  toBytes<IPv6_BYTES>({ 0x20, 0x01, 0x0D, 0xB8, 0x85, 0xA3, 0x00, 0x00,
                                                          0x00, 0x00, 0x8A, 0x2E, 0x03, 0x70, 0x73, 0x34 }));
    EXPECT_EQ(internet->v6->ipDst,  toBytes<IPv6_BYTES>({ 0xFE, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                                          0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01 }));
    ASSERT_EQ(internet->ttl, 64);
    EXPECT_EQ(ErrorStorage::getError(), ErrorCode::OK);
}

TEST_F(TabInternetTest, ImproperIPSrcV6_1)
{
    checkRadio("IPv6");
    tab.fillWidgetValues({
                         { KEY_INTERNET_IP_SRC.data(), "2001:db8:::1" },
                         { KEY_INTERNET_IP_DST.data(), "fe80::1"},
                         { KEY_INTERNET_TTL.data(), "64"}});
    const auto internet = tab.getData();
    ASSERT_EQ(internet, nullptr);
    EXPECT_EQ(ErrorStorage::getError(), ErrorCode::PAN_IP6_SRC);
}


TEST_F(TabInternetTest, ImproperIPSrcV6_2)
{
    checkRadio("IPv6");
    tab.fillWidgetValues({
                         { KEY_INTERNET_IP_SRC.data(), "fe80::g" },
                         { KEY_INTERNET_IP_DST.data(), "fe80::1" },
                         { KEY_INTERNET_TTL.data(), "64" }});
    const auto internet = tab.getData();
    ASSERT_EQ(internet, nullptr);
    EXPECT_EQ(ErrorStorage::getError(), ErrorCode::PAN_IP6_SRC);
}


TEST_F(TabInternetTest, ImproperIPDstV6)
{
    checkRadio("IPv6");
    tab.fillWidgetValues({
                         { KEY_INTERNET_IP_SRC.data(), "fe80::1" },
                         { KEY_INTERNET_IP_DST.data(), "1:2:3:4:5:6:7:8:9" },
                         { KEY_INTERNET_TTL.data(), "64" }});
    const auto internet = tab.getData();
    ASSERT_EQ(internet, nullptr);
    EXPECT_EQ(ErrorStorage::getError(), ErrorCode::PAN_IP6_DST);
}


TEST_F(TabInternetTest, ImproperIPVersion)
{
    checkRadio("IPv6");
    tab.fillWidgetValues({
                         { KEY_INTERNET_IP_SRC.data(), "192.168.0.2" },
                         { KEY_INTERNET_IP_DST.data(), "192.168.0.1" },
                         { KEY_INTERNET_TTL.data(), "64" }});
    const auto internet = tab.getData();
    ASSERT_EQ(internet, nullptr);
    EXPECT_EQ(ErrorStorage::getError(), ErrorCode::PAN_IP6_SRC);
}

