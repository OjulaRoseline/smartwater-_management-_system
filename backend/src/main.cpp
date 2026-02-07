#include "../include/crow_all.h"
#include "../include/sqlite3.h"
#include <iostream>

// Function to log a reading into your schema-defined table
void log_to_db(int level, std::string status) {
    sqlite3* DB;
    // We go UP one folder (..) then into the database folder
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

int main() {
    crow::SimpleApp app;
    CROW_ROUTE(app, "/")([](){
        auto page = crow::mustache::load("index.html");
        return page.render();
    });

    app.port(8080).run();
}