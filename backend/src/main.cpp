#include <iostream>
#include "httplib.h"
#include "Database.h"
#include "PasswordUtils.h"
#include "nlohmann/json.hpp"
#include "HotelManager.h"
#include "Room.h"
#include "Customer.h"
#include "Booking.h"
#include <cstdlib>

using std::string;
using std::runtime_error;
using std::exception;
using std::cout;
using std::endl;
using json = nlohmann::json;

bool isValidEmail(const string& email)
{
    size_t at = email.find('@');
    size_t dot = email.find('.', at);

    return at != string::npos &&
           dot != string::npos &&
           at > 0 &&
           dot > at + 1 &&
           dot < email.length() - 1;
}

int main()
{
    try
    {
        // Connect to SQLite Database
        Database database("../../database/hotel_recovered.db");

        if (!database.isConnected())
        {
            cout << "Database connection failed!" << endl;
            return 1;
        }

        cout << "SQLite Database Connected Successfully!" << endl;

        // Create Database Tables
        database.createTables();
        // Connect OOP Hotel Management System
        HotelManager hotelManager(database);

        cout << "Hotel Manager Connected Successfully!" << endl;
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
        // Get All Rooms API
server.Get("/api/rooms", [&hotelManager](const httplib::Request& req,
                                        httplib::Response& res)
{
    json rooms = json::array();

    for (const Room& room : hotelManager.getAllRooms())
    {
        rooms.push_back({
            {"id", room.getId()},
            {"roomNumber", room.getRoomNumber()},
            {"roomType", room.getRoomType()},
            {"pricePerNight", room.getPricePerNight()},
            {"available", room.isAvailable()}
        });
    }
    
    res.set_content(rooms.dump(), "application/json");
});

// Add New Room API
server.Post("/api/rooms", [&hotelManager](const httplib::Request& req,
                                         httplib::Response& res)
    
{
    try
    {
        json body = json::parse(req.body);

        int id = body.value("id", 0);
        int roomNumber = body.value("roomNumber", 0);
        string roomType = body.value("roomType", "");
        double price = body.value("pricePerNight", 0.0);

        if (id <= 0 || roomNumber <= 0 ||
            roomType.empty() || price <= 0)
        {
            res.status = 400;
            res.set_content(
                R"({"success":false,"message":"Invalid room details."})",
                "application/json"
            );
            return;
        }

        Room room(id, roomNumber, roomType, price, true);
        hotelManager.addRoom(room);

        res.status = 201;
        res.set_content(
            R"({"success":true,"message":"Room added successfully!"})",
            "application/json"
        );
    }
    catch (const exception& e)
    {
        res.status = 400;
        json response;
        response["success"] = false;
        response["message"] = e.what();
        res.set_content(response.dump(), "application/json");
    }
});
// Create Booking API
server.Post("/api/bookings", [&hotelManager](const httplib::Request& req,
                                             httplib::Response& res)
{
    try
    {
        json body = json::parse(req.body);

        int customerId = body.value("customerId", 0);
        int roomId = body.value("roomId", 0);
        string checkIn = body.value("checkInDate", "");
        string checkOut = body.value("checkOutDate", "");

        if (customerId <= 0 || roomId <= 0 ||
            checkIn.empty() || checkOut.empty())
        {
            res.status = 400;
            res.set_content(
                R"({"success":false,"message":"All booking fields are required."})",
                "application/json"
            );
            return;
        }

        int bookingId = 1;
        for (const Booking& existing : hotelManager.getBookings().getAllBookings())
        {
            if (existing.getId() >= bookingId)
                bookingId = existing.getId() + 1;
        }

        Booking booking(
            bookingId, customerId, roomId,
            checkIn, checkOut, "Confirmed"
        );

        if (!hotelManager.createBooking(booking))
        {
            res.status = 400;
            res.set_content(
                R"({"success":false,"message":"Booking could not be created."})",
                "application/json"
            );
            return;
        }

        json response;
        response["success"] = true;
        response["message"] = "Booking created successfully!";
        response["bookingId"] = bookingId;

        res.status = 201;
        res.set_content(response.dump(), "application/json");
    }
    catch (const exception& e)
    {
        res.status = 400;
        json response;
        response["success"] = false;
        response["message"] = e.what();
        res.set_content(response.dump(), "application/json");
    }
});
// Get All Bookings API
server.Get("/api/bookings", [&hotelManager](const httplib::Request& req,
                                            httplib::Response& res)
{
    json result = json::array();

    for (const Booking& booking :
         hotelManager.getBookings().getAllBookings())
    {
        result.push_back({
            {"id", booking.getId()},
            {"customerId", booking.getCustomerId()},
            {"roomId", booking.getRoomId()},
            {"checkInDate", booking.getCheckInDate()},
            {"checkOutDate", booking.getCheckOutDate()},
            {"status", booking.getBookingStatus()}
        });
    }

    res.set_content(result.dump(), "application/json");
});
// Cancel Booking API
server.Put("/api/bookings/cancel", [&hotelManager](const httplib::Request& req,
                                                    httplib::Response& res)
{
    try
    {
        json body = json::parse(req.body);
        int bookingId = body.value("bookingId", 0);

        if (bookingId <= 0)
        {
            res.status = 400;
            res.set_content(
                R"({"success":false,"message":"Invalid booking ID."})",
                "application/json"
            );
            return;
        }

        if (!hotelManager.cancelBooking(bookingId))
        {
            res.status = 404;
            res.set_content(
                R"({"success":false,"message":"Booking not found or already cancelled."})",
                "application/json"
            );
            return;
        }

        res.set_content(
            R"({"success":true,"message":"Booking cancelled successfully!"})",
            "application/json"
        );
    }
    catch (const exception& e)
    {
        res.status = 400;
        json response;
        response["success"] = false;
        response["message"] = e.what();
        res.set_content(response.dump(), "application/json");
    }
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
        server.Post("/api/register", [&database, &hotelManager](const httplib::Request& req,
                                         httplib::Response& res)
        
{
    try
    {
        json body = json::parse(req.body);

        string fullName = body.value("fullName", "");
        string email = body.value("email", "");
        string phone = body.value("phone", "");
        string password = body.value("password", "");

        if (fullName.empty() || email.empty() ||
            phone.empty() || password.empty())
        {
            res.status = 400;
            res.set_content(
                R"({"success":false,"message":"All fields are required."})",
                "application/json"
            );
            return;
        }

        if (!isValidEmail(email))
        {
            res.status = 400;
            res.set_content(
                R"({"success":false,"message":"Invalid email address."})",
                "application/json"
            );
            return;
        }

        if (password.length() < 8)
        {
            res.status = 400;
            res.set_content(
                R"({"success":false,"message":"Password must be at least 8 characters."})",
                "application/json"
            );
            return;
        }

        string salt = PasswordUtils::generateSalt();
        string passwordHash = PasswordUtils::hashPassword(password, salt);

        sqlite3_stmt* stmt = nullptr;

        const char* sql =
            "INSERT INTO Users (fullName, email, phone, passwordHash, passwordSalt) "
            "VALUES (?, ?, ?, ?, ?);";

        int result = sqlite3_prepare_v2(
            database.getConnection(), sql, -1, &stmt, nullptr
        );

        if (result != SQLITE_OK)
        {
            throw runtime_error("Database query preparation failed.");
        }

        sqlite3_bind_text(stmt, 1, fullName.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, email.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 3, phone.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 4, passwordHash.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 5, salt.c_str(), -1, SQLITE_TRANSIENT);

        result = sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        // Add registered user to Customers table
        int customerId = static_cast<int>(
       sqlite3_last_insert_rowid(database.getConnection())
        );

        Customer customer(customerId, fullName, email, phone);
        hotelManager.addCustomer(customer);
        if (result != SQLITE_DONE)
        {
            if (result == SQLITE_CONSTRAINT)
            {
                res.status = 409;
                res.set_content(
                    R"({"success":false,"message":"Email already registered."})",
                    "application/json"
                );
                return;
            }

            throw runtime_error("User registration failed.");
        }

        res.status = 201;
        res.set_content(
            R"({"success":true,"message":"Registration successful!"})",
            "application/json"
        );
    }
    catch (const json::exception&)
    {
        res.status = 400;
        res.set_content(
            R"({"success":false,"message":"Invalid request data."})",
            "application/json"
        );
    }
    catch (const exception&)
    {
        res.status = 500;
        res.set_content(
            R"({"success":false,"message":"Server error during registration."})",
            "application/json"
        );
    }
});
        server.Post("/api/login", [&database](const httplib::Request& req,
                                      httplib::Response& res)
{
    try
    {
        json body = json::parse(req.body);

        string email = body.value("email", "");
        string password = body.value("password", "");

        if (email.empty() || password.empty())
        {
            res.status = 400;
            res.set_content(
                R"({"success":false,"message":"Email and password are required."})",
                "application/json"
            );
            return;
        }

        sqlite3_stmt* stmt = nullptr;

        const char* sql =
            "SELECT id, fullName, email, phone, passwordHash, passwordSalt "
            "FROM Users WHERE email = ?;";

        int result = sqlite3_prepare_v2(
            database.getConnection(), sql, -1, &stmt, nullptr
        );

        if (result != SQLITE_OK)
            throw runtime_error("Database query preparation failed.");

        sqlite3_bind_text(stmt, 1, email.c_str(), -1, SQLITE_TRANSIENT);

        result = sqlite3_step(stmt);

        if (result != SQLITE_ROW)
        {
            sqlite3_finalize(stmt);
            res.status = 401;
            res.set_content(
                R"({"success":false,"message":"Invalid email or password."})",
                "application/json"
            );
            return;
        }

        int userId = sqlite3_column_int(stmt, 0);

        string fullName = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 1));
        string userEmail = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 2));
        string phone = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 3));
        string storedHash = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 4));
        string salt = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 5));

        sqlite3_finalize(stmt);

        if (!PasswordUtils::verifyPassword(password, salt, storedHash))
        {
            res.status = 401;
            res.set_content(
                R"({"success":false,"message":"Invalid email or password."})",
                "application/json"
            );
            return;
        }

        json response;
        response["success"] = true;
        response["message"] = "Login successful!";
        response["user"] = {
            {"id", userId},
            {"fullName", fullName},
            {"email", userEmail},
            {"phone", phone}
        };

        res.status = 200;
        res.set_content(response.dump(), "application/json");
    }
    catch (const json::exception&)
    {
        res.status = 400;
        res.set_content(
            R"({"success":false,"message":"Invalid request data."})",
            "application/json"
        );
    }
    catch (const exception&)
    {
        res.status = 500;
        res.set_content(
            R"({"success":false,"message":"Server error during login."})",
            "application/json"
        );
    }
});
        cout << "\nHotel Management API Server Started!" << endl;
        cout << "Server URL: http://localhost:8080" << endl;
        cout << "Health Check: http://localhost:8080/api/health" << endl;

        // Start Server
const char* portEnv = std::getenv("PORT");
int port = portEnv ? std::stoi(portEnv) : 8080;

server.listen("0.0.0.0", port);
    }
    catch (const exception& e)
    {
        cout << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
