#pragma once

#include <string>

class Invoice
{
private:
    int invoiceId;
    double roomCharges;
    double serviceCharges;
    double tax;

public:
    // Constructor
    Invoice(int invoiceId, double roomCharges,
            double serviceCharges, double tax);

    // Getters
    int getInvoiceId() const;
    double getRoomCharges() const;
    double getServiceCharges() const;
    double getTax() const;

    // Calculate total amount
    double calculateTotal() const;

    // Operator Overloading
    Invoice operator+(const Invoice& other) const;

    // Display invoice details
    std::string getInvoiceDetails() const;
};