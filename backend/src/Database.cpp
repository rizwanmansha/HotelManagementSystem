#include "Database.h"
#include <stdexcept>

// Constructor
Database::Database(const std::string& databasePath)
{
    db = nullptr;

    int result = sqlite3_open(databasePath.c_str(), &db);

    if (result != SQLITE_OK)
    {
        std::string error = sqlite3_errmsg(db);

        if (db != nullptr)
        {
            sqlite3_close(db);
            db = nullptr;
        }

        throw std::runtime_error("Database connection failed: " + error);
    }
}

// Destructor
Database::~Database()
{
    if (db != nullptr)
    {
        sqlite3_close(db);
        db = nullptr;
    }
}

// Execute SQL queries
void Database::execute(const std::string& sql)
{
    char* errorMessage = nullptr;

    int result = sqlite3_exec(
        db,
        sql.c_str(),
        nullptr,
        nullptr,
        &errorMessage
    );

    if (result != SQLITE_OK)
    {
        std::string error = errorMessage ? errorMessage : "Unknown SQL error";

        sqlite3_free(errorMessage);

        throw std::runtime_error("SQL Error: " + error);
    }
}

// Create database tables
void Database::createTables()
{
    // Enable foreign key support
    execute("PRAGMA foreign_keys = ON;");

    // Rooms Table
    execute(
        "CREATE TABLE IF NOT EXISTS Rooms ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "roomNumber INTEGER UNIQUE NOT NULL,"
        "roomType TEXT NOT NULL,"
        "pricePerNight REAL NOT NULL,"
        "available INTEGER NOT NULL DEFAULT 1"
        ");"
    );

    // Customers Table
    execute(
        "CREATE TABLE IF NOT EXISTS Customers ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "fullName TEXT NOT NULL,"
        "email TEXT UNIQUE NOT NULL,"
        "phone TEXT NOT NULL"
        ");"
    );

    // Bookings Table
    execute(
        "CREATE TABLE IF NOT EXISTS Bookings ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "customerId INTEGER NOT NULL,"
        "roomId INTEGER NOT NULL,"
        "checkInDate TEXT NOT NULL,"
        "checkOutDate TEXT NOT NULL,"
        "bookingStatus TEXT NOT NULL,"
        "FOREIGN KEY (customerId) REFERENCES Customers(id),"
        "FOREIGN KEY (roomId) REFERENCES Rooms(id)"
        ");"
    );
        // Users Table
    execute(
        "CREATE TABLE IF NOT EXISTS Users ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "fullName TEXT NOT NULL,"
        "email TEXT UNIQUE NOT NULL,"
        "phone TEXT NOT NULL,"
        "passwordHash TEXT NOT NULL,"
        "passwordSalt TEXT NOT NULL,"
        "createdAt TEXT DEFAULT CURRENT_TIMESTAMP"
        ");"
    );
    // Invoices Table
    execute(
        "CREATE TABLE IF NOT EXISTS Invoices ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "roomCharges REAL NOT NULL,"
        "serviceCharges REAL NOT NULL,"
        "tax REAL NOT NULL,"
        "totalAmount REAL NOT NULL"
        ");"
    );
}

// Get database connection
sqlite3* Database::getConnection() const
{
    return db;
}

// Check database connection
bool Database::isConnected() const
{
    return db != nullptr;
}