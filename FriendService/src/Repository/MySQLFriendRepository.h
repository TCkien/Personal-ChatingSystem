#pragma once
#include "IFriendRepository.h"
#include "../Utility/db.h"

using namespace std;

class MySQLFriendRepository : public IFriendRepository {
private:
    shared_ptr<sql::Connection> conn;
public:
    MySQLFriendRepository();
    vector<UserInfo> searchUsers(const string&, const string&) override;
    bool sendFriendRequest(const string&, const string&) override;
    bool acceptFriendRequest(const string&, const string&) override;
    bool rejectFriendRequest(const string&, const string&) override;
    bool unfriend(const string&, const string&) override;
    vector<string> listFriends(const string&) override;
};