#include "main.h"

void OrderEngine::order(std::uint64_t price, std::uint64_t quantity, Side side) {
    
}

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
                std::prev(orderBook.bids.end())->second.pop_back();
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

int main() {

    std::mt19937 rng(0);

    OrderEngine orderEngine;

    std::uniform_int_distribution<int> uniformDist;
    std::normal_distribution<double> normalDist(0, 1000);

    std::ofstream file("prices.csv");

    file << "steps,bestBid,price,BestAsk" << "\n";
    for (int i = 0; i < 10000; i++) {

        std::uint64_t price = 10000;
        if (!orderEngine.orderBook.bids.empty() && !orderEngine.orderBook.bids.empty()) {
            std::uint64_t price = (std::prev(orderEngine.orderBook.bids.end())->first + orderEngine.orderBook.asks.begin()->first) / 2;
            file << i << "," << double(std::prev(orderEngine.orderBook.bids.end())->first) / 100 << "," << double(price) / 100 << "," << double(orderEngine.orderBook.asks.begin()->first) / 100 << "\n";
        } else {
            file << i << "," << price / 100 << "," << double(price) / 100 << "," << price / 100 << "\n";
        }

        double noise = normalDist(rng);
        
        std::uint64_t quantity = (uniformDist(rng) % 20);

        if (!orderEngine.orderBook.asks.empty() && !orderEngine.orderBook.bids.empty() && uniformDist(rng) % 2 == 0) { // market
            if (uniformDist(rng) % 2 == 0) {
                orderEngine.createOrder(orderEngine.orderBook.asks.begin()->first, quantity * 10, Side::Buy);
            } else {
                orderEngine.createOrder(std::prev(orderEngine.orderBook.bids.end())->first, quantity * 10, Side::Sell);
            }
        } else {
            if (uniformDist(rng) % 2 == 0) { // limit
                orderEngine.createOrder(price + noise, quantity, Side::Buy);
            } else {
                orderEngine.createOrder(price + noise, quantity, Side::Sell);
            }
        }

    }
    file.close();

    orderEngine.printOrderBook();
}