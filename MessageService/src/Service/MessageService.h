#pragma once
#include "../Repository/IMessageRepository.h"
#include <memory>
#include <string>
#include <vector>

using namespace std;

class MessageService {
    private:
        shared_ptr<IMessageRepository> repo;

    public:
        explicit MessageService(shared_ptr<IMessageRepository> repo);
        int sendMessage(const string& from, const string& to, const string& content);
        vector<Message> getChat(const string& u1, const string& u2);
        vector<Message> getUnread(const string& receiver, const string& sender);
        bool readMessages(const string& receiver, const string& sender);
        bool revoke(int MessageId, const string& requester);
        bool deleteChat(const string& u1, const string& u2);
};
