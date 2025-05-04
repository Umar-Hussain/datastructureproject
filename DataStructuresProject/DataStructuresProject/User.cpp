#include "User.h"

User::User(string name, string pass)
{
	this->username = name;
	this->password = pass;
}
string User::getInfo()
{
	return username + " " + password;;
}
string User::getUsername()
{
	return username;
}