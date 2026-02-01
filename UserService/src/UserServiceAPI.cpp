#include "Utility/httplib.h"
#include <nlohmann/json.hpp>
#include "Service/UserService.h"
#include "Repository/MySQLUserRepository.h"
#include <memory>

using namespace std;

using json = nlohmann::json;

int main() {
    httplib::Server server;

    auto repo = make_shared<MySQLUserRepository>();
    UserService service(repo);

    // ===== CORS MIDDLEWARE =====
    server.set_pre_routing_handler([](const httplib::Request& req, httplib::Response& res) {

        res.set_header("Access-Control-Allow-Origin", "http://127.0.0.1:5000");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");
        res.set_header("Access-Control-Allow-Credentials", "true");

        // Handle preflight OPTIONS request
        if (req.method == "OPTIONS") {
            res.status = 204; // No Content
            return httplib::Server::HandlerResponse::Handled;
        }

        return httplib::Server::HandlerResponse::Unhandled;
    });

    // REGISTER
    server.Post("/user/register", [&](const httplib::Request& req, httplib::Response& res){
        try {
            
            auto body = json::parse(req.body);
            
            Userdata u;
            u.username = body["username"];
            u.email = body["email"];
            u.password = body["password"];
            u.displayName = body["displayName"];
            u.avatar = body.value("avatar", "");
            u.usertype = body.value("usertype", "user");
            
            bool ok = service.RegisterUser(u);
            
            res.set_content(json{{"success", ok}}.dump(), "application/json");
        } catch (...) {
            res.status = 400;
            res.set_content("{\"error\":\"invalid request\"}", "application/json");
        }
    });

    // LOGIN
    server.Post("/user/login", [&](const httplib::Request& req, httplib::Response& res){
        auto body = json::parse(req.body);
        bool ok = service.LoginUser(body["username"], body["password"]);
        res.set_content(json{{"success", ok}}.dump(), "application/json");
    });

    // GET PROFILE
    server.Get(R"(/user/(.+))", [&](const httplib::Request& req, httplib::Response& res){
        string username = req.matches[1];
        
        auto data = service.getProfile(username);
        
        json result;
        for (auto &[k, v] : data)
            result[k] = v;
        
        res.set_content(result.dump(), "application/json");
    });

    // UPDATE DISPLAY NAME
    server.Put(R"(/user/(.+)/displayname)", [&](const httplib::Request& req, httplib::Response& res){
        string username = req.matches[1];
        auto body = json::parse(req.body);
        bool ok = service.UpdateProfile(username, body["displayName"]);
        res.set_content(json{{"success", ok}}.dump(), "application/json");
    });

    // UPDATE AVATAR
    server.Put(R"(/user/(.+)/avatar)", [&](const httplib::Request& req, httplib::Response& res){
        string username = req.matches[1];
        auto body = json::parse(req.body);
        bool ok = service.UpdateAvatar(username, body["avatar"]);
        res.set_content(json{{"success", ok}}.dump(), "application/json");
    });

    // CHANGE PASSWORD
    server.Put(R"(/user/(.+)/password)", [&](const httplib::Request& req, httplib::Response& res){
        
        string username = req.matches[1];
        auto body = json::parse(req.body);
        
        try {
            
            bool ok = service.ResetPass(
                username,
                body["oldPassword"],
                body["newPassword"],
                body["confirmPassword"]
            );

            res.set_content(json{{"success", ok}}.dump(), "application/json");
        } catch (const exception& e) {
            res.status = 400;
            res.set_content(json{{"error", e.what()}}.dump(), "application/json");
        }
    });


    cout << "User Service running on port 9001...\n";
    server.listen("0.0.0.0", 9001);
}
