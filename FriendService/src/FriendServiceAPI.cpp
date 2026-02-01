#include "Utility/httplib.h"
#include <nlohmann/json.hpp>
#include "Service/FriendService.h"
#include "Repository/MySQLFriendRepository.h"

using json = nlohmann::json;

int main() {
    httplib::Server server;

    auto repo = std::make_shared<MySQLFriendRepository>();
    FriendService service(repo);

    // SEARCH USERS
    server.Get(R"(/friend/search)", [&](const httplib::Request& req, httplib::Response& res){
        std::string keyword = req.get_param_value("q");
        std::string currentUser = req.get_param_value("user");

        auto users = service.search(keyword, currentUser);

        json j = json::array();
        for (auto& u : users) {
            j.push_back({
                {"username", u.username},
                {"displayname", u.displayname},
                {"isFriend", u.isFriend},
                {"requestSent", u.requestSend}
            });
        }

        res.set_content(j.dump(), "application/json");
    });

    // SEND FRIEND REQUEST
    server.Post("/friend/request", [&](const httplib::Request& req, httplib::Response& res){
        auto body = json::parse(req.body);
        
        try {
            bool ok = service.sendRequest(body["from"], body["to"]);
            res.set_content(json{{"success", ok}}.dump(), "application/json");
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(json{{"error", e.what()}}.dump(), "application/json");
        }
    });

    // ACCEPT REQUEST
    server.Post("/friend/accept", [&](const httplib::Request& req, httplib::Response& res){
        auto body = json::parse(req.body);
        bool ok = service.acceptRequest(body["from"], body["to"]);
        res.set_content(json{{"success", ok}}.dump(), "application/json");
    });

    // REJECT REQUEST
    server.Post("/friend/reject", [&](const httplib::Request& req, httplib::Response& res){
        auto body = json::parse(req.body);
        bool ok = service.rejectRequest(body["from"], body["to"]);
        res.set_content(json{{"success", ok}}.dump(), "application/json");
    });

    // UNFRIEND
    server.Delete(R"(/friend/(.+)/(.+))", [&](const httplib::Request& req, httplib::Response& res){
        std::string u1 = req.matches[1];
        std::string u2 = req.matches[2];

        bool ok = service.removeFriend(u1, u2);
        res.set_content(json{{"success", ok}}.dump(), "application/json");
    });

    // LIST FRIENDS
    server.Get(R"(/friend/(.+))", [&](const httplib::Request& req, httplib::Response& res){
        std::string user = req.matches[1];

        auto friends = service.getFriends(user);

        json j = friends;
        res.set_content(j.dump(), "application/json");
    });

    std::cout << "Friend service running on port 8081...\n";
    server.listen("0.0.0.0", 8081);
}
