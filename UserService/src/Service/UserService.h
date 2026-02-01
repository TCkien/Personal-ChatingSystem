#pragma once
#include "../Repository/IUserRepository.h"
#include <memory>

using namespace std;

class UserService{
    private:
        shared_ptr<IUserRepository> repo;
    public:
        explicit UserService(shared_ptr<IUserRepository> repo);
        bool RegisterUser(const Userdata& data);
        bool LoginUser(const string& username, const string& password);
        bool ResetPass(const string& username, const string& oldpass, const std::string& newpass, const std::string& confrimpass);
        bool UpdateProfile(const string& username, const string& displayname);
        bool UpdateAvatar(const string& username, const string& avatar);
        map<string,string> getProfile(const string& username);
};