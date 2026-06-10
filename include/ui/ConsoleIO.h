#ifndef WM_UI_CONSOLE_IO_H
#define WM_UI_CONSOLE_IO_H

#include <string>

namespace wm {

class ConsoleIO {
public:
    static std::string readLine(const std::string& prompt);
    static int readInt(const std::string& prompt, int minValue, int maxValue);
    static void printHeader(const std::string& title);
    static std::string trim(const std::string& value);
};

}

#endif
