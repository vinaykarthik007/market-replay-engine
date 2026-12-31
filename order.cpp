#include <stdexcept>
#include <iostream>
#include "order.h"

namespace market {
    Order::Order(int id, Side side, int price, int quantity) 
    : id_{id}, side_{side}, price_{price}, quantity_{quantity}, status_{OrderStatus::Active} {
        if (id <= 0) {
            throw std::invalid_argument("Invalid Order id");
        }

        if (side != Side::Buy && side != Side::Sell) {
            throw std::invalid_argument("Invalid Order side");
        }

        if (price <= 0) {
            throw std::invalid_argument("Invalid Order price");
        }

        if (quantity <= 0) {
            throw std::invalid_argument("Invalid Order quantity");
        }
    }

    int Order::getId() const {
        return id_;
    }
    
    Side Order::getSide() const {
        return side_;
    }
    
    int Order::getPrice() const {
        return price_;
    }
    
    int Order::getQuantity() const {
        return quantity_;
    }
    
    OrderStatus Order::getStatus() const {
        return status_;
    }

    bool Order::isActive() const {
        return status_ == market::OrderStatus::Active;
    }

    long long Order::value() const {
        return static_cast<long long>(price_) * quantity_;
    }

    bool Order::updateQuantity(int quantity) {
        if (quantity <= 0) {
            return false;
        }

        if (!isActive()) {
            return false;
        }

        quantity_ = quantity;
        return true;
    }

    bool Order::cancel() {
        if (isActive()) {
            status_ = OrderStatus::Cancelled;
            return true;
        }
        
        return false;
    }

    bool Order::execute(int quantity) {
        if (!isActive()) {
            return false;
        }

        if (quantity <= 0 || quantity > quantity_) {
            return false;
        }

        quantity_ -= quantity;

        if (quantity_ == 0) {
            status_ = OrderStatus::Filled;
        }

        return true;
    }

    void Order::print() const {
        std::cout << "Order ID: " << id_ << '\n';

        if (side_ == Side::Buy) {
            std::cout << "Side: BUY" << '\n';
        }
        else if (side_ == Side::Sell) {
            std::cout << "Side: SELL" << '\n';
        }
        
        std::cout << "Price: " << price_ << " cents\n";
        std::cout << "Quantity: " << quantity_ << '\n';

        if (isActive()) {
            std::cout << "Status: ACTIVE" << '\n';
        }
        else if (status_ == OrderStatus::Cancelled) {
            std::cout << "Status: CANCELLED" << '\n';
        }
        else if (status_ == OrderStatus::Filled) {
            std::cout << "Status: FILLED" << '\n';
        }
    }

    bool canTrade(const Order& first, const Order& second) {
        return first.isActive() && second.isActive() && first.getSide() != second.getSide() && 
        ((first.getSide() == Side::Buy && first.getPrice() >= second.getPrice()) || 
        (second.getSide() == Side::Buy && second.getPrice() >= first.getPrice()));
    }
}