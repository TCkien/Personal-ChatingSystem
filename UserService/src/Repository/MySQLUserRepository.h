#pragma once
#include "../Utility/db.h"
#include "IUserRepository.h"
#include <memory>

using namespace std;

class MySQLUserRepository : public IUserRepository{
    private:
    shared_ptr<sql::Connection> conn;
    public:
        MySQLUserRepository();
        bool createUser(const Userdata& data) override;
        bool checkField(const string&, const string&) override;
        bool verifyLogin(const string&, const string&) override;
        bool updatePassword(const string&, const string&) override;
        bool updateDisplayName(const string&, const string&) override;
        bool updateAvatar(const string&, const string&) override;
        map<string,string> getUser(const string&) override;
};
