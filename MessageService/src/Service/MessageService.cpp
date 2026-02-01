#include "MessageService.h"

MessageService::MessageService(shared_ptr<IMessageRepository> repo) : repo(repo){}

int MessageService::sendMessage(const string& from, const string& to, const string& content){
    if (from.empty() || to.empty() || content.empty())
        return -1;
    return repo->sendMessage(from, to, content);
}

vector<Message> MessageService::getChat(const string& u1, const string& u2){
    return repo->getConversation(u1, u2);
}

vector<Message> MessageService::getUnread(const string& receiver, const string& sender){
    return repo->getUnreadMessages(receiver, sender);
}

bool MessageService::readMessages(const string& receiver, const string& sender){
    return repo->markAsRead(receiver, sender);
}

bool MessageService::revoke(int MessageId, const string& requester){
    return repo->revokeMessage(MessageId, requester);
}

bool MessageService::deleteChat(const string& u1, const string& u2){
    return repo->deleteConversation(u1, u2);
}
