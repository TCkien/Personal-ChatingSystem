#pragma once
#include <string>
#include <map>

struct Userdata{
    std::string username, displayName, email, password, usertype, avatar;
};

class IUserRepository{
    public:
        virtual bool createUser(const Userdata& data)=0;
        virtual bool checkField(const std::string&, const std::string&) = 0;
        virtual bool verifyLogin(const std::string&, const std::string&) = 0;
        virtual bool updatePassword(const std::string&, const std::string&) = 0;
        virtual bool updateDisplayName(const std::string&, const std::string&) = 0;
        virtual bool updateAvatar(const std::string&, const std::string&) = 0;
        virtual std::map<std::string,std::string> getUser(const std::string&) = 0;
        virtual ~IUserRepository() = default;
};