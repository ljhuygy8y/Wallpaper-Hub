#ifndef WM_APP_APPLICATION_H
#define WM_APP_APPLICATION_H

#include <string>
#include <vector>

#include "domain/Friend.h"
#include "domain/User.h"
#include "domain/Wallpaper.h"
#include "infrastructure/FileManager.h"
#include "services/FriendService.h"
#include "services/UserService.h"
#include "services/WallpaperService.h"

namespace wm {

class Application {
public:
    Application();

    int run();

private:
    std::vector<User> users_;
    std::vector<Wallpaper> wallpapers_;
    std::vector<Friend> friendships_;

    FileManager fileManager_;
    UserService userService_;
    WallpaperService wallpaperService_;
    FriendService friendService_;

    int currentUserId_{-1};

    bool loadData();
    User* currentUser();
    const User* currentUser() const;
    std::vector<Wallpaper> myWallpapers() const;
    bool saveUsers(std::string& error);
    bool saveWallpapers(std::string& error);
    bool saveFriends(std::string& error);

    void showMainMenu();
    void showUserMenu();
    void showWallpaperMenu();
    void showFriendsMenu();
    void showProfileMenu();
    void showSettingsMenu();

    void handleRegister();
    void handleLogin();
    void logoutCurrentUser();

    void listWallpapers() const;
    void addWallpaper();
    void removeWallpaper();
    void rateWallpaper();
    void setWallpaperNow();
    void listWallpaperCategories() const;
    void listWallpapersByCategory() const;

    void listFriends() const;
    void searchUsers() const;
    void addFriend();

    void displayProfile() const;
    void editProfile();
    void changePassword();
    void displaySettings() const;
    void changeLanguage();
    void toggleTheme();
};

}

#endif
