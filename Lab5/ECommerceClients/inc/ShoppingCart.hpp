#ifndef SHOPPING_CART_HPP
#define SHOPPING_CART_HPP

#include <iostream>

class ShoppingCart {
private:
    int itemCount;
    double totalValue;

public:
    ShoppingCart(int items = 0, double total = 0.0)
        : itemCount(items), totalValue(total) {}

    ShoppingCart(const ShoppingCart& other)
        : itemCount(other.itemCount), totalValue(other.totalValue) {}

    void addItem(double price) {
        itemCount++;
        totalValue += price;
    }

    int getItemCount() const { return itemCount; }
    double getTotalValue() const { return totalValue; }
};

#endif