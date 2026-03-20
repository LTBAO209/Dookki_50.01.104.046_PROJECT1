#include "Admin.h"
using namespace std;

Admin::Admin(const string& username, const string& password) {
    this->username = username;
    this->password = password;
}

string Admin::getUsername() const {
    return username;
}

string Admin::getPassword() const {
    return password;
}

bool Admin::xacThuc(const string& user, const string& pass) const {
    return (username == user && password == pass);
}