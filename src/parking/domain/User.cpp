#include <domain/User.h>

User::User(string id, string name) : userId(std::move(id)), name(std::move(name)) {
    if(userId.empty() || this->name.empty()) {
        throw invalid_argument("User ID and name cannot be empty.");
    }
}
const string& User::getUserId() const { return userId; }
const string& User::getUserName() const { return name; }
void User::updateUserName(string newName) { 
    if(newName.empty()) {
        throw invalid_argument("User name cannot be empty.");
    }
    name = std::move(newName); 
}