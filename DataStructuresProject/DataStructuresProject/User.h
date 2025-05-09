#pragma once
#include<string>
using namespace std;
class User
{
	string username, password;
public:
	User()
	{
	}
	User(string name, string pass);
	string getInfo();
	string getUsername();
};

