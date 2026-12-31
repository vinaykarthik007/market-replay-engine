#pragma once

namespace market {
    enum class Side {
        Buy,
        Sell
    };

    enum class OrderStatus {
        Active,
        Cancelled,
        Filled
    };
    
    class Order {
        int id_;
        Side side_;
        int price_;
        int quantity_;
        OrderStatus status_;

        public:
            Order(int id, Side side, int price, int quantity);
            int getId() const;
            Side getSide() const;
            int getPrice() const;
            int getQuantity() const;
            OrderStatus getStatus() const;
            bool isActive() const;
            long long value() const;
            bool updateQuantity(int quantity);
            bool cancel();
            bool execute(int quantity);
            void print() const;
    };

    bool canTrade(const Order& first, const Order& second);
}