#pragma once

#include "HotelEntity.h"
#include <string>

class Booking : public HotelEntity
{
private:
    int customerId;
    int roomId;
    std::string checkInDate;
    std::string checkOutDate;
    std::string bookingStatus;

public:
    // Constructor
    Booking(int id, int customerId, int roomId,
            const std::string& checkInDate,
            const std::string& checkOutDate,
            const std::string& bookingStatus = "Confirmed");

    // Getters
    int getCustomerId() const;
    int getRoomId() const;
    std::string getCheckInDate() const;
    std::string getCheckOutDate() const;
    std::string getBookingStatus() const;

    // Setter
    void setBookingStatus(const std::string& status);

    // Overriding parent class functions
    std::string getDetails() const override;
    std::string getEntityType() const override;
};