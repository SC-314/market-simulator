#pragma once

#include <cstdint>
#include <deque>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>

enum class OrderType {
    Market,
    Limit
};

enum class Side {
    Buy,
    Sell
};

enum class Status {
    Started,
    Ready,
    Complete,
    Cancelled
};


struct Order {
    std::uint64_t ID;
    Status status;
    Side side;
    std::uint64_t price;
    std::uint64_t quantity;
    OrderType type;
    
};

struct OrderReport {
    std::uint64_t ID;
    std::string outcome;
};

struct OrderBook {
    std::map<std::uint64_t, std::deque<Order>> bids;
    std::map<std::uint64_t, std::deque<Order>> asks;
};

class OrderEngine {
public:
    OrderBook orderBook;

    OrderReport order(Side side, OrderType type, std::uint64_t quantity, std::optional<std::uint64_t> price = std::nullopt);

    OrderReport cancelOrder(std::uint64_t ID);

    void printOrderBook();

    std::optional<std::uint64_t> bestAsk();

    std::optional<std::uint64_t> bestBid();

private:

    std::uint64_t ID = 0;

    std::unordered_map<std::uint64_t, Order> orders;

    std::uint64_t getID();

    Order createOrder(Side side, OrderType type, std::uint64_t quantity, std::optional<std::uint64_t> price = std::nullopt);

    OrderReport placeOrder(Order order);
};