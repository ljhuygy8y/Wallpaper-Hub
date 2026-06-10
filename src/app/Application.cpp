#include "app/Application.h"

#include <iostream>
#include <limits>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "ui/ConsoleIO.h"

namespace wm {

Application::Application()
    : fileManager_("data"),
      userService_(users_),
      wallpaperService_(wallpapers_),
      friendService_(friendships_) {}

int Application::run() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    if (!loadData()) return 1;

    showMainMenu();
    return 0;
}

bool Application::loadData() {
    std::string error;

    if (!fileManager_.loadUsers(users_, error)) {
        std::cout << "Не вдалося завантажити користувачів: " << error << '\n';
        return false;
    }
    if (!fileManager_.loadWallpapers(wallpapers_, error)) {
        std::cout << "Не вдалося завантажити шпалери: " << error << '\n';
        return false;
    }
    if (!fileManager_.loadFriends(friendships_, error)) {
        std::cout << "Не вдалося завантажити друзів: " << error << '\n';
        return false;
    }

    return true;
}

User* Application::currentUser() {
    return userService_.findById(currentUserId_);
}

const User* Application::currentUser() const {
    return userService_.findById(currentUserId_);
}

std::vector<Wallpaper> Application::myWallpapers() const {
    if (currentUserId_ == -1) return {};
    return wallpaperService_.listByOwner(currentUserId_);
}

bool Application::saveUsers(std::string& error) {
    return fileManager_.saveUsers(users_, error);
}

bool Application::saveWallpapers(std::string& error) {
    return fileManager_.saveWallpapers(wallpapers_, error);
}

bool Application::saveFriends(std::string& error) {
    return fileManager_.saveFriends(friendships_, error);
}

void Application::showMainMenu() {
    while (true) {
        ConsoleIO::printHeader("Головне меню");
        std::cout << "1. Увійти\n2. Зареєструватися\n3. Вийти\n\n";

        const int choice = ConsoleIO::readInt("Оберіть дію: ", 1, 3);
        if (choice == 1) handleLogin();
        if (choice == 2) handleRegister();
        if (choice == 3) return;
    }
}

void Application::showUserMenu() {
    while (currentUserId_ != -1) {
        const User* user = currentUser();
        if (user == nullptr) {
            currentUserId_ = -1;
            return;
        }

        ConsoleIO::printHeader("Меню користувача - " + user->username);
        std::cout << "1. Шпалери\n2. Друзі\n3. Профіль\n";
        std::cout << "4. Налаштування\n5. Вийти з акаунта\n\n";

        const int choice = ConsoleIO::readInt("Оберіть дію: ", 1, 5);
        if (choice == 1) showWallpaperMenu();
        if (choice == 2) showFriendsMenu();
        if (choice == 3) showProfileMenu();
        if (choice == 4) showSettingsMenu();
        if (choice == 5) logoutCurrentUser();
    }
}

void Application::showWallpaperMenu() {
    while (currentUserId_ != -1) {
        ConsoleIO::printHeader("Керування шпалерами");
        std::cout << "1. Показати всі шпалери\n2. Додати шпалери\n3. Видалити шпалери\n";
        std::cout << "4. Оцінити шпалери\n5. Встановити шпалери\n6. Показати категорії\n";
        std::cout << "7. Показати шпалери за категорією\n8. Назад\n\n";

        const int choice = ConsoleIO::readInt("Оберіть дію: ", 1, 8);
        if (choice == 1) listWallpapers();
        if (choice == 2) addWallpaper();
        if (choice == 3) removeWallpaper();
        if (choice == 4) rateWallpaper();
        if (choice == 5) setWallpaperNow();
        if (choice == 6) listWallpaperCategories();
        if (choice == 7) listWallpapersByCategory();
        if (choice == 8) return;
    }
}

void Application::showFriendsMenu() {
    while (currentUserId_ != -1) {
        ConsoleIO::printHeader("Друзі");
        std::cout << "1. Показати друзів\n2. Пошук користувачів\n3. Додати друга\n4. Назад\n\n";

        const int choice = ConsoleIO::readInt("Оберіть дію: ", 1, 4);
        if (choice == 1) listFriends();
        if (choice == 2) searchUsers();
        if (choice == 3) addFriend();
        if (choice == 4) return;
    }
}

