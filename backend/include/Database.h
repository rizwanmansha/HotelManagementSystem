#pragma once

#include <sqlite3.h>
#include <string>

class Database
{
private:
    sqlite3* db;

public:
    // Constructor
    Database(const std::string& databasePath);

    // Destructor
    ~Database();

    // Execute SQL queries
    void execute(const std::string& sql);

    // Create database tables
    void createTables();

    // Get database connection
    sqlite3* getConnection() const;

    // Check database connection
    bool isConnected() const;
};