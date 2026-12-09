
#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <map>
#include <string>

#include "errorStorage.h"
#include "defines/layer/link.h"
#include "gui/tab/tabLink.h"


class TabLinkTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        ErrorStorage::getError();
        tab.init();
    }

    static std::array<std::byte, MAC_BYTES> mac(std::array<uint8_t, MAC_BYTES> in)
    {
        std::array<std::byte, MAC_BYTES> out {};
        for (size_t i = 0; i < MAC_BYTES; i++) {
            out[i] = static_cast<std::byte>(in[i]);
        }
        return out;
    }

    TabLink tab;
};


TEST_F(TabLinkTest, ValidData)
{
    tab.fillWidgetValues({{ KEY_LINK_MAC_SRC.data(), "00:11:22:33:44:55" },
                          { KEY_LINK_MAC_DST.data(), "FF:FF:FF:FF:FF:FF" },
                          { KEY_LINK_ETH_TYPE.data(), "ARP" }});
    const auto link = tab.getLinkLayerData();
    EXPECT_EQ(link->macSrc, mac({ 0x00, 0x11, 0x22, 0x33, 0x44, 0x55 }));
    EXPECT_EQ(link->macDst, mac({ 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }));
    EXPECT_EQ(link->ethType, EthTypeVal.at(EthType::ARP));   // first item in combo box
    EXPECT_EQ(ErrorStorage::getError(), ErrorCode::OK);
}


TEST_F(TabLinkTest, ImproperMacSrc_1)
{
    tab.fillWidgetValues({{ KEY_LINK_MAC_SRC.data(), "00:11:22:33:44:5" },
                          { KEY_LINK_MAC_DST.data(), "FF:FF:FF:FF:FF:FF" },
                          { KEY_LINK_ETH_TYPE.data(), "ARP" }});
    const auto link = tab.getLinkLayerData();
    EXPECT_EQ(link, nullptr);
    EXPECT_EQ(ErrorStorage::getError(), ErrorCode::PAN_MAC_SRC);
}


TEST_F(TabLinkTest, ImproperMacSrc_2)
{
    tab.fillWidgetValues({{ KEY_LINK_MAC_SRC.data(), "00:11:22:33-44:55" },
                          { KEY_LINK_MAC_DST.data(), "FF:FF:FF:FF:FF:FF" },
                          { KEY_LINK_ETH_TYPE.data(), "ARP" }});
    const auto link = tab.getLinkLayerData();
    EXPECT_EQ(link, nullptr);
    EXPECT_EQ(ErrorStorage::getError(), ErrorCode::PAN_MAC_SRC);
}


TEST_F(TabLinkTest, ImproperMacDst_1)
{
    tab.fillWidgetValues({{ KEY_LINK_MAC_SRC.data(), "00:11:22:33:44:55" },
                          { KEY_LINK_MAC_DST.data(), "FF:FF:FF:FF:FG:FF" },
                          { KEY_LINK_ETH_TYPE.data(), "ARP" }});
    const auto link = tab.getLinkLayerData();
    EXPECT_EQ(link, nullptr);
    EXPECT_EQ(ErrorStorage::getError(), ErrorCode::PAN_MAC_DST);

}


TEST_F(TabLinkTest, ImproperMacDst_2)
{
    tab.fillWidgetValues({{ KEY_LINK_MAC_SRC.data(), "00:11:22:33:44:55" },
                          { KEY_LINK_MAC_DST.data(), "FF:FF:FF:FF:EE11" },
                          { KEY_LINK_ETH_TYPE.data(), "ARP" }});
    const auto link = tab.getLinkLayerData();
    EXPECT_EQ(link, nullptr);
    EXPECT_EQ(ErrorStorage::getError(), ErrorCode::PAN_MAC_DST);
}