void Application::showProfileMenu() {
    while (currentUserId_ != -1) {
        ConsoleIO::printHeader("Профіль");
        std::cout << "1. Переглянути профіль\n2. Редагувати профіль\n3. Змінити пароль\n4. Назад\n\n";

        const int choice = ConsoleIO::readInt("Оберіть дію: ", 1, 4);
        if (choice == 1) displayProfile();
        if (choice == 2) editProfile();
        if (choice == 3) changePassword();
        if (choice == 4) return;
    }
}

void Application::showSettingsMenu() {
    while (currentUserId_ != -1) {
        ConsoleIO::printHeader("Налаштування");
        std::cout << "1. Переглянути налаштування\n2. Змінити мову\n3. Змінити тему\n4. Назад\n\n";

        const int choice = ConsoleIO::readInt("Оберіть дію: ", 1, 4);
        if (choice == 1) displaySettings();
        if (choice == 2) changeLanguage();
        if (choice == 3) toggleTheme();
        if (choice == 4) return;
    }
}

void Application::handleRegister() {
    ConsoleIO::printHeader("Реєстрація");

    const std::string username = ConsoleIO::trim(ConsoleIO::readLine("Ім'я користувача: "));
    const std::string password = ConsoleIO::readLine("Пароль: ");
    const std::string name = ConsoleIO::trim(ConsoleIO::readLine("Ім'я профілю: "));
    const std::string language = ConsoleIO::trim(ConsoleIO::readLine("Мова: "));
    std::string theme = ConsoleIO::trim(ConsoleIO::readLine("Тема (dark/light): "));
    if (theme.empty()) theme = "dark";

    std::string error;
    if (!userService_.registerUser(username, password, name, language, theme, error)) {
        std::cout << "Не вдалося зареєструватися: " << error << '\n';
        return;
    }
    if (!saveUsers(error)) {
        std::cout << "Не вдалося зберегти користувача: " << error << '\n';
        return;
    }

    std::cout << "Користувача зареєстровано.\n";
}

void Application::handleLogin() {
    ConsoleIO::printHeader("Вхід");

    const std::string username = ConsoleIO::trim(ConsoleIO::readLine("Ім'я користувача: "));
    const std::string password = ConsoleIO::readLine("Пароль: ");
    const User* user = userService_.login(username, password);

    if (user == nullptr) {
        std::cout << "Неправильне ім'я користувача або пароль.\n";
        return;
    }

    currentUserId_ = user->id;
    std::cout << "Вхід успішний.\n";
    showUserMenu();
}

void Application::logoutCurrentUser() {
    currentUserId_ = -1;
    std::cout << "Ви вийшли з акаунта.\n";
}

void Application::listWallpapers() const {
    ConsoleIO::printHeader("Мої шпалери");

    const std::vector<Wallpaper> list = myWallpapers();
    if (list.empty()) {
        std::cout << "Шпалер ще немає.\n";
        return;
    }

    for (const Wallpaper& wallpaper : list) {
        std::cout << wallpaper.id << ". " << wallpaper.title
                  << " | Оцінка: " << wallpaper.rating
                  << " | Категорія: " << wallpaper.category
                  << " | " << wallpaper.filePath << '\n';
    }
}

void Application::addWallpaper() {
    ConsoleIO::printHeader("Додати шпалери");

    const std::string title = ConsoleIO::trim(ConsoleIO::readLine("Назва: "));
    const std::string category = ConsoleIO::trim(ConsoleIO::readLine("Категорія: "));
    const std::string path = ConsoleIO::trim(ConsoleIO::readLine("Шлях до файлу: "));

    std::string error;
    if (!wallpaperService_.addWallpaper(currentUserId_, title, category, path, error)) {
        std::cout << "Не вдалося додати шпалери: " << error << '\n';
        return;
    }
    if (!saveWallpapers(error)) {
        std::cout << "Не вдалося зберегти шпалери: " << error << '\n';
        return;
    }

    std::cout << "Шпалери додано.\n";
}

void Application::removeWallpaper() {
    listWallpapers();

    const int id = ConsoleIO::readInt("ID шпалер: ", 1, std::numeric_limits<int>::max());
    std::string error;

    if (!wallpaperService_.removeWallpaper(currentUserId_, id, error)) {
        std::cout << "Не вдалося видалити шпалери: " << error << '\n';
        return;
    }
    if (!saveWallpapers(error)) {
        std::cout << "Не вдалося зберегти шпалери: " << error << '\n';
        return;
    }

    std::cout << "Шпалери видалено.\n";
}

