#ifndef CART_H
#define CART_H

#include <string>
#include <vector>
/*
 *
 */

class Cart
{
public:
    Cart();
    void addToCart(std::vector<std::string> shoppingList);
    void setCart(std::vector<std::string> shoppingList);
    std::vector<std::string> getCart();

private:
    std::vector<std::string> m_cartContent;
};

#endif // CART_H
