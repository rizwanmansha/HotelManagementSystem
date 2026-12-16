#pragma once

#include "HotelEntity.h"
#include <string>

class Room : public HotelEntity
{
private:
    int roomNumber;
    std::string roomType;
    double pricePerNight;
    bool available;

public:
    // Constructor
    Room(int id, int roomNumber, const std::string& roomType,
         double pricePerNight, bool available = true);

    // Getters
    int getRoomNumber() const;
    std::string getRoomType() const;
    double getPricePerNight() const;
    bool isAvailable() const;

    // Setter
    void setAvailability(bool available);

    // Overriding parent class functions
    std::string getDetails() const override;
    std::string getEntityType() const override;
};