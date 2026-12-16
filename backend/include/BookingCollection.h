#pragma once

#include "Booking.h"
#include <vector>

class BookingCollection
{
private:
    std::vector<Booking> bookings;

public:
    // Add a booking
    void addBooking(const Booking& booking);

    // Remove a booking
    bool removeBooking(int bookingId);

    // Find a booking
    const Booking* findBooking(int bookingId) const;
    Booking* findBooking(int bookingId);
    // Get all bookings
    const std::vector<Booking>& getAllBookings() const;

    // Get total number of bookings
    int getBookingCount() const;

    // Check whether collection is empty
    bool isEmpty() const;
};