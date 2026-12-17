#include "HotelManager.h"
#include "HotelManager.h"
#include <stdexcept>
#include <string>
#include <iostream>

#include <stdexcept>
#include <string>

// Validate date format and actual calendar date
bool isValidDate(const std::string& date)
{
    if (date.length() != 10 ||
        date[4] != '-' ||
        date[7] != '-')
    {
        return false;
    }

    for (int i = 0; i < 10; i++)
    {
        if (i == 4 || i == 7)
        {
            continue;
        }

        if (date[i] < '0' || date[i] > '9')
        {
            return false;
        }
    }

    int year = std::stoi(date.substr(0, 4));
    int month = std::stoi(date.substr(5, 2));
    int day = std::stoi(date.substr(8, 2));

    if (year < 1 || month < 1 || month > 12)
    {
        return false;
    }

    int daysInMonth[] =
    {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    // Check leap year
    bool leapYear =
        (year % 400 == 0) ||
        (year % 4 == 0 && year % 100 != 0);

    if (leapYear)
    {
        daysInMonth[1] = 29;
    }

    return day >= 1 && day <= daysInMonth[month - 1];
}

// Constructor
HotelManager::HotelManager(Database& database)
    : database(database)
{
    loadData();
}
// Load existing records from database
void HotelManager::loadData()
{
    sqlite3* db = database.getConnection();
    sqlite3_stmt* stmt = nullptr;

    // Load Rooms
    const char* roomSQL =
        "SELECT id, roomNumber, roomType, pricePerNight, available "
        "FROM Rooms;";

    int result = sqlite3_prepare_v2(
        db, roomSQL, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    while ((result = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        Room room(
            sqlite3_column_int(stmt, 0),
            sqlite3_column_int(stmt, 1),
            reinterpret_cast<const char*>(
                sqlite3_column_text(stmt, 2)
            ),
            sqlite3_column_double(stmt, 3),
            sqlite3_column_int(stmt, 4) == 1
        );

        rooms.push_back(room);
    }

    sqlite3_finalize(stmt);
    stmt = nullptr;

    if (result != SQLITE_DONE)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    // Load Customers
    const char* customerSQL =
        "SELECT id, fullName, email, phone FROM Customers;";

    result = sqlite3_prepare_v2(
        db, customerSQL, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    while ((result = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        Customer customer(
            sqlite3_column_int(stmt, 0),
            reinterpret_cast<const char*>(
                sqlite3_column_text(stmt, 1)
            ),
            reinterpret_cast<const char*>(
                sqlite3_column_text(stmt, 2)
            ),
            reinterpret_cast<const char*>(
                sqlite3_column_text(stmt, 3)
            )
        );

        customers.push_back(customer);
    }

    sqlite3_finalize(stmt);
    stmt = nullptr;

    if (result != SQLITE_DONE)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    // Load Bookings
    const char* bookingSQL =
        "SELECT id, customerId, roomId, checkInDate, "
        "checkOutDate, bookingStatus FROM Bookings;";

    result = sqlite3_prepare_v2(
        db, bookingSQL, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    while ((result = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        Booking booking(
            sqlite3_column_int(stmt, 0),
            sqlite3_column_int(stmt, 1),
            sqlite3_column_int(stmt, 2),
            reinterpret_cast<const char*>(
                sqlite3_column_text(stmt, 3)
            ),
            reinterpret_cast<const char*>(
                sqlite3_column_text(stmt, 4)
            ),
            reinterpret_cast<const char*>(
                sqlite3_column_text(stmt, 5)
            )
        );

        bookings.addBooking(booking);
    }

    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }
}
// Room Management

void HotelManager::addRoom(const Room& room)
{
    sqlite3* db = database.getConnection();
    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "INSERT INTO Rooms "
        "(id, roomNumber, roomType, pricePerNight, available) "
        "VALUES (?, ?, ?, ?, ?);";

    int result = sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    sqlite3_bind_int(stmt, 1, room.getId());
    sqlite3_bind_int(stmt, 2, room.getRoomNumber());

    sqlite3_bind_text(
        stmt, 3, room.getRoomType().c_str(),
        -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_double(stmt, 4, room.getPricePerNight());
    sqlite3_bind_int(stmt, 5, room.isAvailable() ? 1 : 0);

    result = sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    rooms.push_back(room);
}

bool HotelManager::removeRoom(int roomId)
{
    // Check whether room exists
    Room* room = findRoom(roomId);

    if (room == nullptr)
    {
        return false;
    }

    sqlite3* db = database.getConnection();
    sqlite3_stmt* stmt = nullptr;

    // Check whether this room has any booking
    const char* checkSQL =
        "SELECT COUNT(*) FROM Bookings WHERE roomId = ?;";

    int result = sqlite3_prepare_v2(
        db, checkSQL, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    sqlite3_bind_int(stmt, 1, roomId);

    result = sqlite3_step(stmt);

    if (result != SQLITE_ROW)
    {
        sqlite3_finalize(stmt);
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    int bookingCount = sqlite3_column_int(stmt, 0);

    sqlite3_finalize(stmt);

    // Do not delete a room that has booking records
    if (bookingCount > 0)
    {
        return false;
    }

    // Delete room from database
    const char* deleteSQL =
        "DELETE FROM Rooms WHERE id = ?;";

    result = sqlite3_prepare_v2(
        db, deleteSQL, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    sqlite3_bind_int(stmt, 1, roomId);

    result = sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    // Remove room from memory
    for (auto it = rooms.begin(); it != rooms.end(); ++it)
    {
        if (it->getId() == roomId)
        {
            rooms.erase(it);
            return true;
        }
    }

    return false;
}

const Room* HotelManager::findRoom(int roomId) const
{
    for (const auto& room : rooms)
    {
        if (room.getId() == roomId)
        {
            return &room;
        }
    }

    return nullptr;
}
// Find a room (allows modification)
Room* HotelManager::findRoom(int roomId)
{
    for (auto& room : rooms)
    {
        if (room.getId() == roomId)
        {
            return &room;
        }
    }

    return nullptr;
}
const std::vector<Room>& HotelManager::getAllRooms() const
{
    return rooms;
}

// Customer Management

void HotelManager::addCustomer(const Customer& customer)
{
    sqlite3* db = database.getConnection();
    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "INSERT INTO Customers "
        "(id, fullName, email, phone) "
        "VALUES (?, ?, ?, ?);";

    int result = sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    sqlite3_bind_int(stmt, 1, customer.getId());

    sqlite3_bind_text(
        stmt, 2, customer.getFullName().c_str(),
        -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt, 3, customer.getEmail().c_str(),
        -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt, 4, customer.getPhone().c_str(),
        -1, SQLITE_TRANSIENT
    );

    result = sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    customers.push_back(customer);
}
bool HotelManager::removeCustomer(int customerId)
{
    // Check whether customer exists
    const Customer* customer = findCustomer(customerId);

    if (customer == nullptr)
    {
        return false;
    }

    sqlite3* db = database.getConnection();
    sqlite3_stmt* stmt = nullptr;

    // Check whether customer has any booking records
    const char* checkSQL =
        "SELECT COUNT(*) FROM Bookings WHERE customerId = ?;";

    int result = sqlite3_prepare_v2(
        db, checkSQL, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    sqlite3_bind_int(stmt, 1, customerId);

    result = sqlite3_step(stmt);

    if (result != SQLITE_ROW)
    {
        sqlite3_finalize(stmt);
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    int bookingCount = sqlite3_column_int(stmt, 0);

    sqlite3_finalize(stmt);

    // Do not delete customer if booking records exist
    if (bookingCount > 0)
    {
        return false;
    }

    // Delete customer from database
    const char* deleteSQL =
        "DELETE FROM Customers WHERE id = ?;";

    result = sqlite3_prepare_v2(
        db, deleteSQL, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    sqlite3_bind_int(stmt, 1, customerId);

    result = sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    // Remove customer from memory
    for (auto it = customers.begin(); it != customers.end(); ++it)
    {
        if (it->getId() == customerId)
        {
            customers.erase(it);
            return true;
        }
    }

    return false;
}
const Customer* HotelManager::findCustomer(int customerId) const
{
    for (const auto& customer : customers)
    {
        if (customer.getId() == customerId)
        {
            return &customer;
        }
    }

    return nullptr;
}

// Booking Management

bool HotelManager::createBooking(const Booking& booking)
{
    Room* room = findRoom(booking.getRoomId());
    
    // Validate booking dates
    std::string checkIn = booking.getCheckInDate();
    std::string checkOut = booking.getCheckOutDate();

    if (!isValidDate(checkIn) || !isValidDate(checkOut))
    {
        return false;
    }
        // Check for overlapping bookings
    for (const Booking& existingBooking :
         bookings.getAllBookings())
    {
        // Ignore bookings for other rooms
        if (existingBooking.getRoomId() != booking.getRoomId())
        {
            continue;
        }

        // Ignore cancelled bookings
        if (existingBooking.getBookingStatus() == "Cancelled")
        {
            continue;
        }

        // Check whether booking dates overlap
        bool overlaps =
            checkIn < existingBooking.getCheckOutDate() &&
            checkOut > existingBooking.getCheckInDate();

        if (overlaps)
        {
            return false;
        }
    }
    // Check-in must be before check-out
    if (checkIn >= checkOut)
    {
        return false;
    }
    std::cout << "DEBUG: Customer ID = "
          << booking.getCustomerId() << std::endl;

std::cout << "DEBUG: Room ID = "
          << booking.getRoomId() << std::endl;

std::cout << "DEBUG: Room Found = "
          << (room != nullptr) << std::endl;

std::cout << "DEBUG: Room Available = "
          << (room != nullptr && room->isAvailable())
          << std::endl;

std::cout << "DEBUG: Customer Found = "
          << (findCustomer(booking.getCustomerId()) != nullptr)
          << std::endl;
    if (room == nullptr || !room->isAvailable())
    {
        return false;
    }
    
    if (findCustomer(booking.getCustomerId()) == nullptr)
    {
        return false;
    }

    sqlite3* db = database.getConnection();
    sqlite3_stmt* stmt = nullptr;

    const char* sql =
        "INSERT INTO Bookings "
        "(id, customerId, roomId, checkInDate, checkOutDate, bookingStatus) "
        "VALUES (?, ?, ?, ?, ?, ?);";

    int result = sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    sqlite3_bind_int(stmt, 1, booking.getId());
    sqlite3_bind_int(stmt, 2, booking.getCustomerId());
    sqlite3_bind_int(stmt, 3, booking.getRoomId());

    sqlite3_bind_text(
        stmt, 4, booking.getCheckInDate().c_str(),
        -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt, 5, booking.getCheckOutDate().c_str(),
        -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt, 6, booking.getBookingStatus().c_str(),
        -1, SQLITE_TRANSIENT
    );

    result = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    bookings.addBooking(booking);

    room->setAvailability(false);

    database.execute(
        "UPDATE Rooms SET available = 0 WHERE id = "
        + std::to_string(booking.getRoomId()) + ";"
    );

    return true;
}

bool HotelManager::cancelBooking(int bookingId)
{
    Booking* booking = bookings.findBooking(bookingId);

    if (booking == nullptr ||
        booking->getBookingStatus() == "Cancelled")
    {
        return false;
    }

    sqlite3* db = database.getConnection();
    sqlite3_stmt* stmt = nullptr;

    // Start transaction
    database.execute("BEGIN TRANSACTION;");

    try
    {
        // Update booking status
        const char* bookingSQL =
            "UPDATE Bookings "
            "SET bookingStatus = 'Cancelled' "
            "WHERE id = ?;";

        int result = sqlite3_prepare_v2(
            db, bookingSQL, -1, &stmt, nullptr
        );

        if (result != SQLITE_OK)
        {
            throw std::runtime_error(sqlite3_errmsg(db));
        }

        sqlite3_bind_int(stmt, 1, bookingId);

        result = sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        stmt = nullptr;

        if (result != SQLITE_DONE)
        {
            throw std::runtime_error(sqlite3_errmsg(db));
        }

        // Make room available again
        const char* roomSQL =
            "UPDATE Rooms SET available = 1 WHERE id = ?;";

        result = sqlite3_prepare_v2(
            db, roomSQL, -1, &stmt, nullptr
        );

        if (result != SQLITE_OK)
        {
            throw std::runtime_error(sqlite3_errmsg(db));
        }

        sqlite3_bind_int(stmt, 1, booking->getRoomId());

        result = sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        stmt = nullptr;

        if (result != SQLITE_DONE)
        {
            throw std::runtime_error(sqlite3_errmsg(db));
        }

        // Commit transaction
        database.execute("COMMIT;");
        // Update room availability in memory
Room* room = findRoom(booking->getRoomId());

if (room != nullptr)
{
    room->setAvailability(true);
}
    }
    
    catch (...)
    {
        if (stmt != nullptr)
        {
            sqlite3_finalize(stmt);
        }

        database.execute("ROLLBACK;");
        throw;
    }

    // Update in-memory objects
    booking->setBookingStatus("Cancelled");

    Room* room = findRoom(booking->getRoomId());

    if (room != nullptr)
    {
        room->setAvailability(true);
    }

    return true;
}// Get all bookings
const BookingCollection& HotelManager::getBookings() const
{
    return bookings;
}