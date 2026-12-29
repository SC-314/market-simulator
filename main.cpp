#include "OrderEngine.h"
#include <iostream>

int main() {
    OrderEngine orderEngine;

    orderEngine.order(Side::Buy, OrderType::Limit, 10, 95);
    auto report = orderEngine.order(Side::Sell, OrderType::Limit, 10, 105);

    orderEngine.printOrderBook();

    orderEngine.cancelOrder(report.ID);
}