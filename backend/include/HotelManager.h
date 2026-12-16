#pragma once

#include "Room.h"
#include "Customer.h"
#include "BookingCollection.h"
#include "Invoice.h"
#include "Database.h"

#include <vector>

class HotelManager
{
private:
    Database& database;

    std::vector<Room> rooms;
    std::vector<Customer> customers;
    BookingCollection bookings;

    // Load existing records from database
    void loadData();
public:
    // Constructor
    HotelManager(Database& database);

    // Room Management
    void addRoom(const Room& room);
    bool removeRoom(int roomId);
    const Room* findRoom(int roomId) const;
    Room* findRoom(int roomId);
    const std::vector<Room>& getAllRooms() const;

    // Customer Management
    void addCustomer(const Customer& customer);
    bool removeCustomer(int customerId);
    const Customer* findCustomer(int customerId) const;

    // Booking Management
    bool createBooking(const Booking& booking);
    bool cancelBooking(int bookingId);
    const BookingCollection& getBookings() const;
};