
#pragma once

#include <vector>

#include <QPlainTextEdit>
#include <QWidget>

#include "defines/errors.h"


class TabApp : public QWidget
{
public:
    TabApp() = default;

    void init();

    std::vector<std::byte> getAppLayerData();

private:
    QPlainTextEdit* data;
};

