#include "MySQLFriendRepository.h"

MySQLFriendRepository::MySQLFriendRepository() {
    conn = DB::get();
}

vector<UserInfo>MySQLFriendRepository::searchUsers(const string& keyword, const string& currentUser) {
    vector<UserInfo> results;
    string like = "%" + keyword + "%";

    auto stmt = unique_ptr<sql::PreparedStatement>(
        conn->prepareStatement(
            "SELECT u.username, u.displayname, "
            "EXISTS(SELECT 1 FROM friends f "
            "JOIN users cu ON cu.username=? "
            "WHERE f.user_id = LEAST(cu.id, u.id) AND f.friend_id = GREATEST(cu.id, u.id)) AS is_friend, "
            "EXISTS(SELECT 1 FROM friend_requests r "
            "JOIN users cu ON cu.username=? "
            "WHERE r.sender_id=cu.id AND r.receiver_id=u.id) AS sent "
            "FROM users u "
            "WHERE u.username LIKE ? OR u.displayname LIKE ?"
        )
    );

    stmt->setString(1, currentUser);
    stmt->setString(2, currentUser);
    stmt->setString(3, like);
    stmt->setString(4, like);

    auto res = stmt->executeQuery();
    while (res->next()) {
        string username = res->getString("username");
        if (res->getString("username") == currentUser) continue;

        results.push_back({
            username,
            res->getString("displayname"),
            res->getBoolean("is_friend"),
            res->getBoolean("sent")
        });
    }
    return results;
}

bool MySQLFriendRepository::sendFriendRequest(const string& from, const string& to){
    unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(
        "INSERT INTO friend_requests(sender_id, receiver_id) "
        "SELECT u1.id, u2.id "
        "FROM users u1, users u2 "
        "WHERE u1.username=? AND u2.username=? "
        "AND NOT EXISTS ( "
        "   SELECT 1 FROM friends f "
        "   WHERE f.user_id = LEAST(u1.id, u2.id) "
        "   AND f.friend_id = GREATEST(u1.id, u2.id) "
        ") "
        "AND NOT EXISTS ( "
        "   SELECT 1 FROM friend_requests r "
        "   WHERE (r.sender_id=u1.id AND r.receiver_id=u2.id) "
        "      OR (r.sender_id=u2.id AND r.receiver_id=u1.id) "
        ")"
    ));
    stmt->setString(1, from);
    stmt->setString(2, to);
    return stmt->executeUpdate() > 0;
}

bool MySQLFriendRepository::acceptFriendRequest(const string& from, const string& to){
    try {
        conn->setAutoCommit(false);
        unique_ptr<sql::PreparedStatement> stmt1(conn->prepareStatement(
            "INSERT IGNORE INTO friends(user_id, friend_id) "
            "SELECT LEAST(u1.id, u2.id), GREATEST(u1.id, u2.id) "
            "FROM users u1, users u2 "
            "WHERE u1.username=? AND u2.username=?"
        ));
        stmt1->setString(1, from);
        stmt1->setString(2, to);
        stmt1->executeUpdate();

        unique_ptr<sql::PreparedStatement> stmt2(conn->prepareStatement(
            "DELETE FROM friend_requests "
            "WHERE sender_id=(SELECT id FROM users WHERE username=?) "
            "AND receiver_id=(SELECT id FROM users WHERE username=?)"
        ));
        stmt2->setString(1, from);
        stmt2->setString(2, to);

        stmt2->executeUpdate();
        conn->setAutoCommit(true);
        conn->commit();
        return true;
    } catch (...) {
        conn->rollback();
        conn->setAutoCommit(true);
        return false;
    }
}


bool MySQLFriendRepository::rejectFriendRequest(const string& from, const string& to){
    unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(
            "DELETE FROM friend_requests "
            "WHERE sender_id=(SELECT id FROM users WHERE username=?) "
            "AND receiver_id=(SELECT id FROM users WHERE username=?)"
    ));
    stmt->setString(1, from);
    stmt->setString(2, to);
    return stmt->executeUpdate() > 0;
}

bool MySQLFriendRepository::unfriend(const string& u1, const string& u2){
    unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(
            "DELETE FROM friends "
            "WHERE user_id = LEAST((SELECT id FROM users WHERE username=?),"
            "(SELECT id FROM users WHERE username=?)) "
            "AND friend_id = GREATEST((SELECT id FROM users WHERE username=?),"
            "(SELECT id FROM users WHERE username=?))"
    ));
    stmt->setString(1, u1);
    stmt->setString(2, u2);
    stmt->setString(3, u1);
    stmt->setString(4, u2);
    return stmt->executeUpdate() > 0;
}

vector<string>MySQLFriendRepository::listFriends(const string& user){
    vector<string> list;

    unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(
            "SELECT u.username FROM friends f "
            "JOIN users me ON me.username=? "
            "JOIN users u ON (u.id = f.user_id OR u.id = f.friend_id) "
            "WHERE me.id IN (f.user_id, f.friend_id) "
            "AND u.id != me.id"
    ));
    stmt->setString(1, user);

    auto rs = stmt->executeQuery();
    while (rs->next()) {
        list.push_back(rs->getString("username"));
    }
    return list;
}
