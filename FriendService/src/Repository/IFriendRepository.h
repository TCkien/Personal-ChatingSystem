#pragma once
#include <string>
#include <vector>

struct UserInfo{
    std::string username;
    std::string displayname;
    bool isFriend;
    bool requestSend;
};

class IFriendRepository {
    public:
        virtual std::vector<UserInfo> searchUsers(const std::string& keyword,const std::string& currentUser) = 0;
        virtual bool sendFriendRequest(const std::string& from,const std::string& to) = 0;
        virtual bool acceptFriendRequest(const std::string& from,const std::string& to) = 0;
        virtual bool rejectFriendRequest(const std::string& from,const std::string& to) = 0;
        virtual bool unfriend(const std::string& u1,const std::string& u2) = 0;
        virtual std::vector<std::string> listFriends(const std::string& user) = 0;
        virtual ~IFriendRepository() = default;
};