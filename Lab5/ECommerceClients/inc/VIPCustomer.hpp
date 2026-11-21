#ifndef VIP_CUSTOMER_HPP
#define VIP_CUSTOMER_HPP

#include "Customer.hpp"

class VIPCustomer : public Customer {
private:
    int vipLevel;
    double discountPercent;

public:
    VIPCustomer(const std::string& name = "VIP Anonim", int points = 0,
                int items = 0, double cartTotal = 0.0,
                int level = 1, double discount = 5.0);

    //  ITEM 12: Copierea tuturor partilor (inclusiv clasa de baza Customer)
    VIPCustomer(const VIPCustomer& rhs);
    VIPCustomer& operator=(const VIPCustomer& rhs);

    //  Move semantics complete pentru clasa derivata
    VIPCustomer(VIPCustomer&& rhs) noexcept;
    VIPCustomer& operator=(VIPCustomer&& rhs) noexcept;

    void printInfo(const std::string& label) const override;
};

#endif