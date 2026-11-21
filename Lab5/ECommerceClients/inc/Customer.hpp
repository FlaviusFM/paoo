#ifndef CUSTOMER_HPP
#define CUSTOMER_HPP

#include "ShoppingCart.hpp"
#include <string>
#include <iostream>

class Customer {
private:
    std::string name;
    int loyaltyPoints;
    ShoppingCart* cart; //  alocata pe heap

public:
    Customer(const std::string& customerName = "Anonim", int points = 0,
             int items = 0, double cartTotal = 0.0);
    virtual ~Customer();

    //  Copy Constructor
    Customer(const Customer& rhs);

    //  ITEM 10 & ITEM 11: Returneaza referinta la *this si gestioneaza sigur auto-atribuirea
    Customer& operator=(const Customer& rhs);

    //  ITEM 10: Si operatorii compusi (+=, -=) returneaza referinta la *this
    Customer& operator+=(int extraPoints);

    //  C++11: Move Constructor si Move Assignment
    Customer(Customer&& rhs) noexcept;
    Customer& operator=(Customer&& rhs) noexcept;

    void addProductToCart(double price);
    virtual void printInfo(const std::string& label) const;
};

#endif