void Application::rateWallpaper() {
    listWallpapers();

    const int id = ConsoleIO::readInt("ID шпалер: ", 1, std::numeric_limits<int>::max());
    const int rating = ConsoleIO::readInt("Оцінка (1-10): ", 1, 10);
    std::string error;

    if (!wallpaperService_.rateWallpaper(currentUserId_, id, rating, error)) {
        std::cout << "Не вдалося оцінити шпалери: " << error << '\n';
        return;
    }
    if (!saveWallpapers(error)) {
        std::cout << "Не вдалося зберегти оцінку: " << error << '\n';
        return;
    }

    std::cout << "Оцінку збережено.\n";
}

void Application::setWallpaperNow() {
    listWallpapers();

    const int id = ConsoleIO::readInt("ID шпалер: ", 1, std::numeric_limits<int>::max());
    std::string error;

    if (wallpaperService_.setWallpaper(currentUserId_, id, error)) {
        std::cout << "Шпалери змінено.\n";
    } else {
        std::cout << "Не вдалося змінити шпалери: " << error << '\n';
    }
}

void Application::listWallpaperCategories() const {
    ConsoleIO::printHeader("Категорії шпалер");

    const std::vector<std::string> categories = wallpaperService_.listCategoriesByOwner(currentUserId_);
    if (categories.empty()) {
        std::cout << "Категорій ще немає.\n";
        return;
    }

    for (std::size_t i = 0; i < categories.size(); ++i) {
        std::cout << i + 1U << ". " << categories[i] << '\n';
    }
}

void Application::listWallpapersByCategory() const {
    const std::vector<std::string> categories = wallpaperService_.listCategoriesByOwner(currentUserId_);
    if (categories.empty()) {
        std::cout << "Категорій ще немає.\n";
        return;
    }

    ConsoleIO::printHeader("Вибір категорії");
    for (std::size_t i = 0; i < categories.size(); ++i) {
        std::cout << i + 1U << ". " << categories[i] << '\n';
    }

    const int choice = ConsoleIO::readInt(
        "Оберіть категорію: ", 1, static_cast<int>(categories.size()));

    const std::vector<Wallpaper> wallpapers =
        wallpaperService_.listByOwnerAndCategory(currentUserId_, categories[choice - 1]);

    ConsoleIO::printHeader("Шпалери за категорією");
    if (wallpapers.empty()) {
        std::cout << "У цій категорії шпалер немає.\n";
        return;
    }

    for (const Wallpaper& wallpaper : wallpapers) {
        std::cout << wallpaper.id << ". " << wallpaper.title
                  << " | Оцінка: " << wallpaper.rating
                  << " | " << wallpaper.filePath << '\n';
    }
}

void Application::listFriends() const {
    ConsoleIO::printHeader("Список друзів");

    const std::vector<int> ids = friendService_.getFriendIds(currentUserId_);
    if (ids.empty()) {
        std::cout << "Друзів ще немає.\n";
        return;
    }

    for (const int id : ids) {
        const User* user = userService_.findById(id);
        if (user != nullptr) {
            std::cout << user->id << ". " << user->username
                      << " | " << user->name
                      << " | " << user->language << '\n';
        }
    }
}

void Application::searchUsers() const {
    ConsoleIO::printHeader("Пошук користувачів");

    const std::string text = ConsoleIO::trim(ConsoleIO::readLine("Текст для пошуку: "));
    const std::vector<User> foundUsers = userService_.search(text, currentUserId_);

    if (foundUsers.empty()) {
        std::cout << "Користувачів не знайдено.\n";
        return;
    }

    for (const User& user : foundUsers) {
        std::cout << user.id << ". " << user.username << " | " << user.name;
        if (friendService_.areFriends(currentUserId_, user.id)) {
            std::cout << " | уже в друзях";
        }
        std::cout << '\n';
    }
}

void Application::addFriend() {
    searchUsers();

    const int friendId = ConsoleIO::readInt("ID користувача: ", 1, std::numeric_limits<int>::max());
    std::string error;

    if (userService_.findById(friendId) == nullptr) {
        std::cout << "Користувача не знайдено.\n";
        return;
    }
    if (!friendService_.addFriendship(currentUserId_, friendId, error)) {
        std::cout << "Не вдалося додати друга: " << error << '\n';
        return;
    }
    if (!saveFriends(error)) {
        std::cout << "Не вдалося зберегти друзів: " << error << '\n';
        return;
    }

    std::cout << "Друга додано.\n";
}

