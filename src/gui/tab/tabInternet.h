
#pragma once

#include <QComboBox>
#include <QLineEdit>
#include <QRadioButton>
#include <QWidget>

#include "defines/errors.h"
#include "defines/layer/internet.h"


class TabInternet : public QWidget
{
public:
    TabInternet() = default;

    void init();
    std::unique_ptr<InternetLayer> getData();
    void getWidgetValues(std::map<std::string, std::string>& values) const;
    void fillWidgetValues(const std::map<std::string, std::string>&);

private:
    QRadioButton* radioIPv4;
    QRadioButton* radioIPv6;

    QLineEdit* ipSrc;
    QLineEdit* ipDst;

    QComboBox* protocol;
    QLineEdit* ttl;

    std::unique_ptr<V4> getDataV4();
    std::unique_ptr<V6> getDataV6();

    bool validateV4() const;
    bool validateV6() const;
};

