#include "platform/WindowsWallpaperApi.h"

#include <filesystem>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace wm {

bool WindowsWallpaperApi::fileExists(const std::string& filePath) {
    return std::filesystem::exists(filePath) && !std::filesystem::is_directory(filePath);
}

bool WindowsWallpaperApi::setDesktopWallpaper(const std::string& filePath, std::string& error) {
#ifdef _WIN32
    const char* const msgWindowsFailed =
        u8"Windows \u043d\u0435 \u0437\u043c\u043e\u0433\u043b\u0430 \u0437\u043c\u0456\u043d\u0438\u0442\u0438 \u0448\u043f\u0430\u043b\u0435\u0440\u0438.";
    std::wstring widePath(filePath.begin(), filePath.end());
    const BOOL ok = SystemParametersInfoW(
        SPI_SETDESKWALLPAPER,
        0,
        widePath.data(),
        SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);

    if (ok == FALSE) {
        error = msgWindowsFailed;
        return false;
    }

    return true;
#else
    const char* const msgOnlyWindows =
        u8"\u0417\u043c\u0456\u043d\u0430 \u0448\u043f\u0430\u043b\u0435\u0440 \u043f\u0440\u0430\u0446\u044e\u0454 \u043b\u0438\u0448\u0435 \u0443 Windows.";
    (void)filePath;
    error = msgOnlyWindows;
    return false;
#endif
}

}
