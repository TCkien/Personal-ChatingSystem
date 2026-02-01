#include "Utility/httplib.h"
#include <nlohmann/json.hpp>
#include "Service/MessageService.h"
#include "Repository/MySQLMessageRepository.h"

using json = nlohmann::json;

int main() {
    auto repo = make_shared<MySQLMessageRepository>();
    MessageService service(repo);

    httplib::Server svr;

    // 1) Send message
    svr.Post("/messages/send", [&](const httplib::Request& req, httplib::Response& res){
        auto body = json::parse(req.body);

        string from = body["from"];
        string to = body["to"];
        string content = body["content"];

        int id = service.sendMessage(from, to, content);

        if (id < 0) {
            res.status = 400;
            res.set_content(R"({"error":"send failed"})", "application/json");
            return;
        }

        res.set_content(json({{"messageId", id}}).dump(), "application/json");
    });

    // 2) Get conversation
    svr.Get("/messages/chat", [&](const httplib::Request& req, httplib::Response& res){
        auto u1 = req.get_param_value("u1");
        auto u2 = req.get_param_value("u2");

        auto msgs = service.getChat(u1, u2);
        json arr = json::array();

        for (auto& m : msgs) {
            arr.push_back({
                {"id", m.id},
                {"sender", m.sender},
                {"receiver", m.receiver},
                {"content", m.content},
                {"status", m.status},
                {"createdAt", m.createdAt}
            });
        }

        res.set_content(arr.dump(), "application/json");
    });

    // 3) Get unread messages
    svr.Get("/messages/unread", [&](const httplib::Request& req, httplib::Response& res){
        auto receiver = req.get_param_value("receiver");
        auto sender = req.get_param_value("sender");

        auto msgs = service.getUnread(receiver, sender);
        json arr = json::array();

        for (auto& m : msgs) {
            arr.push_back({
                {"id", m.id},
                {"sender", m.sender},
                {"receiver", m.receiver},
                {"content", m.content},
                {"status", m.status},
                {"createdAt", m.createdAt}
            });
        }

        res.set_content(arr.dump(), "application/json");
    });

    // 4) Mark as read
    svr.Post("/messages/read", [&](const httplib::Request& req, httplib::Response& res){
        auto body = json::parse(req.body);
        bool ok = service.readMessages(body["receiver"], body["sender"]);

        res.set_content(json({{"success", ok}}).dump(), "application/json");
    });

    // 5) Revoke message
    svr.Post("/messages/revoke", [&](const httplib::Request& req, httplib::Response& res){
        auto body = json::parse(req.body);
        bool ok = service.revoke(body["messageId"], body["requester"]);

        res.set_content(json({{"success", ok}}).dump(), "application/json");
    });

    // 6) Delete conversation
    svr.Delete("/messages/chat", [&](const httplib::Request& req, httplib::Response& res){
        auto u1 = req.get_param_value("u1");
        auto u2 = req.get_param_value("u2");

        bool ok = service.deleteChat(u1, u2);
        res.set_content(json({{"success", ok}}).dump(), "application/json");
    });

    cout << "Message API running on http://localhost:8082\n";
    svr.listen("0.0.0.0", 8081);
}
