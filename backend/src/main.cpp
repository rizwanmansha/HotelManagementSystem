#include <iostream>
#include "httplib.h"
#include "Database.h"

using namespace std;

int main()
{
    try
    {
        // Connect to SQLite Database
        Database database("../database/hotel.db");

        if (!database.isConnected())
        {
            cout << "Database connection failed!" << endl;
            return 1;
        }

        cout << "SQLite Database Connected Successfully!" << endl;

        // Create Database Tables
        database.createTables();

        cout << "Database Tables Created Successfully!" << endl;

        // Create HTTP Server
        httplib::Server server;

        // Enable CORS
        server.set_default_headers({
            {"Access-Control-Allow-Origin", "*"},
            {"Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS"},
            {"Access-Control-Allow-Headers", "Content-Type"}
        });

        // Handle OPTIONS requests
        server.Options(R"(.*)", [](const httplib::Request& req,
                                  httplib::Response& res)
        {
            res.status = 200;
        });

        // Health Check API
        server.Get("/api/health", [](const httplib::Request& req,
                                     httplib::Response& res)
        {
            res.set_content(
                R"({"success":true,"message":"Hotel Management API is running!"})",
                "application/json"
            );
        });

        cout << "\nHotel Management API Server Started!" << endl;
        cout << "Server URL: http://localhost:8080" << endl;
        cout << "Health Check: http://localhost:8080/api/health" << endl;

        // Start Server
        server.listen("localhost", 8080);
    }
    catch (const exception& e)
    {
        cout << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}