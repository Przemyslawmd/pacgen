
#pragma once

#include <map>
#include <string>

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

