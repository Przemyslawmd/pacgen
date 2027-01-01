
#pragma once

#include <map>
#include <string>
#include <string_view>

#include <QFrame>
#include <QGridLayout>
#include <QLineEdit>


inline void fillWidgets(const std::map<std::string, std::string>& values,
                        const std::map<std::string_view, QLineEdit*>& widgets)
{
    for (const auto& [key, widget] : widgets) {
        if (values.contains(key.data())) {
            widget->setText(values.at(key.data()).data());
        }
    }
}


inline QFrame* createFrame(const std::string_view name)
{
    auto* frame = new QFrame();
    frame->setObjectName(name);
    frame->setStyleSheet("#" + name + "{ border: 1px solid palette(mid); margin: 10px; margin-right: 5px; padding: 10px }");
    return frame;
}


inline QGridLayout* createGrid()
{
    auto* grid = new QGridLayout();
    grid->setContentsMargins(10, 10, 10, 10);
    grid->setHorizontalSpacing(20);
    grid->setVerticalSpacing(15);
    return grid;
}

