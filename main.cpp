
#include <iostream>
#include <cassert>
#include <optional>
#include "OrderEngine.h"

int main() {
    OrderEngine engine;

    engine.order(Side::Buy, OrderType::Limit, 100, 95);
    engine.order(Side::Buy, OrderType::Limit, 100, 95);

    auto a = engine.order(Side::Buy, OrderType::Limit, 50, 96);

    engine.order(Side::Sell, OrderType::Limit, 50, 105);
    engine.order(Side::Sell, OrderType::Limit, 25, 96);

    engine.cancelOrder(a.ID);

    engine.order(Side::Buy, OrderType::Market, 1000);
    
    engine.order(Side::Sell, OrderType::Limit, 400, 106);
    engine.order(Side::Sell, OrderType::Limit, 400, 104);
    engine.order(Side::Sell, OrderType::Limit, 400, 103);

    engine.order(Side::Buy, OrderType::Limit, 1000, 105);

    engine.printOrderBook();
}
