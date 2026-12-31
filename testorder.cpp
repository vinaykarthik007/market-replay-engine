#include <cassert>
#include <stdexcept>
#include "order.h"

void expectInvalidOrder(int id, market::Side side, int price, int quantity) {
    bool exception = false;
    try {
        market::Order order{id, side, price, quantity};
    }
    catch (const std::invalid_argument& e) {
        exception = true;
    }
    assert(exception);
}

int main() {
    market::Order order{101, market::Side::Buy, 10000, 50};

    bool success{order.isActive()};
    assert(success);
    assert(order.getQuantity() == 50);
    assert(order.getStatus() == market::OrderStatus::Active);

    success = order.value() == 500000;
    assert(success);
    assert(order.getQuantity() == 50);
    assert(order.getStatus() == market::OrderStatus::Active);

    success = order.updateQuantity(100);
    assert(success);
    assert(order.getQuantity() == 100);
    assert(order.getStatus() == market::OrderStatus::Active);

    success = order.updateQuantity(-5);
    assert(!success);
    assert(order.getQuantity() == 100);
    assert(order.getStatus() == market::OrderStatus::Active);

    success = order.execute(30);
    assert(success);
    assert(order.getQuantity() == 70);
    assert(order.getStatus() == market::OrderStatus::Active);

    success = order.execute(80);
    assert(!success);
    assert(order.getQuantity() == 70);
    assert(order.getStatus() == market::OrderStatus::Active);

    success = order.execute(70);
    assert(success);
    assert(order.getQuantity() == 0);
    assert(order.getStatus() == market::OrderStatus::Filled);

    success = order.cancel();
    assert(!success);
    assert(order.getQuantity() == 0);
    assert(order.getStatus() == market::OrderStatus::Filled);

    success = order.updateQuantity(50);
    assert(!success);
    assert(order.getQuantity() == 0);
    assert(order.getStatus() == market::OrderStatus::Filled);

    market::Order order2{102, market::Side::Buy, 20000, 30};

    success = order2.cancel();
    assert(success);
    assert(order2.getQuantity() == 30);
    assert(order2.getStatus() == market::OrderStatus::Cancelled);

    success = order2.cancel();
    assert(!success);
    assert(order2.getQuantity() == 30);
    assert(order2.getStatus() == market::OrderStatus::Cancelled);

    success = order2.execute(30);
    assert(!success);
    assert(order2.getQuantity() == 30);
    assert(order2.getStatus() == market::OrderStatus::Cancelled);

    success = order2.updateQuantity(30);
    assert(!success);
    assert(order2.getQuantity() == 30);
    assert(order2.getStatus() == market::OrderStatus::Cancelled);

    market::Order order3 {103, market::Side::Buy, 2000000000, 1000000};

    success = order3.value() == 2000000000000000;
    assert(success);

    market::Order order4{104, market::Side::Buy, 90, 30};

    market::Order order5{105, market::Side::Buy, 100, 30};

    market::Order order6{106, market::Side::Sell, 90, 30};

    market::Order order7{107, market::Side::Sell, 100, 30};

    market::Order order8{108, market::Side::Sell, 110, 30};

    market::Order order9{109, market::Side::Buy, 100, 30};
    order9.cancel();

    market::Order order10{110, market::Side::Sell, 90, 10};
    order10.execute(10);

    success = market::canTrade(order5, order6);
    assert(success);

    success = market::canTrade(order5, order7);
    assert(success);

    success = market::canTrade(order5, order8);
    assert(!success);

    success = market::canTrade(order6, order5);
    assert(success);

    success = market::canTrade(order5, order4);
    assert(!success);

    success = market::canTrade(order7, order8);
    assert(!success);

    success = market::canTrade(order9, order6);
    assert(!success);

    success = market::canTrade(order10, order5);
    assert(!success);

    expectInvalidOrder(0, market::Side::Buy, 20, 30);
    expectInvalidOrder(-5, market::Side::Buy, 20, 30);
    expectInvalidOrder(10, market::Side::Buy, 0, 30);
    expectInvalidOrder(10, market::Side::Buy, -5, 30);
    expectInvalidOrder(10, market::Side::Sell, 30, 0);
    expectInvalidOrder(10, market::Side::Sell, 30, -5);
    expectInvalidOrder(10, market::Side::Sell, 30, -5);
    expectInvalidOrder(103, static_cast<market::Side>(42), 100, 20);

    market::Order original{101, market::Side::Buy, 10000, 50};
    market::Order copy{original};
    success = copy.execute(20);
    assert(success);
    assert(original.getQuantity() == 50);
    assert(copy.getQuantity() == 30);
}