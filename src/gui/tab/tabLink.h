
#pragma once

#include <QComboBox>
#include <QLineEdit>
#include <QWidget>

#include "defines/errors.h"
#include "defines/layer/link.h"


class TabLink : public QWidget
{
public:
    TabLink() = default;

    void init();

    std::unique_ptr<LinkLayer> getLinkLayerData();

    void getWidgetValues(std::map<std::string, std::string>&) const;
    void fillWidgetValues(const std::map<std::string, std::string>&);

private:
    QLineEdit* macSrc = nullptr;
    QLineEdit* macDst = nullptr;
    QComboBox* ethType = nullptr;

    ErrorCode validate() const;
};

