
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

    std::unique_ptr<TransportLayerTCP> getDataTCP();
    std::unique_ptr<TransportLayerUDP> getDataUDP();

    bool isTCP() const;

private:
    QRadioButton* radioTCP;
    QRadioButton* radioUDP;

    QLineEdit* portSrc;
    QLineEdit* portDst;

    ErrorCode validateTCP();
    ErrorCode validateUDP();
    bool validatePorts();
};

