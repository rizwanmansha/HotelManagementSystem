#pragma once

#include "HotelEntity.h"
#include <string>

class Customer : public HotelEntity
{
private:
    std::string fullName;
    std::string email;
    std::string phone;

public:
    // Constructor
    Customer(int id, const std::string& fullName,
             const std::string& email,
             const std::string& phone);

    // Getters
    std::string getFullName() const;
    std::string getEmail() const;
    std::string getPhone() const;

    // Setters
    void setEmail(const std::string& email);
    void setPhone(const std::string& phone);

    // Overriding parent class functions
    std::string getDetails() const override;
    std::string getEntityType() const override;
};