void Application::displayProfile() const {
    ConsoleIO::printHeader("Профіль");

    const User* user = currentUser();
    if (user == nullptr) {
        std::cout << "Ніхто не увійшов у систему.\n";
        return;
    }

    std::cout << "ID: " << user->id << '\n';
    std::cout << "Ім'я користувача: " << user->username << '\n';
    std::cout << "Ім'я профілю: " << user->name << '\n';
    std::cout << "Пароль: " << std::string(user->password.size(), '*') << '\n';
    std::cout << "Мова: " << user->language << '\n';
    std::cout << "Тема: " << user->theme << '\n';
    std::cout << "Друзі: " << friendService_.getFriendIds(user->id).size() << '\n';
    std::cout << "Шпалери: " << wallpaperService_.listByOwner(user->id).size() << '\n';
}

void Application::editProfile() {
    const User* user = currentUser();
    if (user == nullptr) {
        std::cout << "Ніхто не увійшов у систему.\n";
        return;
    }

    ConsoleIO::printHeader("Редагування профілю");

    std::string username = ConsoleIO::trim(ConsoleIO::readLine("Ім'я користувача [" + user->username + "]: "));
    std::string name = ConsoleIO::trim(ConsoleIO::readLine("Ім'я профілю [" + user->name + "]: "));
    std::string language = ConsoleIO::trim(ConsoleIO::readLine("Мова [" + user->language + "]: "));

    if (username.empty()) username = user->username;
    if (name.empty()) name = user->name;
    if (language.empty()) language = user->language;

    std::string error;
    if (!userService_.updateProfile(currentUserId_, username, name, language, error)) {
        std::cout << "Не вдалося оновити профіль: " << error << '\n';
        return;
    }
    if (!saveUsers(error)) {
        std::cout << "Не вдалося зберегти користувачів: " << error << '\n';
        return;
    }

    std::cout << "Профіль оновлено.\n";
}

void Application::changePassword() {
    ConsoleIO::printHeader("Зміна пароля");

    const std::string oldPassword = ConsoleIO::readLine("Поточний пароль: ");
    const std::string newPassword = ConsoleIO::readLine("Новий пароль: ");
    std::string error;

    if (!userService_.updatePassword(currentUserId_, oldPassword, newPassword, error)) {
        std::cout << "Не вдалося змінити пароль: " << error << '\n';
        return;
    }
    if (!saveUsers(error)) {
        std::cout << "Не вдалося зберегти користувачів: " << error << '\n';
        return;
    }

    std::cout << "Пароль змінено.\n";
}

void Application::displaySettings() const {
    ConsoleIO::printHeader("Налаштування");

    const User* user = currentUser();
    if (user == nullptr) {
        std::cout << "Ніхто не увійшов у систему.\n";
        return;
    }

    std::cout << "Мова: " << user->language << '\n';
    std::cout << "Тема: " << user->theme << '\n';
}

void Application::changeLanguage() {
    ConsoleIO::printHeader("Зміна мови");

    const std::string language = ConsoleIO::trim(ConsoleIO::readLine("Нова мова: "));
    std::string error;

    if (!userService_.updateLanguage(currentUserId_, language, error)) {
        std::cout << "Не вдалося змінити мову: " << error << '\n';
        return;
    }
    if (!saveUsers(error)) {
        std::cout << "Не вдалося зберегти користувачів: " << error << '\n';
        return;
    }

    std::cout << "Мову змінено.\n";
}

void Application::toggleTheme() {
    const User* user = currentUser();
    if (user == nullptr) {
        std::cout << "Ніхто не увійшов у систему.\n";
        return;
    }

    const std::string newTheme = user->theme == "dark" ? "light" : "dark";
    std::string error;

    if (!userService_.updateTheme(currentUserId_, newTheme, error)) {
        std::cout << "Не вдалося змінити тему: " << error << '\n';
        return;
    }
    if (!saveUsers(error)) {
        std::cout << "Не вдалося зберегти користувачів: " << error << '\n';
        return;
    }

    std::cout << "Тепер тема: " << newTheme << ".\n";
}

}
