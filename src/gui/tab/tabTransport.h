
#pragma once

#include <memory>

#include <QCheckBox>
#include <QLineEdit>
#include <QRadioButton>
#include <QWidget>

#include "defines/errors.h"
#include "defines/layer/transport.h"

constexpr std::string_view KEY_TRANSPORT_PORT_SRC = "TRANSPORT_PORT_SRC";
constexpr std::string_view KEY_TRANSPORT_PORT_DST = "TRANSPORT_PORT_DST";


class TabTransport : public QWidget
{
public:
    TabTransport() = default;

    void init();
    std::unique_ptr<TransportData> getData();

    void getWidgetValues(std::map<std::string, std::string>&) const;
    void fillWidgetValues(const std::map<std::string, std::string>&);

private:
    QRadioButton* radioTCP;
    QRadioButton* radioUDP;

    QLineEdit* portSrc;
    QLineEdit* portDst;

    QLineEdit* sizeUDP;
    QCheckBox* checkSizeUDP;

    bool getDataTCP(TransportData&);
    bool getDataUDP(TransportData&);

    ErrorCode validate();
    bool validatePorts();
};

