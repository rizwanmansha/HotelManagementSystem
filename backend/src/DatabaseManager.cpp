#include "DatabaseManager.h"

// Constructor
DatabaseManager::DatabaseManager(Database& database)
    : database(database)
{
}

// Create all tables
void DatabaseManager::createTables()
{
    createRoomsTable();
    createCustomersTable();
    createBookingsTable();
    createInvoicesTable();
}

// Rooms Table
void DatabaseManager::createRoomsTable()
{
    database.execute(
        "CREATE TABLE IF NOT EXISTS Rooms ("
        "id INTEGER PRIMARY KEY, "
        "roomNumber INTEGER NOT NULL UNIQUE, "
        "roomType TEXT NOT NULL, "
        "pricePerNight REAL NOT NULL, "
        "available INTEGER NOT NULL DEFAULT 1"
        ");"
    );
}

// Customers Table
void DatabaseManager::createCustomersTable()
{
    database.execute(
        "CREATE TABLE IF NOT EXISTS Customers ("
        "id INTEGER PRIMARY KEY, "
        "fullName TEXT NOT NULL, "
        "email TEXT NOT NULL UNIQUE, "
        "phone TEXT NOT NULL"
        ");"
    );
}

// Bookings Table
void DatabaseManager::createBookingsTable()
{
    database.execute(
        "CREATE TABLE IF NOT EXISTS Bookings ("
        "id INTEGER PRIMARY KEY, "
        "customerId INTEGER NOT NULL, "
        "roomId INTEGER NOT NULL, "
        "checkInDate TEXT NOT NULL, "
        "checkOutDate TEXT NOT NULL, "
        "bookingStatus TEXT NOT NULL, "
        "FOREIGN KEY(customerId) REFERENCES Customers(id), "
        "FOREIGN KEY(roomId) REFERENCES Rooms(id)"
        ");"
    );
}

// Invoices Table
void DatabaseManager::createInvoicesTable()
{
    database.execute(
        "CREATE TABLE IF NOT EXISTS Invoices ("
        "id INTEGER PRIMARY KEY, "
        "roomCharges REAL NOT NULL, "
        "serviceCharges REAL NOT NULL, "
        "tax REAL NOT NULL, "
        "totalAmount REAL NOT NULL"
        ");"
    );
}