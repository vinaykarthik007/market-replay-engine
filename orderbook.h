#pragma once

#include <vector>
#include <cstddef>
#include <optional>
#include "order.h"

namespace market {
    class OrderBook {
        std::vector<Order> orders_;

        public:
            std::size_t size() const;
            bool empty() const;
            bool addOrder(const Order& order);
            bool contains(int id) const;
            std::optional<Order> findOrder(int id) const;
            bool cancelOrder(int id);
            bool executeOrder(int id, int quantity);
            std::optional<int> bestBid() const;
            std::optional<int> bestAsk() const;
            long long bestBidQuantity() const;
            long long bestAskQuantity() const;
            std::vector<int> orderIdsAtPrice(Side side, int price) const;
    };
}