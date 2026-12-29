#include "OrderEngine.h"

#include <iostream>
#include <iterator>

uint64_t OrderEngine::getID() {
    OrderEngine::ID += 1;
    return ID;
};


OrderReport OrderEngine::order(Side side, OrderType type, std::uint64_t quantity, std::optional<std::uint64_t> price) {

    OrderReport report;
    Order* orderPtr = OrderEngine::createOrder(side, type, quantity, price);
    // std::cout << "test" << std::endl;
    //std::cout << orderPtr << std::endl;
    report.ID = orderPtr->ID;
    
    if (orderPtr->status == Status::Started) {
        report.outcome = "FAIL";
        return report;
    }
    // std::cout << "test" << std::endl;
    report = placeOrder(*orderPtr);
    return report;
};

Order* OrderEngine::createOrder(Side side, OrderType type, std::uint64_t quantity, std::optional<std::uint64_t> price) {

    // original method create the class then created the pointer to the class, but then after the function as I returned the 
    // class the class the pointer pointed to was killed, so instead use new which creates the class and does not kill it after
    // returnin the pointer
    Order* orderPtr = new Order;

    orderPtr->ID = OrderEngine::getID();
    orderPtr->quantity = quantity;
    orderPtr->side = side;
    orderPtr->status = Status::Started;
    orderPtr->type = type;

    orders[orderPtr->ID] = orderPtr;

    if (orderPtr->quantity == 0) {
        return orderPtr;
    }
    if (type == OrderType::Market && !price.has_value()) {
        if (side == Side::Buy && !orderBook.asks.empty()) {
            orderPtr->price = orderBook.asks.begin()->first;
            orderPtr->status = Status::Ready;
        } else if (side == Side::Sell && !orderBook.bids.empty()) {
            orderPtr->price = orderBook.bids.rbegin()->first;
            orderPtr->status = Status::Ready;
        }
    } else if (type == OrderType::Limit && price.has_value()) {
        orderPtr->price = *price;
        orderPtr->status = Status::Ready;
    }
    return orderPtr;
}

// asks.empty() -> head == std::nullptr

OrderReport OrderEngine::placeOrder(Order& order) {
    // here I use a Order& combined with inputting the dereferenced class, so that I will not use a copy of the variable, and just use
    // the actual variable
    // std::cout << &order << std::endl;
    // std::cout << "test" << std::endl;
    if (order.side == Side::Buy) {
        // check orderbook asks have available levels, and the levels are less/equal than the order price
        while (order.quantity > 0 && !orderBook.asks.empty() && (orderBook.asks.begin()->first <= order.price || order.type == OrderType::Market)) {
            // std::cout << "test" << std::endl;
            // for the best ask check that first quantity is less/equal to the order quantity
            if (orderBook.asks.begin()->second.head->quantity <= order.quantity) {
                // as the orderbook quantity is less remove it from the orderbook and subtract that quantity from the order
                order.quantity -= orderBook.asks.begin()->second.head->quantity;
                // Here I set the head value to the next one in the linkedlist
                orderBook.asks.begin()->second.head = orderBook.asks.begin()->second.head->next;
                // this then checks if the head is a nullptr in that case it erases that price level becuase theres nothing
                if (orderBook.asks.begin()->second.head == nullptr) {
                    orderBook.asks.erase(orderBook.asks.begin()->first);
                }
            } else {
                orderBook.asks.begin()->second.head->quantity -= order.quantity;
                order.quantity -= order.quantity;
            }
        }
        // if there is still quantity left and the order is a limit create a resting order
        if (order.quantity > 0 && order.type == OrderType::Limit) {
            if (orderBook.bids[order.price].head == nullptr && orderBook.bids[order.price].tail == nullptr) {
                orderBook.bids[order.price].head = orderBook.bids[order.price].tail = &order;
            } else {
                // a = b = c -> b=c then a=b, its right associative
                // std::cout << orderBook.bids[order.price].tail << std::endl;
                order.prev = orderBook.bids[order.price].tail;
                orderBook.bids[order.price].tail = orderBook.bids[order.price].tail->next = &order;
                // std::cout << orderBook.bids[order.price].tail << std::endl;
                // std::cout << &order << std::endl;
            }
        }
    } else {
        // std::cout << "test" << std::endl;
        // std::cout << "quantity: " << order.quantity << std::endl;
        // std::cout << "best bid: " << std::prev(orderBook.bids.end())->first << ", order price: " << order.price << std::endl;
        while (order.quantity > 0 && !orderBook.bids.empty() && (std::prev(orderBook.bids.end())->first >= order.price || order.type == OrderType::Market)) {
            std::cout << "test1" << std::endl;
            if (std::prev(orderBook.bids.end())->second.head->quantity <= order.quantity) {
                order.quantity -= std::prev(orderBook.bids.end())->second.head->quantity;
                std::prev(orderBook.bids.end())->second.head = std::prev(orderBook.bids.end())->second.head->next;
                if (std::prev(orderBook.bids.end())->second.head == nullptr) {
                    orderBook.bids.erase(std::prev(orderBook.bids.end())->first);
                }
            } else {
                std::prev(orderBook.bids.end())->second.head->quantity -= order.quantity;
                order.quantity -= order.quantity;
            }
        }
        if (order.quantity > 0 && order.type == OrderType::Limit) {
            // orderBook.asks[order.price].push_back(order);
            orders[order.ID] = &order;
            if (orderBook.asks[order.price].head == nullptr && orderBook.asks[order.price].tail == nullptr) {
                orderBook.asks[order.price].head = orderBook.asks[order.price].tail = &order;
            } else {
                orderBook.asks[order.price].tail = orderBook.asks[order.price].tail->next = &order;
            }
        }
    }
    OrderReport report;
    report.ID = order.ID;
    report.outcome = "SUCCESS";

    return report;
};

