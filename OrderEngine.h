#pragma once

#include <cstdint>
#include <deque>
#include <map>

enum class Side {
    Buy,
    Sell
};

struct Order {
    std::uint64_t ID;
    Side side;
    std::uint64_t price;
    std::uint64_t quantity;
};

struct OrderBook {
    std::map<std::uint64_t, std::deque<Order>> bids;
    std::map<std::uint64_t, std::deque<Order>> asks;
};

class OrderEngine {
public:

    std::uint64_t ID = 0;
    OrderBook orderBook;

    void createOrder(std::uint64_t price, std::uint64_t quantity, Side side);

    void printOrderBook();
};