#include "MySQLUserRepository.h"
#include "../Utility/crypto.h"

MySQLUserRepository::MySQLUserRepository(){
    conn = DB::get();
}

bool MySQLUserRepository::createUser(const Userdata& data){
    unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(
        "INSERT INTO users (username, displayname, email, password, usertype, avatar)"
        "VALUE(?,?,?,?,?,?)"
    ));
    stmt->setString(1, data.username);
    stmt->setString(2, data.displayName);
    stmt->setString(3, data.email);
    stmt->setString(4, PasswordHasher::hash(data.password));
    stmt->setString(5, data.usertype);
    stmt->setString(6, data.avatar);
    return stmt->executeUpdate() > 0;
}

bool MySQLUserRepository::checkField(const string& field, const string& value){
    if(field != "username" && field != "email")
        return false;
    unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(
        "SELECT 1 FROM users WHERE " + field + " =? LIMIT 1"
    ));
    stmt->setString(1, value);
    auto res = stmt->executeQuery(); 
    return res->next(); // If there a row will return true
}

bool MySQLUserRepository::verifyLogin(const string& username, const string& password){
    unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(
        "SELECT password FROM users WHERE username = ?"
    ));
    stmt->setString(1, username);
    auto res = stmt->executeQuery(); 
    if(!res->next())
        return 0;
    return PasswordHasher::verify(password, res->getString("password"));
}

bool MySQLUserRepository::updatePassword(const string& username, const string& passnew){
    unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(
        "UPDATE users SET password = ? WHERE username = ?"
    ));
    stmt->setString(1, passnew);
    stmt->setString(2, username);
    return stmt->executeUpdate() > 0;
}

bool MySQLUserRepository::updateDisplayName(const string& username, const string& newname){
    unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(
        "UPDATE users SET displayname = ? WHERE username = ?"
    ));
    stmt->setString(1, newname);
    stmt->setString(2, username);
    return stmt->executeUpdate() > 0;
}
bool MySQLUserRepository::updateAvatar(const string& username, const string& newavatar){
    unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(
        "UPDATE users SET avatar = ? WHERE username = ?"
    ));
    stmt->setString(1, newavatar);
    stmt->setString(2, username);
    return stmt->executeUpdate() > 0;
}
map<string,string> MySQLUserRepository::getUser(const string& username){
    unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(
        "SELECT username, displayname, email, password, usertype, avatar "
        "FROM users WHERE username = ?"
    ));
    stmt->setString(1, username);
    auto res = stmt->executeQuery();
    if(!res->next())
        return {};
    return {
        {"username", res->getString("username")},
        {"displayname", res->getString("displayname")},
        {"email", res->getString("email")},
        {"usertype", res->getString("usertype")},
        {"avatar", res->getString("avatar")}
    };
}