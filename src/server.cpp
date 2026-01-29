#include "third_party/httplib.h"
#include "order.h"
#include <iostream>
#include <vector>
#include <string>
#include <mutex>

using namespace httplib;

// Global order storage
std::vector<Order> orders;
int nextOrderId = 1;
std::mutex mtx;

// Simple login credentials
const std::string VALID_USER = "user";
const std::string VALID_PASS = "1234";

int main() {
    Server svr;

    // Serve frontend files
    svr.set_mount_point("/", "./web");

    // LOGIN endpoint
    svr.Post("/login", [](const Request &req, Response &res) {
        std::string body = req.body;
        std::string username = "";
        std::string password = "";

        // Simple parsing
        auto pos = body.find("username=");
        if (pos != std::string::npos) {
            pos += 9;
            auto end = body.find("&", pos);
            username = body.substr(pos, end - pos);
        }

        pos = body.find("password=");
        if (pos != std::string::npos) {
            pos += 9;
            password = body.substr(pos);
        }

        if (username == VALID_USER && password == VALID_PASS) {
            res.set_content("{\"success\":true}", "application/json");
        } else {
            res.set_content("{\"success\":false}", "application/json");
        }
    });

    // GET /menu endpoint
    svr.Get("/menu", [](const Request&, Response &res) {
        res.set_content(R"([
            {"name":"Pizza","price":199},
            {"name":"Burger","price":149},
            {"name":"Pasta","price":179},
            {"name":"Sandwich","price":99},
            {"name":"Cold Drink","price":49}
        ])", "application/json");
    });

    // POST /order endpoint
    svr.Post("/order", [](const Request &req, Response &res) {
        std::string body = req.body;
        std::string name = "Unknown";
        int price = 0;

        auto pos1 = body.find("\"name\":\"");
        if(pos1 != std::string::npos) {
            pos1 += 8;
            auto pos2 = body.find("\"", pos1);
            name = body.substr(pos1, pos2 - pos1);
        }

        pos1 = body.find("\"price\":");
        if(pos1 != std::string::npos) {
            pos1 += 8;
            auto pos2 = body.find("}", pos1);
            price = std::stoi(body.substr(pos1, pos2 - pos1));
        }

        std::lock_guard<std::mutex> lock(mtx);
        Order order(nextOrderId++);
        order.name = name;
        order.price = price;
        order.status = "Pending";
        orders.push_back(order);

        std::string response = "{\"id\":" + std::to_string(order.id) +
                               ",\"name\":\"" + order.name +
                               "\",\"status\":\"" + order.status + "\"}";
        res.set_content(response, "application/json");
    });

    std::cout << "Server running at http://localhost:8080\n";
    svr.listen("0.0.0.0", 8080);
}
