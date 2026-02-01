#include "UserService.h"
#include <iostream>
#include <stdexcept>

UserService::UserService(shared_ptr<IUserRepository> repo) : repo(move(repo)){}

bool UserService::RegisterUser(const Userdata& data){
    // Use checkField()
    if (repo->checkField("username", data.username)){
        throw runtime_error("Username already exists");
    }
    if (repo->checkField("email", data.email)){
        throw runtime_error("Email already exists");
    }

    // Use createUser()
    try {
        
        return repo->createUser(data);
    }
    catch (const std::exception& e) {
        cout << "Service ERROR: " << e.what() << endl;
        throw; 
    }
}

bool UserService::LoginUser(const string& username, const string& password){
    // Use verifyLogin()
    return repo->verifyLogin(username, password);
}

bool UserService::ResetPass(const string& username, const string& oldpass, const std::string& newpass, const std::string& confirmpass){
    // Use updatePassword()
    if (newpass != confirmpass)
        throw std::runtime_error("Passwords do not match");
    
    if (!repo->verifyLogin(username, oldpass))
        throw std::runtime_error("Old password incorrect");
    
    return repo->updatePassword(username, newpass);
}

bool UserService::UpdateProfile(const string& username, const string& displayName){
    // Use updateDisplayName()
    return repo->updateDisplayName(username, displayName);
}

bool UserService::UpdateAvatar(const string& username, const string& avatarUrl){
    // Use updateAvatar()
    return repo->updateAvatar(username, avatarUrl);
}

map<string,string> UserService::getProfile(const string& username){
    // Use getUser()
    return repo->getUser(username);
}
