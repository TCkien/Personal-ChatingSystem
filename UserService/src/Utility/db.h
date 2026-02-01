// db.h
#pragma once
#include <mysql_connection.h>
#include <cppconn/driver.h>
#include <cppconn/exception.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <memory>

class DB {
public:
    static std::shared_ptr<sql::Connection> get() {
        static sql::Driver* driver = get_driver_instance();
        static std::shared_ptr<sql::Connection> conn(
            driver->connect("tcp://127.0.0.1:3306", "chatuser", "chatpass")
        );
        conn->setSchema("chat_app");
        return conn;
    }
};
