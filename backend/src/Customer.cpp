#include "Customer.h"

// Constructor
Customer::Customer(int id, const std::string& fullName,
                   const std::string& email,
                   const std::string& phone)
    : HotelEntity(id),
      fullName(fullName),
      email(email),
      phone(phone)
{
}

// Getters
std::string Customer::getFullName() const
{
    return fullName;
}

std::string Customer::getEmail() const
{
    return email;
}

std::string Customer::getPhone() const
{
    return phone;
}

// Setters
void Customer::setEmail(const std::string& email)
{
    this->email = email;
}

void Customer::setPhone(const std::string& phone)
{
    this->phone = phone;
}

// Return customer details
std::string Customer::getDetails() const
{
    return "Name: " + fullName +
           ", Email: " + email +
           ", Phone: " + phone;
}

// Return entity type
std::string Customer::getEntityType() const
{
    return "Customer";
}