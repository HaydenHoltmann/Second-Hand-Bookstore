#include "cart.h"

Cart::Cart()
{
}

void Cart::addToCart(std::vector<std::string> shoppingList)
{
}

void Cart::setCart(std::vector<std::string> shoppingList)
{
    m_cartContent = shoppingList;
}

std::vector<std::string> Cart::getCart()
{
    return m_cartContent;
}