void OrderEngine::cancelOrder(std::uint64_t orderID) {
    if (orders.find(orderID) != orders.end() && orders[orderID]->status != Status::Cancelled) {
        orders[orderID]->status = Status::Cancelled;
        // std::cout << "cancelling order" << std::endl;
        // std::cout << orders[orderID]->prev << " : " << &orders[orderID] <<  " : " << orders[orderID]->next << std::endl;
        // std::cout << orders[orderID]->prev << "->" << orders[orderID]->prev->next << std::endl;
        
        if (orders[orderID]->prev == nullptr && orders[orderID]->next == nullptr) {
            // std::cout << "OIJFOPIJFOPIJ" << std::endl;
            if (orders[orderID]->side == Side::Buy) {
                OrderEngine::orderBook.bids.erase(orders[orderID]->price);
                // OrderEngine::orderBook.bids[orders[orderID]->price].head = OrderEngine::orderBook.bids[orders[orderID]->price].tail = nullptr;
            } else {
                OrderEngine::orderBook.asks.erase(orders[orderID]->price);
                // OrderEngine::orderBook.asks[orders[orderID]->price].head = OrderEngine::orderBook.asks[orders[orderID]->price].tail = nullptr;
            }
            
        } else {
            orders[orderID]->prev->next = orders[orderID]->next;
        }
        // std::cout << orders[orderID]->prev << "->" << orders[orderID]->prev->next << std::endl;
    }
}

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
        Order* orderPtr = i->second.head;
        while (orderPtr != nullptr) {
            totalQuantity += orderPtr->quantity;
            orderPtr = orderPtr->next;
        }
        std::cout << double(i->first) / 100 << "\t" << totalQuantity << "\n";
    }
    std::cout << "\n\n";
    for (auto i = orderBook.bids.rbegin(); i != orderBook.bids.rend(); i++) {
        uint64_t totalQuantity = 0;
        Order* orderPtr = i->second.head;
        while (orderPtr != nullptr) {
            totalQuantity += orderPtr->quantity;
            orderPtr = orderPtr->next;
        }
        std::cout << double(i->first) / 100 << "\t" << totalQuantity << "\n";
    }
}

OrderEngine::OrderEngine() {

}

OrderEngine::~OrderEngine() {
    for (auto a : orders) {
        delete a.second;
    }
}