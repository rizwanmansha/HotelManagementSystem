#include "Booking.h"

// Constructor
Booking::Booking(int id, int customerId, int roomId,
                 const std::string& checkInDate,
                 const std::string& checkOutDate,
                 const std::string& bookingStatus)
    : HotelEntity(id),
      customerId(customerId),
      roomId(roomId),
      checkInDate(checkInDate),
      checkOutDate(checkOutDate),
      bookingStatus(bookingStatus)
{
}

// Getters
int Booking::getCustomerId() const
{
    return customerId;
}

int Booking::getRoomId() const
{
    return roomId;
}

std::string Booking::getCheckInDate() const
{
    return checkInDate;
}

std::string Booking::getCheckOutDate() const
{
    return checkOutDate;
}

std::string Booking::getBookingStatus() const
{
    return bookingStatus;
}

// Setter
void Booking::setBookingStatus(const std::string& status)
{
    bookingStatus = status;
}

// Return booking details
std::string Booking::getDetails() const
{
    return "Booking ID: " + std::to_string(getId()) +
           ", Customer ID: " + std::to_string(customerId) +
           ", Room ID: " + std::to_string(roomId) +
           ", Check-in: " + checkInDate +
           ", Check-out: " + checkOutDate +
           ", Status: " + bookingStatus;
}

// Return entity type
std::string Booking::getEntityType() const
{
    return "Booking";
}