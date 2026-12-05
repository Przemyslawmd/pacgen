
#pragma once

#include <memory>
#include <vector>

#include <QPlainTextEdit>
#include <QWidget>

#include "defines/errors.h"


class TabApp : public QWidget
{
public:
    TabApp() = default;

    void init();

    std::unique_ptr<std::vector<uint8_t>> getAppLayerData();

private:
    QPlainTextEdit* data;
};

