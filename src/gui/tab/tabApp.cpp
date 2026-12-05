
#include "tabApp.h"

#include <QByteArray>
#include <QVBoxLayout>


void TabApp::init()
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 20, 20, 20);

    data = new QPlainTextEdit(this);
    data->setStyleSheet("padding: 2px;");

    layout->addWidget(data);
}


std::unique_ptr<std::vector<uint8_t>> TabApp::getAppLayerData()
{
    auto byteArray = data->toPlainText().toUtf8();
    return std::make_unique<std::vector<uint8_t>>(byteArray.begin(), byteArray.end());
}

