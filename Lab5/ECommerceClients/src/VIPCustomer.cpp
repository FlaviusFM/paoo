#include "VIPCustomer.hpp"
#include <utility>

VIPCustomer::VIPCustomer(const std::string& name, int points,
                         int items, double cartTotal,
                         int level, double discount)
    : Customer(name, points, items, cartTotal),
      vipLevel(level),
      discountPercent(discount) {}

//  ITEM 12: Invocam explicit Customer(rhs) in lista de initializare.
VIPCustomer::VIPCustomer(const VIPCustomer& rhs)
    : Customer(rhs),
      vipLevel(rhs.vipLevel),
      discountPercent(rhs.discountPercent) {
    std::cout << "[VIPCustomer Copy Ctor] Copiate atat baza, cat si nivelul VIP " << vipLevel << "\n";
}

//  ITEM 12 & ITEM 10: Apelam explicit Customer::operator=(rhs) pentru a copia partea de baza.
VIPCustomer& VIPCustomer::operator=(const VIPCustomer& rhs) {
    std::cout << "[VIPCustomer Copy Assignment] Copiere completa baza + derivat\n";
    Customer::operator=(rhs);
    vipLevel = rhs.vipLevel;
    discountPercent = rhs.discountPercent;
    return *this;             //    ITEM 10
}

VIPCustomer::VIPCustomer(VIPCustomer&& rhs) noexcept
    : Customer(std::move(rhs)),
      vipLevel(rhs.vipLevel),
      discountPercent(rhs.discountPercent) {
    rhs.vipLevel = 0;
    rhs.discountPercent = 0.0;
}

VIPCustomer& VIPCustomer::operator=(VIPCustomer&& rhs) noexcept {
    if (this != &rhs) {
        Customer::operator=(std::move(rhs));
        vipLevel = rhs.vipLevel;
        discountPercent = rhs.discountPercent;
        rhs.vipLevel = 0;
        rhs.discountPercent = 0.0;
    }
    return *this;
}

void VIPCustomer::printInfo(const std::string& label) const {
    Customer::printInfo(label);
    std::cout << "    -> VIP Level: " << vipLevel
              << " | Discount: " << discountPercent << "%\n";
}