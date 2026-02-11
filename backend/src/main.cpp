#include "../include/crow_all.h"
#include "../include/sqlite3.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>  // For std::pair

// Your log function to insert data into the SQLite database
void log_to_db(int level, std::string status) {
    sqlite3* DB;
    int exit = sqlite3_open("../database/water_data.db", &DB);

    if (exit != SQLITE_OK) {
        std::cerr << "Error opening database!" << std::endl;
        return;
    }

    std::string sql = "INSERT INTO water_readings (tank_level, status) VALUES (" 
                      + std::to_string(level) + ", '" + status + "');";

    char* messageError;
    exit = sqlite3_exec(DB, sql.c_str(), NULL, 0, &messageError);
    
    if (exit != SQLITE_OK) {
        std::cerr << "Insert Error: " << messageError << std::endl;
        sqlite3_free(messageError);
    } else {
        std::cout << "Data logged successfully to water_data.db" << std::endl;
    }
    sqlite3_close(DB);
}
// NEW: Function to get the latest reading from DB
std::pair<int, std::string> get_latest_reading() {
    sqlite3* DB;
    int exit = sqlite3_open("../database/water_data.db", &DB);
    if (exit != SQLITE_OK) {
        std::cerr << "Error opening DB for read" << std::endl;
        return {50, "Normal"};  // Default fallback
    }

    // Ensure table exists (safe to run every time)
    std::string create_sql = "CREATE TABLE IF NOT EXISTS water_readings ("
                             "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                             "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,"
                             "tank_level INTEGER,"
                             "status TEXT);";
    sqlite3_exec(DB, create_sql.c_str(), NULL, 0, NULL);

    // Get latest row
    std::string query = "SELECT tank_level, status FROM water_readings ORDER BY id DESC LIMIT 1;";
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(DB, query.c_str(), -1, &stmt, NULL) == SQLITE_OK) {
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            int level = sqlite3_column_int(stmt, 0);
            const unsigned char* status_text = sqlite3_column_text(stmt, 1);
            std::string status = status_text ? std::string(reinterpret_cast<const char*>(status_text)) : "Normal";
            sqlite3_finalize(stmt);
            sqlite3_close(DB);
            return {level, status};
        }
    }
    sqlite3_finalize(stmt);
    sqlite3_close(DB);
    return {50, "Normal"};  // Default if no data yet
}

int main() {
    crow::SimpleApp app;

    // Set templates folder for mustache
    crow::mustache::set_base("templates");

    // Serve static files (CSS, JS) — FIXED: void lambda, no return res, compatible ends_with
    CROW_ROUTE(app, "/assets/<path>")
    ([](const crow::request&, crow::response& res, std::string file_path) {
        std::ifstream in("assets/" + file_path, std::ifstream::binary);
        if (!in) {
            res.code = 404;
            res.body = "File not found";
            res.end();
            return;
        }

        std::ostringstream contents;
        contents << in.rdbuf();
        in.close();
        res.body = contents.str();

        // Backward-compatible check for file extension (instead of ends_with)
        if (file_path.size() >= 4 && file_path.substr(file_path.size() - 4) == ".css") {
            res.set_header("Content-Type", "text/css");
        } else if (file_path.size() >= 3 && file_path.substr(file_path.size() - 3) == ".js") {
            res.set_header("Content-Type", "application/javascript");
        } else {
            res.set_header("Content-Type", "text/plain");
        }

        res.end();  // Just end — no return res!
    });

    // Root route: Render your index.html dashboard
    CROW_ROUTE(app, "/")([](){
        auto page = crow::mustache::load("index.html");
        return page.render();  // This shows your full HTML!
    });

    // Optional test route to log data
    CROW_ROUTE(app, "/log")
    .methods("GET"_method)
    ([](const crow::request& req){
        auto level_str = req.url_params.get("level");
        int level = level_str ? std::stoi(level_str) : 50;
        std::string status = (level > 30) ? "Normal" : "Low";
        log_to_db(level, status);
        return "Logged level: " + std::to_string(level) + "%";
    });
    CROW_ROUTE(app, "/api/status")([](){
    auto [level, status] = get_latest_reading();
    
    // Return JSON
    crow::json::wvalue json;
    json["level"] = level;
    json["status"] = (status == "Normal" || status == "ON") ? "ON" : "OFF";  // Map to your UI
    return json;
});

    std::cout << "Server running! Open http://localhost:8080/ in your browser" << std::endl;
    app.port(8080).multithreaded().run();
}
