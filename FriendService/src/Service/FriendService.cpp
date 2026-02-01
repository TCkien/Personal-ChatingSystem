#include "FriendService.h"
#include <stdexcept>

FriendService::FriendService(shared_ptr<IFriendRepository> repo) : repo(repo){}

vector<UserInfo> FriendService::search(const string& keyword, const string& currentUser){
    return repo->searchUsers(keyword, currentUser);
}

bool FriendService::sendRequest(const string& from, const string& to){
    return repo->sendFriendRequest(from, to);
}

bool FriendService::acceptRequest(const string& from, const string& to){
    return repo->acceptFriendRequest(from, to);
}

bool FriendService::rejectRequest(const string& from, const string& to){
    return repo->rejectFriendRequest(from, to);
}

bool FriendService::removeFriend(const string& u1, const string& u2){
    return repo->unfriend(u1, u2);
}

vector<string> FriendService::getFriends(const string& user){
    return repo->listFriends(user);
}
