
#include "tabApp.h"

#include <QFrame>
#include <QVBoxLayout>


void TabApp::init()
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 20, 20, 20);

    data = new QPlainTextEdit(this);
    data->setStyleSheet("border: 1px solid black; padding: 1px");

    layout->addWidget(data);
}


std::vector<std::byte> TabApp::getAppLayerData()
{
    return {};
}

