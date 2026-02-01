#pragma once 
#include "../Repository/IFriendRepository.h"
#include <memory>

using namespace std;

class FriendService{
    private:
        shared_ptr<IFriendRepository> repo;
    public:
        explicit FriendService(shared_ptr<IFriendRepository> repo);
        vector<string> getFriends(const string& user);
        vector<UserInfo> search(const string& keyword, const string& currentUser);
        bool sendRequest(const string& from, const string& to);
        bool acceptRequest(const string& from, const string& to);
        bool rejectRequest(const string& from, const string& to);
        bool removeFriend(const string& u1, const string& u2);
};
