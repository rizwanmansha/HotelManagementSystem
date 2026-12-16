#include "HotelEntity.h"

// Constructor Definition
HotelEntity::HotelEntity(int entityId)
    : id(entityId)
{
}

// Getter Definition
int HotelEntity::getId() const
{
    return id;
}