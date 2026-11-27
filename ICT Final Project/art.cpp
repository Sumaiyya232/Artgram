#include "crow_all.h"
#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

int main() {
    crow::SimpleApp app;

    // Receive submitted art
    CROW_ROUTE(app, "/api/submit_art").methods("POST"_method)([](const crow::request& req) {
        try {
            auto data = json::parse(req.body);
            std::ofstream file("submissions.txt", std::ios::app);
            file << "Name: " << data["name"] << "\n";
            file << "Email: " << data["email"] << "\n";
            file << "Phone: " << data["phone"] << "\n";
            file << "Title: " << data["art_title"] << "\n";
            file << "Description: " << data["description"] << "\n";
            file << "--------------------------\n";
            return crow::response(200, "Success");
        } catch (...) {
            return crow::response(400, "Invalid data");
        }
    });

    app.port(18080).multithreaded().run();
}
