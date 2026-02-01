#pragma once
#include <string>
#include <vector>

struct Message {
    int id;
    std::string sender;
    std::string receiver;
    std::string content;
    std::string status;
    std::string createdAt;
};
class IMessageRepository {
    public:
        virtual int sendMessage(const std::string& from,const std::string& to,const std::string& content) = 0;
        virtual std::vector<Message> getConversation(const std::string& u1,const std::string& u2) = 0;
        virtual std::vector<Message> getUnreadMessages(const std::string& receiver,const std::string& sender) = 0;
        virtual bool markAsRead(const std::string& receiver,const std::string& sender) = 0;
        virtual bool revokeMessage(int messageId,const std::string& requester) = 0;
        virtual bool deleteConversation(const std::string& u1,const std::string& u2) = 0;
        virtual ~IMessageRepository() = default;
};
