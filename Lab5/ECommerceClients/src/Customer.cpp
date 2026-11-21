#include "Customer.hpp"
#include <utility>

Customer::Customer(const std::string& customerName, int points, int items, double cartTotal)
    : name(customerName),
      loyaltyPoints(points),
      cart(new ShoppingCart(items, cartTotal)) {
    std::cout << "[Customer Ctor] " << name << " (cart heap: " << cart << ")\n";
}

Customer::~Customer() {
    std::cout << "[Customer Dtor] " << name << " (delete cart: " << cart << ")\n";
    delete cart;
    cart = nullptr;
}

Customer::Customer(const Customer& rhs)
    : name(rhs.name),
      loyaltyPoints(rhs.loyaltyPoints),
      cart(rhs.cart ? new ShoppingCart(*rhs.cart) : nullptr) {
    std::cout << "[Customer Copy Ctor] Copiat " << name << " (cart nou: " << cart << ")\n";
}

//  ITEM 10 & ITEM 11: Careful Ordering (copiere întai, eliberare apoi)
Customer& Customer::operator=(const Customer& rhs) {
    std::cout << "[Customer Copy Assignment] " << name << " = " << rhs.name << "\n";

    ShoppingCart* oldCart = cart;
    cart = rhs.cart ? new ShoppingCart(*rhs.cart) : nullptr;
    delete oldCart;

    name = rhs.name;
    loyaltyPoints = rhs.loyaltyPoints;

    return *this;   //  ITEM 10: Permite înlantuirea a = b = c
}

//  ITEM 10: Operator += returneaza tot referinta la *this
Customer& Customer::operator+=(int extraPoints) {
    loyaltyPoints += extraPoints;
    return *this;
}

//  Move Constructor
Customer::Customer(Customer&& rhs) noexcept
    : name(std::move(rhs.name)),
      loyaltyPoints(rhs.loyaltyPoints),
      cart(rhs.cart) {
    rhs.loyaltyPoints = 0;
    rhs.cart = nullptr;
    std::cout << "[Customer Move Ctor] Resurse mutate catre " << name << "\n";
}

//  C++11 Move Assignment
Customer& Customer::operator=(Customer&& rhs) noexcept {
    std::cout << "[Customer Move Assignment] Mutare resurse din " << rhs.name << "\n";
    if (this != &rhs) {
        delete cart;
        cart = rhs.cart;
        rhs.cart = nullptr;

        name = std::move(rhs.name);
        loyaltyPoints = rhs.loyaltyPoints;
        rhs.loyaltyPoints = 0;
    }
    return *this; // ITEM 10
}

void Customer::addProductToCart(double price) {
    if (cart != nullptr) {
        cart->addItem(price);
    }
}

void Customer::printInfo(const std::string& label) const {
    std::cout << label << " -> Nume: " << name
              << " | Puncte: " << loyaltyPoints
              << " | Cart addr: " << cart;
    if (cart != nullptr) {
        std::cout << " (Produse: " << cart->getItemCount()
                  << ", Total: " << cart->getTotalValue() << " RON)";
    } else {
        std::cout << " (EMPTY / MOVED)";
    }
    std::cout << "\n";
}