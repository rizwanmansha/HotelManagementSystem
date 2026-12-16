#pragma once

#include <string>

class HotelEntity
{
private:
    int id;

public:

    // Constructor
    HotelEntity(int entityId);

    // Virtual Destructor
    virtual ~HotelEntity() = default;

    // Getter
    int getId() const;

    // Pure Virtual Functions
    virtual std::string getDetails() const = 0;

    virtual std::string getEntityType() const = 0;
};