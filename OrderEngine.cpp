#include "OrderEngine.h"

#include <iostream>
#include <iterator>

uint64_t OrderEngine::getID() {
    OrderEngine::ID += 1;
    return ID;
};


OrderReport OrderEngine::order(Side side, OrderType type, std::uint64_t quantity, std::optional<std::uint64_t> price) {
  
    OrderReport report;
    Order order = OrderEngine::createOrder(side, type, quantity, price);
    report.ID = order.ID;
    
    if (order.status == Status::Started) {
        report.outcome = "FAIL";
        return report;
    }

    report = placeOrder(order);

    return report;
};

Order OrderEngine::createOrder(Side side, OrderType type, std::uint64_t quantity, std::optional<std::uint64_t> price) {
    
    Order order;
    order.ID = OrderEngine::getID();
    order.quantity = quantity;
    order.side = side;
    order.status = Status::Started;
    order.type = type;

    if (order.quantity == 0) {
        return order;
    }


    if (type == OrderType::Market && !price.has_value()) {
        if (side == Side::Buy && !orderBook.asks.empty()) {
            order.price = orderBook.asks.begin()->first;
            order.status = Status::Ready;
        } else if (side == Side::Sell && !orderBook.bids.empty()) {
            order.price = orderBook.bids.rbegin()->first;
            order.status = Status::Ready;
        }
    } else if (type == OrderType::Limit && price.has_value()) {
        order.price = *price;
        order.status = Status::Ready;
    }
    return order;
}

OrderReport OrderEngine::placeOrder(Order order) {
    if (order.side == Side::Buy) {
        while (order.quantity > 0 && !orderBook.asks.empty() && (orderBook.asks.begin()->first <= order.price || order.type == OrderType::Market)) {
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
        if (order.quantity > 0 && order.type == OrderType::Limit) {
            orderBook.bids[order.price].push_back(order);
        }
    } else {
        while (order.quantity > 0 && !orderBook.bids.empty() && (std::prev(orderBook.bids.end())->first >= order.price || order.type == OrderType::Market)) {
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
        if (order.quantity > 0 && order.type == OrderType::Limit) {
            orderBook.asks[order.price].push_back(order);
        }
    }
    OrderReport report;
    report.ID = order.ID;
    report.outcome = "SUCCESS";

    return report;
};


std::optional<std::uint64_t> OrderEngine::bestBid() {
    if (!orderBook.bids.empty()) {
        return orderBook.bids.rbegin()->first;
    } else{
        return std::nullopt;
    }
}

std::optional<std::uint64_t> OrderEngine::bestAsk() {
    if (!orderBook.asks.empty()) {
        return orderBook.asks.begin()->first;
    } else{
        return std::nullopt;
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