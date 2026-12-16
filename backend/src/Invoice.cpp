#include "Invoice.h"

// Constructor
Invoice::Invoice(int invoiceId, double roomCharges,
                 double serviceCharges, double tax)
    : invoiceId(invoiceId),
      roomCharges(roomCharges),
      serviceCharges(serviceCharges),
      tax(tax)
{
}

// Getters
int Invoice::getInvoiceId() const
{
    return invoiceId;
}

double Invoice::getRoomCharges() const
{
    return roomCharges;
}

double Invoice::getServiceCharges() const
{
    return serviceCharges;
}

double Invoice::getTax() const
{
    return tax;
}

// Calculate total amount
double Invoice::calculateTotal() const
{
    return roomCharges + serviceCharges + tax;
}

// Operator Overloading
Invoice Invoice::operator+(const Invoice& other) const
{
    return Invoice(
        0,
        roomCharges + other.roomCharges,
        serviceCharges + other.serviceCharges,
        tax + other.tax
    );
}

// Display invoice details
std::string Invoice::getInvoiceDetails() const
{
    return "Invoice ID: " + std::to_string(invoiceId) +
           ", Room Charges: " + std::to_string(roomCharges) +
           ", Service Charges: " + std::to_string(serviceCharges) +
           ", Tax: " + std::to_string(tax) +
           ", Total: " + std::to_string(calculateTotal());
}