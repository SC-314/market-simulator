#include "OrderEngine.h"

#include <cstdint>
#include <fstream>
#include <iterator>
#include <random>

int main() {

    std::mt19937 rng(0);

    OrderEngine orderEngine;

    std::uniform_int_distribution<int> uniformDist;
    std::normal_distribution<double> normalDist(0, 1000);

    std::ofstream file("prices.csv");

    file << "steps,bestBid,price,BestAsk" << "\n";
    for (int i = 0; i < 10000; i++) {

        std::uint64_t price = 10000;
        if (!orderEngine.orderBook.bids.empty() && !orderEngine.orderBook.asks.empty()) {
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