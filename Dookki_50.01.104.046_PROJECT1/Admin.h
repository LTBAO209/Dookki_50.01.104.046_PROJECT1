#pragma once
#include <string>
using namespace std;

class Admin {
private:
    string username;
    string password;

public:
    Admin(const string &username, const string &password);
    string getUsername() const;
    string getPassword() const;
    bool xacThuc(const string& user, const string& pass) const;
};