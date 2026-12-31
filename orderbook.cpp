#include "orderbook.h"

namespace market {
    std::size_t OrderBook::size() const {
        return orders_.size();
    }

    bool OrderBook::empty() const {
        return size() == 0;
    }

    bool OrderBook::addOrder(const Order& order) {
        if (!order.isActive() || contains(order.getId())) {
            return false;
        }

        orders_.push_back(order);
        return true;
    }

    bool OrderBook::contains(int id) const {
        for (const auto& o : orders_) {
            if (o.getId() == id) {
                return true;
            }
        }

        return false;
    }

    std::optional<Order> OrderBook::findOrder(int id) const {
        for (const auto& o : orders_) {
            if (o.getId() == id) {
                return o;
            }
        }

        return std::nullopt;
    }

    bool OrderBook::cancelOrder(int id) {
        for (auto it{orders_.begin()}; it != orders_.end(); ++it) {
            if (it->getId() == id) {
                orders_.erase(it);
                return true;
            }
        }

        return false;
    }

    bool OrderBook::executeOrder(int id, int quantity) {
        for (auto it{orders_.begin()}; it != orders_.end(); ++it) {
            if (it->getId() == id) {
                bool success = it->execute(quantity);

                if (it->getStatus() == OrderStatus::Filled) {
                    orders_.erase(it);
                }

                return success;
            }
        }

        return false;
    }

    std::optional<int> OrderBook::bestBid() const {
        std::optional<int> bestPrice;
        for (const auto& o : orders_) {
            if (o.getSide() == market::Side::Buy && (!bestPrice || o.getPrice() > bestPrice)) {
                bestPrice = o.getPrice();
            }
        }

        return bestPrice;
    }

    std::optional<int> OrderBook::bestAsk() const {
        std::optional<int> bestPrice;
        for (const auto& o : orders_) {
            if (o.getSide() == market::Side::Sell && (!bestPrice || o.getPrice() < bestPrice)) {
                bestPrice = o.getPrice();
            }
        }

        return bestPrice;
    }

    long long OrderBook::bestBidQuantity() const {
        std::optional<int> bestPrice;
        long long bestQuantity = 0;
        for (const auto& o : orders_) {
            if (o.getSide() == market::Side::Buy) {
                if (!bestPrice || o.getPrice() > *bestPrice) {
                    bestPrice = o.getPrice();
                    bestQuantity = o.getQuantity();
                }
                else if (o.getPrice() == *bestPrice) {
                    bestQuantity += o.getQuantity();
                }
            }
        }

        return bestQuantity;
    }

    long long OrderBook::bestAskQuantity() const {
        std::optional<int> bestPrice;
        long long bestQuantity = 0;
        for (const auto& o : orders_) {
            if (o.getSide() == market::Side::Sell) {
                if (!bestPrice || o.getPrice() < *bestPrice) {
                    bestPrice = o.getPrice();
                    bestQuantity = o.getQuantity();
                }
                else if (o.getPrice() == *bestPrice) {
                    bestQuantity += o.getQuantity();
                }
            }
        }

        return bestQuantity;
    }

    std::vector<int> OrderBook::orderIdsAtPrice(Side side, int price) const {
        std::vector<int> ids;
        for (const auto& o : orders_) {
            if (o.getSide() == side && o.getPrice() == price) {
                ids.push_back(o.getId());
            }
        }

        return ids;
    }
}