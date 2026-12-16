#pragma once

#include "Database.h"

class DatabaseManager
{
private:
    Database& database;

public:
    // Constructor
    DatabaseManager(Database& database);

    // Create all database tables
    void createTables();

    // Create individual tables
    void createRoomsTable();
    void createCustomersTable();
    void createBookingsTable();
    void createInvoicesTable();
};