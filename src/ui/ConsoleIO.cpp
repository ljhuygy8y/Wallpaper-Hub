#include "ui/ConsoleIO.h"

#include <cctype>
#include <iostream>
#include <sstream>

namespace wm {

std::string ConsoleIO::readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

int ConsoleIO::readInt(const std::string& prompt, const int minValue, const int maxValue) {
    while (true) {
        std::istringstream stream(trim(readLine(prompt)));
        int value = 0;
        char extra = '\0';

        if ((stream >> value) && !(stream >> extra) && value >= minValue && value <= maxValue) {
            return value;
        }

        std::cout << "Введіть число від " << minValue << " до " << maxValue << ".\n";
    }
}

void ConsoleIO::printHeader(const std::string& title) {
    std::cout << "\n=== " << title << " ===\n";
}

std::string ConsoleIO::trim(const std::string& value) {
    std::size_t start = 0;
    while (start < value.size() && std::isspace(static_cast<unsigned char>(value[start])) != 0) {
        ++start;
    }

    std::size_t end = value.size();
    while (end > start && std::isspace(static_cast<unsigned char>(value[end - 1U])) != 0) {
        --end;
    }

    return value.substr(start, end - start);
}

}
