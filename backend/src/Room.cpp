#include "Room.h"

// Constructor
Room::Room(int id, int roomNumber, const std::string& roomType,
           double pricePerNight, bool available)
    : HotelEntity(id),
      roomNumber(roomNumber),
      roomType(roomType),
      pricePerNight(pricePerNight),
      available(available)
{
}

// Getters
int Room::getRoomNumber() const
{
    return roomNumber;
}

std::string Room::getRoomType() const
{
    return roomType;
}

double Room::getPricePerNight() const
{
    return pricePerNight;
}

bool Room::isAvailable() const
{
    return available;
}

// Setter
void Room::setAvailability(bool available)
{
    this->available = available;
}

// Return room details
std::string Room::getDetails() const
{
    return "Room Number: " + std::to_string(roomNumber) +
           ", Type: " + roomType +
           ", Price: " + std::to_string(pricePerNight) +
           ", Available: " + (available ? "Yes" : "No");
}

// Return entity type
std::string Room::getEntityType() const
{
    return "Room";
}