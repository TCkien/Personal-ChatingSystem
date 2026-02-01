#include "MySQLMessageRepository.h"

MySQLMessageRepository::MySQLMessageRepository() {
    conn = DB::get();
}
int MySQLMessageRepository::sendMessage(const string& from, const string& to, const string& content){
    unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(
        "INSERT INTO friend_messages(sender_id, receiver_id, content, status) "
        "SELECT u1.id, u2.id, ?, 'SENT' "
        "FROM users u1, users u2 "
        "WHERE u1.username=? AND u2.username=? "
        "AND u1.id <> u2.id "
        "AND EXISTS ( "
        "   SELECT 1 FROM friends f "
        "   WHERE f.user_id = LEAST(u1.id, u2.id) "
        "   AND f.friend_id = GREATEST(u1.id, u2.id) "
        ")"
    ));
    stmt->setString(1, content);
    stmt->setString(2, from);
    stmt->setString(3, to);

    if (stmt->executeUpdate() == 0)
        return -1;

    auto rs = conn->createStatement()->executeQuery("SELECT LAST_INSERT_ID()");
    rs->next();
    return rs->getInt(1);
}

vector<Message>MySQLMessageRepository::getConversation(const string& u1, const string& u2){
    vector<Message> msgs;
    unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(
        "SELECT m.id, us.username sender, ur.username receiver, "
        "m.content, m.status, m.created_at "
        "FROM friend_messages m "
        "JOIN users us ON us.id=m.sender_id "
        "JOIN users ur ON ur.id=m.receiver_id "
        "WHERE (us.username=? AND ur.username=?) "
        "   OR (us.username=? AND ur.username=?) "
        "ORDER BY m.created_at"
    ));
    stmt->setString(1, u1);
    stmt->setString(2, u2);
    stmt->setString(3, u2);
    stmt->setString(4, u1);

    auto rs = stmt->executeQuery();
    while (rs->next()) {
        msgs.push_back({
            rs->getInt("id"),
            rs->getString("sender"),
            rs->getString("receiver"),
            rs->getString("content"),
            rs->getString("status"),
            rs->getString("created_at")
        });
    }
    return msgs;
}

vector<Message>MySQLMessageRepository::getUnreadMessages(const string& receiver,const string& sender){
    vector<Message> msgs;
    // 1) Mark messages as DELIVERED
    unique_ptr<sql::PreparedStatement> updateStmt(conn->prepareStatement(
        "UPDATE friend_messages m "
        "JOIN users us ON us.id=m.sender_id "
        "JOIN users ur ON ur.id=m.receiver_id "
        "SET m.status='DELIVERED' "
        "WHERE us.username=? AND ur.username=? "
        "AND m.status='SENT'"
    ));
    updateStmt->setString(1, sender);
    updateStmt->setString(2, receiver);
    updateStmt->executeUpdate();

    // 2) Fetch delivered messages
    unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(
        "SELECT m.id, us.username sender, ur.username receiver, "
        "m.content, m.status, m.created_at "
        "FROM friend_messages m "
        "JOIN users us ON us.id=m.sender_id "
        "JOIN users ur ON ur.id=m.receiver_id "
        "WHERE us.username=? AND ur.username=? "
        "AND m.status='DELIVERED'"
    ));
    stmt->setString(1, sender);
    stmt->setString(2, receiver);

    auto rs = stmt->executeQuery();
    while (rs->next()) {
        msgs.push_back({
            rs->getInt("id"),
            rs->getString("sender"),
            rs->getString("receiver"),
            rs->getString("content"),
            rs->getString("status"),
            rs->getString("created_at")
        });
    }
    return msgs;
}

bool MySQLMessageRepository::markAsRead(const string& receiver, const string& sender){
    unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(
        "UPDATE friend_messages m "
        "JOIN users us ON us.id=m.sender_id "
        "JOIN users ur ON ur.id=m.receiver_id "
        "SET m.status='READ' "
        "WHERE us.username=? AND ur.username=? "
        "AND m.status='DELIVERED'"
    ));
    stmt->setString(1, sender);
    stmt->setString(2, receiver);
    return stmt->executeUpdate() > 0;
}

bool MySQLMessageRepository::revokeMessage(int messageId, const string& requester){
    unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(
        "UPDATE friend_messages m "
        "JOIN users u ON u.id=m.sender_id "
        "SET m.status='REVOKED' "
        "WHERE m.id=? AND u.username=?"
    ));
    stmt->setInt(1, messageId);
    stmt->setString(2, requester);
    return stmt->executeUpdate() > 0;
}

bool MySQLMessageRepository::deleteConversation(const string& u1, const string& u2){
    unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(
        "DELETE m FROM friend_messages m "
        "JOIN users us ON us.id=m.sender_id "
        "JOIN users ur ON ur.id=m.receiver_id "
        "WHERE (us.username=? AND ur.username=?) "
        "   OR (us.username=? AND ur.username=?)"
    ));
    stmt->setString(1, u1);
    stmt->setString(2, u2);
    stmt->setString(3, u2);
    stmt->setString(4, u1);
    return stmt->executeUpdate() > 0;
}
