#pragma once

#include <iostream>
#include <string>
using namespace std;

class User {
    string userId;
    string name;
public:
    User(string id, string name);
    const string& getUserId() const;
    const string& getUserName() const;
    void updateUserName(string newName);
};