#include <cstdint>
#include <random>
#include <deque>
#include <map>
#include <iterator>
#include <iostream>
#include <string>
#include <fstream>
#include <cmath>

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