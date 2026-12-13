#include "UserManager.h"
#include<iostream>
UserManager::UserManager(): registerButton(Vector2f(100, 40)), usernameText("", font, 20), passwordText("", font, 20), registerText("Register", font, 20)
        , usernameLabel("Username:", font, 20), passwordLabel("Password:", font, 20), message("", font, 20), usernameBox(sf::Vector2f(300, 30))
        , passwordBox(sf::Vector2f(300, 30)), loginButton(sf::Vector2f(100, 40)), loginText("Login", font, 20)
    {
    loginSuccess = false;
    font.loadFromFile("images/Sansation.ttf");
        usernameLabel.setPosition(80, 50);
        passwordLabel.setPosition(80, 120);
        message.setPosition(0, 300);
        message.setFillColor(Color::Red);
        usernameBox.setPosition(200, 50);
        usernameBox.setFillColor(Color::White);
        passwordBox.setPosition(200, 120);
        passwordBox.setFillColor(Color::White);
        loginButton.setPosition(200, 200);
        loginButton.setFillColor(Color::Green);
        loginText.setPosition(225, 205);
        registerButton.setPosition(350, 200);
        registerButton.setFillColor(Color::Blue);
        registerText.setPosition(365, 205);
        usernameText.setPosition(205, 52);
        usernameText.setFillColor(Color::Black);
        passwordText.setPosition(205, 122);
        passwordText.setFillColor(Color::Black);

    }
string UserManager::getTimestamp() {
    return getCurrentTimestamp();
}
bool UserManager::loginUser(const std::string& username, const std::string& password) {
    std::ifstream file(filename);
    std::string line, user, pass;
    while (getline(file, line)) {
        stringstream ss(line);
        ss >> user >> pass;
        cout << user << "  " << pass << endl;
        
        if (user == username&&password==pass)
        {
            name = username;
            return true;
        }

    }
    return false;
}
bool UserManager::registerUser(User& user) {
    if (usernameExists(user.getUsername())) return false;
    ofstream file(filename, std::ios::app);
    file << user.getInfo() << "\n";
    name = user.getUsername();
    return true;
}
string UserManager::getCurrentTimestamp() {
    // Portable replacement for the MSVC-only ctime_s
    time_t now = time(nullptr);
    char buffer[32];
    strftime(buffer, sizeof(buffer), "%a %b %d %H:%M:%S %Y", localtime(&now));
    return std::string(buffer);
}

bool UserManager::usernameExists(const string& username) {
    ifstream file(filename);
    string line, user;
    while (getline(file, line)) {
        stringstream ss(line);
        ss >> user;
        if (user == username)
        {
            name = user;
            return true;
        }
    }
    return false;
}
void UserManager::draw(RenderWindow& window)
{
    window.clear(Color(220, 220, 220));
    window.draw(usernameLabel);
    window.draw(passwordLabel);
    window.draw(usernameBox);
    window.draw(passwordBox);
    window.draw(loginButton);
    window.draw(registerButton);
    window.draw(loginText);
    window.draw(registerText);
    window.draw(usernameText);
    window.draw(passwordText);
    window.draw(message);
}