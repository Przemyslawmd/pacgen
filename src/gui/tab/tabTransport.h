
#pragma once

#include <memory>

#include <QLineEdit>
#include <QRadioButton>
#include <QWidget>

#include "defines/errors.h"
#include "defines/layer/transport.h"


class TabTransport : public QWidget
{
public:
    TabTransport() = default;

    void init();
    std::unique_ptr<TransportData> getData();

private:
    QRadioButton* radioTCP;
    QRadioButton* radioUDP;

    QLineEdit* portSrc;
    QLineEdit* portDst;

    ErrorCode validate();
    bool validatePorts();
};

