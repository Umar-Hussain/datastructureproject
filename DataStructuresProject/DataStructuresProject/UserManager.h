#pragma once
#include<string>
#include<SFML/Graphics.hpp>
#include <time.h>
#include<fstream>
#include"User.h"
using namespace sf;
#include<sstream>

using namespace std;
class UserManager
{
    string name;
    
    bool loginSuccess;
    string activeBox;
    Font font;
    Text usernameLabel;
    Text passwordLabel;
    Text message;
    Text loginText;
    Text registerText;
    Text passwordText;
    Text usernameText;
    string usernameStr;
    string passwordStr;
   RectangleShape usernameBox;
   RectangleShape passwordBox;
   RectangleShape loginButton;
   RectangleShape registerButton;
	string filename="users.txt";
public:
    UserManager();
    string getCurrentTimestamp();

    bool usernameExists(const string& username);

    bool registerUser(User& user);

    bool loginUser(const string& username, const string& password);
    string getUsername()
    {
        return name;
    }

    string getTimestamp();

    void draw(RenderWindow& window);
    void handleEvent(Event& event) {
        // Mouse clicks
        if (event.type == Event::MouseButtonPressed) {
            Vector2f mouse(event.mouseButton.x, event.mouseButton.y);

            if (usernameBox.getGlobalBounds().contains(mouse)) {
                activeBox = "username";
            }
            else if (passwordBox.getGlobalBounds().contains(mouse)) {
                activeBox = "password";
            }

            // Login button
            if (loginButton.getGlobalBounds().contains(mouse)) {
                string user = usernameText.getString();
                string pass = passwordText.getString();
                if (loginUser(user, pass)) {
                    message.setString("Login Successful");
                    message.setFillColor(Color::Green);
                    loginSuccess = true;
                    
                }
                else {
                    message.setString("Invalid Credentials");
                    message.setFillColor(Color::Red);
                    loginSuccess = false;
                    
                }
            }

          
         // Register button
            if (registerButton.getGlobalBounds().contains(mouse)) {
                string user = usernameText.getString();
                string pass = passwordText.getString();

                if (user.empty() || pass.empty()) {
                    message.setString("Username or Password is empty!");
                    message.setFillColor(Color::Red);
                    loginSuccess = false;
                }
                else {
                    User newUser(user, pass);
                    if (registerUser(newUser)) {
                        message.setString("User Registered");
                        message.setFillColor(Color::Green);
                        loginSuccess = true;
                    }
                    else {
                        message.setString("Username already exists");
                        message.setFillColor(Color::Red);
                        loginSuccess = false;
                    }
                }
            }

        }

        // Keyboard typing
        if (event.type == Event::TextEntered) {
            if (event.text.unicode == 8) { // Backspace
                if (activeBox == "username" && !usernameStr.empty())
                    usernameStr.pop_back();
                else if (activeBox == "password" && !passwordStr.empty())
                    passwordStr.pop_back();
            }
            else if (event.text.unicode < 128 && event.text.unicode >= 32) {
                if (activeBox == "username")
                    usernameStr += static_cast<char>(event.text.unicode);
                else if (activeBox == "password")
                    passwordStr += static_cast<char>(event.text.unicode);
            }

            usernameText.setString(usernameStr);
            passwordText.setString(passwordStr);
        }
    }

    bool getLogin()
    {
        return loginSuccess;
    }


};

