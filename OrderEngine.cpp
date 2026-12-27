#include "OrderEngine.h"

#include <string>
#include <iostream>
#include <iterator>

void OrderEngine::createOrder(std::uint64_t price, std::uint64_t quantity, Side side) {
    Order order;
    OrderEngine::ID += 1;

    order.ID = OrderEngine::ID;
    order.price = price;
    order.quantity = quantity;
    order.side = side;

    if (order.side == Side::Buy) {
        while (order.quantity > 0 && !orderBook.asks.empty() && orderBook.asks.begin()->first <= order.price) {
            if (orderBook.asks.begin()->second.front().quantity <= order.quantity) {
                order.quantity -= orderBook.asks.begin()->second.front().quantity;
                orderBook.asks.begin()->second.pop_front();
                if (orderBook.asks.begin()->second.empty()) {
                    orderBook.asks.erase(orderBook.asks.begin()->first);
                }
            } else {
                orderBook.asks.begin()->second.front().quantity -= order.quantity;
                order.quantity -= order.quantity;
            }
        }
        if (order.quantity > 0) {
            orderBook.bids[order.price].push_back(order);
        }
    } else {
        while (order.quantity > 0 && !orderBook.bids.empty() && std::prev(orderBook.bids.end())->first >= order.price) {
            if (std::prev(orderBook.bids.end())->second.front().quantity <= order.quantity) {
                order.quantity -= std::prev(orderBook.bids.end())->second.front().quantity;
                std::prev(orderBook.bids.end())->second.pop_front();
                if (std::prev(orderBook.bids.end())->second.empty()) {
                    orderBook.bids.erase(std::prev(orderBook.bids.end())->first);
                }
            } else {
                std::prev(orderBook.bids.end())->second.front().quantity -= order.quantity;
                order.quantity -= order.quantity;
            }
        }
        if (order.quantity > 0) {
            orderBook.asks[order.price].push_back(order);
        }
    } 
}

void OrderEngine::printOrderBook() {
    std::cout << "orderbook\n" << std::string(30, '-') << "\n";
    for (auto i = orderBook.asks.rbegin(); i != orderBook.asks.rend(); i++) {
        uint64_t totalQuantity = 0;
        for (Order order : i->second) {
            totalQuantity += order.quantity;
        }
        std::cout << double(i->first) / 100 << "\t" << totalQuantity << "\n";
    }
    std::cout << "\n\n";
    for (auto i = orderBook.bids.rbegin(); i != orderBook.bids.rend(); i++) {
        uint64_t totalQuantity = 0;
        for (Order order : i->second) {
            totalQuantity += order.quantity;
        }
        std::cout << double(i->first) / 100 << "\t" << totalQuantity << "\n";
    }
}