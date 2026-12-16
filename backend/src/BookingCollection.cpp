#include "BookingCollection.h"

// Add a booking
void BookingCollection::addBooking(const Booking& booking)
{
    bookings.push_back(booking);
}

// Remove a booking
bool BookingCollection::removeBooking(int bookingId)
{
    for (auto it = bookings.begin(); it != bookings.end(); ++it)
    {
        if (it->getId() == bookingId)
        {
            bookings.erase(it);
            return true;
        }
    }

    return false;
}

// Find a booking
const Booking* BookingCollection::findBooking(int bookingId) const
{
    for (const auto& booking : bookings)
    {
        if (booking.getId() == bookingId)
        {
            return &booking;
        }
    }

    return nullptr;
}
// Find a booking (allows modification)
Booking* BookingCollection::findBooking(int bookingId)
{
    for (auto& booking : bookings)
    {
        if (booking.getId() == bookingId)
        {
            return &booking;
        }
    }

    return nullptr;
}

// Get all bookings
const std::vector<Booking>& BookingCollection::getAllBookings() const
{
    return bookings;
}

// Get total number of bookings
int BookingCollection::getBookingCount() const
{
    return static_cast<int>(bookings.size());
}

// Check whether collection is empty
bool BookingCollection::isEmpty() const
{
    return bookings.empty();
}