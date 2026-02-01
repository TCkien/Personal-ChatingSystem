#pragma once
#include "IMessageRepository.h"
#include "../Utility/db.h"

using namespace std;

class MySQLMessageRepository : public IMessageRepository {
private:
    shared_ptr<sql::Connection> conn;
public:
    MySQLMessageRepository();
    int sendMessage(const string&, const string&, const string&) override;
    vector<Message> getConversation(const string&, const string&) override;
    vector<Message> getUnreadMessages(const string&, const string&) override;
    bool markAsRead(const string&, const string&) override;
    bool revokeMessage(int, const string&) override;
    bool deleteConversation(const string&, const string&) override;
};
