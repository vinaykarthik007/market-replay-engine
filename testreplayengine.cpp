#include <cassert>
#include <vector>
#include "replayengine.h"

void testSuccessfulReplay() {
    market::OrderBook book{};
    market::ReplayEngine engine{book};
    assert(book.size() == 0);
    assert(!book.bestBid());
    assert(book.bestBidQuantity() == 0);
    assert(!book.bestAsk());
    assert(book.bestAskQuantity() == 0);

    bool success = engine.apply({1, market::AddEvent{101, market::Side::Buy, 10000, 50}});
    assert(success);
    assert(book.size() == 1);
    assert(book.bestBid() == 10000);
    assert(book.bestBidQuantity() == 50);
    assert(!book.bestAsk());
    assert(book.bestAskQuantity() == 0);

    success = engine.apply({2, market::AddEvent{102, market::Side::Sell, 10025, 30}});
    assert(success);
    assert(book.size() == 2);
    assert(book.bestBid() == 10000);
    assert(book.bestBidQuantity() == 50);
    assert(book.bestAsk() == 10025);
    assert(book.bestAskQuantity() == 30);

    success = engine.apply({3, market::AddEvent{103, market::Side::Buy, 10010, 20}});
    assert(success);
    assert(book.size() == 3);
    assert(book.bestBid() == 10010);
    assert(book.bestBidQuantity() == 20);
    assert(book.bestAsk() == 10025);
    assert(book.bestAskQuantity() == 30);

    success = engine.apply({4, market::ExecuteEvent{101, 15}});
    assert(success);
    assert(book.size() == 3);
    assert(book.bestBid() == 10010);
    assert(book.bestBidQuantity() == 20);
    assert(book.bestAsk() == 10025);
    assert(book.bestAskQuantity() == 30);
    auto result = book.findOrder(101);
    assert(result);
    assert(result->getQuantity() == 35);

    success = engine.apply({5, market::CancelEvent{102}});
    assert(success);
    assert(book.size() == 2);
    assert(book.bestBid() == 10010);
    assert(book.bestBidQuantity() == 20);
    assert(!book.bestAsk());
    assert(book.bestAskQuantity() == 0);
    assert(!book.contains(102));

    success = engine.apply({6, market::ExecuteEvent{103, 20}});
    assert(success);
    assert(book.size() == 1);
    assert(book.bestBid() == 10000);
    assert(book.bestBidQuantity() == 35);
    assert(!book.bestAsk());
    assert(book.bestAskQuantity() == 0);
    assert(!book.contains(103));

    result = book.findOrder(101);
    assert(result);
    assert(result->isActive());
}

void testRejectedEventsInvariant(const market::OrderBook& book) {
    assert(book.size() == 1);
    auto result = book.findOrder(101);
    assert(result);
    assert(result->getSide() == market::Side::Buy);
    assert(result->getPrice() == 10000);
    assert(result->getQuantity() == 35);
    assert(result->getStatus() == market::OrderStatus::Active);
    assert(book.bestBid() == 10000);
    assert(book.bestBidQuantity() == 35);
    assert(!book.bestAsk());
    assert(book.bestAskQuantity() == 0);
}

void testRejectedEvents() {
    market::OrderBook book{};
    book.addOrder({101, market::Side::Buy, 10000, 35});
    market::ReplayEngine engine{book};

    bool success = engine.apply({7, market::AddEvent{101, market::Side::Sell, 11000, 100}});
    assert(!success);
    testRejectedEventsInvariant(book);

    success = engine.apply({8, market::AddEvent{104, market::Side::Buy, -100, 20}});
    assert(!success);
    testRejectedEventsInvariant(book);

    success = engine.apply({9, market::AddEvent{105, market::Side::Sell, 10025, 0}});
    assert(!success);
    testRejectedEventsInvariant(book);

    success = engine.apply({10, market::CancelEvent{999}});
    assert(!success);
    testRejectedEventsInvariant(book);

    success = engine.apply({11, market::ExecuteEvent{999, 10}});
    assert(!success);
    testRejectedEventsInvariant(book);

    success = engine.apply({12, market::ExecuteEvent{101, 36}});
    assert(!success);
    testRejectedEventsInvariant(book);

    success = engine.apply({13, market::ExecuteEvent{101, -1}});
    assert(!success);
    testRejectedEventsInvariant(book);

    success = engine.apply({14, market::ExecuteEvent{101, 0}});
    assert(!success);
    testRejectedEventsInvariant(book);

    success = engine.apply({15, market::AddEvent{0, market::Side::Buy, 10000, 10}});
    assert(!success);
    testRejectedEventsInvariant(book);

    success = engine.apply({16, market::AddEvent{106, market::Side::Buy, 0, 10}});
    assert(!success);
    testRejectedEventsInvariant(book);

    success = engine.apply({17, market::AddEvent{107, market::Side::Sell, 10000, -10}});
    assert(!success);
    testRejectedEventsInvariant(book);
}

void testDependencyInjection() {
    market::OrderBook bookA{};
    market::OrderBook bookB{};

    market::ReplayEngine engineA{bookA};
    market::ReplayEngine engineB{bookB};

    bool success = engineA.apply({1, market::AddEvent{101, market::Side::Buy, 10000, 50}});
    assert(success);
    assert(bookA.size() == 1);
    auto result = bookA.findOrder(101);
    assert(result);
    assert(result->getId() == 101);
    assert(result->getSide() == market::Side::Buy);
    assert(result->getPrice() == 10000);
    assert(result->getQuantity() == 50);
    assert(bookB.empty());

    success = engineB.apply({2, market::AddEvent{101, market::Side::Buy, 20000, 60}});
    assert(success);
    assert(bookB.size() == 1);
    result = bookB.findOrder(101);
    assert(result);
    assert(result->getId() == 101);
    assert(result->getSide() == market::Side::Buy);
    assert(result->getPrice() == 20000);
    assert(result->getQuantity() == 60);
    assert(bookA.size() == 1);
    result = bookA.findOrder(101);
    assert(result);
    assert(result->getId() == 101);
    assert(result->getSide() == market::Side::Buy);
    assert(result->getPrice() == 10000);
    assert(result->getQuantity() == 50);

    success = engineA.apply({3, market::CancelEvent{101}});
    assert(success);
    assert(bookA.empty());
    assert(!bookA.contains(101));
    assert(bookB.size() == 1);
    result = bookB.findOrder(101);
    assert(result);
    assert(result->getId() == 101);
    assert(result->getSide() == market::Side::Buy);
    assert(result->getPrice() == 20000);
    assert(result->getQuantity() == 60);

    market::ReplayEngine engineC{bookA};
    success = engineC.apply({4, market::AddEvent{102, market::Side::Sell, 5000, 30}});
    assert(success);
    assert(bookA.size() == 1);
    result = bookA.findOrder(102);
    assert(result);
    assert(result->getId() == 102);
    assert(result->getSide() == market::Side::Sell);
    assert(result->getPrice() == 5000);
    assert(result->getQuantity() == 30);
    
    success = engineA.apply({5, market::ExecuteEvent{102, 20}});
    assert(success);
    assert(bookA.size() == 1);
    result = bookA.findOrder(102);
    assert(result);
    assert(result->getId() == 102);
    assert(result->getSide() == market::Side::Sell);
    assert(result->getPrice() == 5000);
    assert(result->getQuantity() == 10);
    
}

void testFIFO() {
    market::OrderBook book{};
    market::ReplayEngine engine{book};

    bool success = engine.apply({1, market::AddEvent{201, market::Side::Buy, 10000, 50}});
    assert(success);
    std::vector result{201};
    assert(book.orderIdsAtPrice(market::Side::Buy, 10000) == result);
    assert(book.bestBidQuantity() == 50);

    success = engine.apply({2, market::AddEvent{202, market::Side::Buy, 10000, 30}});
    assert(success);
    result = {201, 202};
    assert(book.orderIdsAtPrice(market::Side::Buy, 10000) == result);
    assert(book.bestBidQuantity() == 80);

    success = engine.apply({3, market::AddEvent{203, market::Side::Buy, 10000, 20}});
    assert(success);
    result = {201, 202, 203};
    assert(book.orderIdsAtPrice(market::Side::Buy, 10000) == result);
    assert(book.bestBidQuantity() == 100);

    success = engine.apply({4, market::ExecuteEvent{202, 10}});
    assert(success);
    result = {201, 202, 203};
    assert(book.orderIdsAtPrice(market::Side::Buy, 10000) == result);
    assert(book.bestBidQuantity() == 90);

    success = engine.apply({5, market::CancelEvent{201}});
    assert(success);
    result = {202, 203};
    assert(book.orderIdsAtPrice(market::Side::Buy, 10000) == result);
    assert(book.bestBidQuantity() == 40);

    success = engine.apply({6, market::ExecuteEvent{202, 20}});
    assert(success);
    result = {203};
    assert(book.orderIdsAtPrice(market::Side::Buy, 10000) == result);
    assert(book.bestBidQuantity() == 20);

    success = engine.apply({7, market::CancelEvent{203}});
    assert(success);
    result = {};
    assert(book.orderIdsAtPrice(market::Side::Buy, 10000) == result);
    assert(book.bestBidQuantity() == 0);
    assert(book.empty());
}

void testCrossedMarket() {
    market::OrderBook book{};
    market::ReplayEngine engine{book};

    bool success = engine.apply({1, market::AddEvent{301, market::Side::Buy, 105, 50}});
    assert(success);

    success = engine.apply({2, market::AddEvent{302, market::Side::Sell, 100, 30}});
    assert(success);

    assert(book.size() == 2);
    assert(book.bestBid() == 105);
    assert(book.bestAsk() == 100);
    auto result = book.findOrder(301);
    assert(result);
    assert(result->getQuantity() == 50);
    result = book.findOrder(302);
    assert(result);
    assert(result->getQuantity() == 30);

}

void testSequenceValidation() {
    market::OrderBook book{};
    market::ReplayEngine engine{book};

    bool success = engine.apply({0, market::AddEvent{101, market::Side::Buy, 100, 50}});
    assert(!success);
    assert(engine.lastSequence() == 0);
    auto result = book.findOrder(101);
    assert(!result);

    success = engine.apply({1, market::AddEvent{101, market::Side::Buy, 100, 50}});
    assert(success);
    assert(engine.lastSequence() == 1);
    result = book.findOrder(101);
    assert(result);
    assert(result->getQuantity() == 50);

    success = engine.apply({1, market::ExecuteEvent{101, 10}});
    assert(!success);
    assert(engine.lastSequence() == 1);
    result = book.findOrder(101);
    assert(result);
    assert(result->getQuantity() == 50);

    success = engine.apply({3, market::ExecuteEvent{101, 10}});
    assert(success);
    assert(engine.lastSequence() == 3);
    result = book.findOrder(101);
    assert(result);
    assert(result->getQuantity() == 40);

    success = engine.apply({2, market::ExecuteEvent{101, 10}});
    assert(!success);
    assert(engine.lastSequence() == 3);
    result = book.findOrder(101);
    assert(result);
    assert(result->getQuantity() == 40);

    success = engine.apply({4, market::ExecuteEvent{101, 100}});
    assert(!success);
    assert(engine.lastSequence() == 3);
    result = book.findOrder(101);
    assert(result);
    assert(result->getQuantity() == 40);

    success = engine.apply({4, market::ExecuteEvent{101, 15}});
    assert(success);
    assert(engine.lastSequence() == 4);
    result = book.findOrder(101);
    assert(result);
    assert(result->getQuantity() == 25);

    success = engine.apply({10, market::CancelEvent{101}});
    assert(success);
    assert(engine.lastSequence() == 10);
    result = book.findOrder(101);
    assert(!result);
}

void testHistoricalUniqueness() {
    market::OrderBook book{};
    market::ReplayEngine engine{book};

    bool success = engine.apply({1, market::AddEvent{101, market::Side::Buy, 100, 50}});
    assert(success);
    assert(book.size() == 1);

    success = engine.apply({2, market::CancelEvent{101}});
    assert(success);
    assert(book.size() == 0);

    success = engine.apply({3, market::AddEvent{101, market::Side::Buy, 200, 30}});
    assert(!success);
    assert(book.size() == 0);

    success = engine.apply({4, market::AddEvent{102, market::Side::Sell, 110, 20}});
    assert(success);
    assert(book.size() == 1);

    success = engine.apply({5, market::ExecuteEvent{102, 20}});
    assert(success);
    assert(book.size() == 0);

    success = engine.apply({6, market::AddEvent{102, market::Side::Sell, 120, 10}});
    assert(!success);
    assert(book.size() == 0);
}

void testRejectedAdditions() {
    market::OrderBook book{};
    market::ReplayEngine engine{book};

    bool success = engine.apply({1, market::AddEvent{301, market::Side::Buy, -100, 50}});
    assert(!success);
    assert(engine.lastSequence() == 0);

    success = engine.apply({1, market::AddEvent{301, market::Side::Buy, 100, 50}});
    assert(success);
    assert(engine.lastSequence() == 1);

    success = engine.apply({2, market::AddEvent{302, market::Side::Sell, 110, 0}});
    assert(!success);
    assert(engine.lastSequence() == 1);

    success = engine.apply({2, market::AddEvent{302, market::Side::Sell, 110, 30}});
    assert(success);
    assert(engine.lastSequence() == 2);

    success = engine.apply({3, market::AddEvent{301, market::Side::Sell, 120, 10}});
    assert(!success);
    assert(engine.lastSequence() == 2);

    success = engine.apply({3, market::CancelEvent{302}});
    assert(success);
    assert(engine.lastSequence() == 3);
}

void testEmptyReplay() {
    market::OrderBook book{};
    market::ReplayEngine engine{book};
    std::vector<market::Event> events{};

    const auto result = engine.replay(events);
    assert(result.processed == 0);
    assert(result.accepted == 0);
    assert(result.rejected == 0);
    assert(book.size() == 0);
    assert(engine.lastSequence() == 0);
    assert(!book.bestBid());
    assert(!book.bestAsk());
}

std::vector<market::Event> createTestEvents() {
    return std::vector<market::Event> {
        {1, market::AddEvent{101, market::Side::Buy, 100, 50}},
        {2, market::AddEvent{102, market::Side::Sell, 105, 30}},
        {3, market::AddEvent{103, market::Side::Buy, 102, 40}},
        {4, market::ExecuteEvent{101, 20}},
        {4, market::ExecuteEvent{101, 20}},
        {5, market::CancelEvent{999}},
        {6, market::ExecuteEvent{103, 40}},
        {7, market::AddEvent{104, market::Side::Buy, 100, 25}},
        {8, market::AddEvent{103, market::Side::Sell, 110, 20}},
        {9, market::ExecuteEvent{102, 10}},
        {10, market::CancelEvent{104}}
    };
}

void testMixedReplay() {
    market::OrderBook book{};
    market::ReplayEngine engine{book};
    std::vector<market::Event> events = createTestEvents();

    const auto result = engine.replay(events);
    assert(result.processed == 11);
    assert(result.accepted == 8);
    assert(result.rejected == 3);

    assert(book.size() == 2);
    assert(book.bestBid() == 100);
    assert(book.bestBidQuantity() == 30);
    assert(book.bestAsk() == 105);
    assert(book.bestAskQuantity() == 20);
    assert(engine.lastSequence() == 10);

    auto order = book.findOrder(101);
    assert(order);
    assert(order->getSide() == market::Side::Buy);
    assert(order->getPrice() == 100);
    assert(order->getQuantity() == 30);
    assert(order->getStatus() == market::OrderStatus::Active);
    order = book.findOrder(102);
    assert(order);
    assert(order->getSide() == market::Side::Sell);
    assert(order->getPrice() == 105);
    assert(order->getQuantity() == 20);
    assert(order->getStatus() == market::OrderStatus::Active);
    order = book.findOrder(103);
    assert(!order);
    order = book.findOrder(104);
    assert(!order);
}

void testSameOrder(const market::OrderBook& bookA, const market::OrderBook& bookB, int id, bool expectAbsent) {
    auto orderA = bookA.findOrder(id);
    auto orderB = bookB.findOrder(id);

    if (expectAbsent) {
        assert(!orderA);
        assert(!orderB);
    }
    else {
        assert(orderA);
        assert(orderB);
        assert(orderA->getId() == id);
        assert(orderB->getId() == id);
        assert(orderA->getSide() == orderB->getSide());
        assert(orderA->getPrice() == orderB->getPrice());
        assert(orderA->getQuantity() == orderB->getQuantity());
        assert(orderA->getStatus() == orderB->getStatus());
    }
}

void testDeterminism() {
    market::OrderBook bookA{};
    market::OrderBook bookB{};

    market::ReplayEngine engineA{bookA};
    market::ReplayEngine engineB{bookB};

    std::vector<market::Event> events = createTestEvents();

    const auto resultA = engineA.replay(events);
    const auto resultB = engineB.replay(events);
    assert(resultA.processed == resultB.processed);
    assert(resultA.accepted == resultB.accepted);
    assert(resultA.rejected == resultB.rejected);
    assert(bookA.size() == bookB.size());
    assert(bookA.bestBid() == bookB.bestBid());
    assert(bookA.bestAsk() == bookB.bestAsk());
    assert(bookA.bestBidQuantity() == bookB.bestBidQuantity());
    assert(bookA.bestAskQuantity() == bookB.bestAskQuantity());
    testSameOrder(bookA, bookB, 101, false);
    testSameOrder(bookA, bookB, 102, false);
    testSameOrder(bookA, bookB, 103, true);
    testSameOrder(bookA, bookB, 104, true);
    assert(bookA.orderIdsAtPrice(market::Side::Buy, 100) == bookB.orderIdsAtPrice(market::Side::Buy, 100));
    assert(bookA.orderIdsAtPrice(market::Side::Sell, 105) == bookB.orderIdsAtPrice(market::Side::Sell, 105));
    assert(engineA.lastSequence() == engineB.lastSequence());
}

void testSplitReplay() {
    market::OrderBook bookA{};
    market::OrderBook bookB{};

    market::ReplayEngine engineA{bookA};
    market::ReplayEngine engineB{bookB};

    std::vector<market::Event> events = createTestEvents();
    std::span<const market::Event> view{events};

    auto firstBatch = view.first(5);
    auto secondBatch = view.subspan(5);

    auto result = engineA.replay(events);
    assert(result.processed == 11);
    assert(result.accepted == 8);
    assert(result.rejected == 3);

    result = engineB.replay(firstBatch);
    assert(result.processed == 5);
    assert(result.accepted == 4);
    assert(result.rejected == 1);

    result = engineB.replay(secondBatch);
    assert(result.processed == 6);
    assert(result.accepted == 4);
    assert(result.rejected == 2);

    assert(bookA.size() == bookB.size());
    assert(bookA.bestBid() == bookB.bestBid());
    assert(bookA.bestAsk() == bookB.bestAsk());
    assert(bookA.bestBidQuantity() == bookB.bestBidQuantity());
    assert(bookA.bestAskQuantity() == bookB.bestAskQuantity());
    assert(bookA.orderIdsAtPrice(market::Side::Buy, 100) == bookB.orderIdsAtPrice(market::Side::Buy, 100));
    assert(bookA.orderIdsAtPrice(market::Side::Sell, 105) == bookB.orderIdsAtPrice(market::Side::Sell, 105));

    testSameOrder(bookA, bookB, 101, false);
    testSameOrder(bookA, bookB, 102, false);
    testSameOrder(bookA, bookB, 103, true);
    testSameOrder(bookA, bookB, 104, true);
    assert(engineA.lastSequence() == engineB.lastSequence());

}

void testFIFODeterminism() {
    market::OrderBook bookA{};
    market::OrderBook bookB{};

    market::ReplayEngine engineA{bookA};
    market::ReplayEngine engineB{bookB};

    std::vector<market::Event> events{
        {1, market::AddEvent{300, market::Side::Buy, 100, 50}},
        {2, market::AddEvent{100, market::Side::Buy, 100, 30}},
        {3, market::AddEvent{200, market::Side::Buy, 100, 40}},
        {4, market::ExecuteEvent{300, 10}},
        {5, market::CancelEvent{100}},
        {6, market::AddEvent{150, market::Side::Buy, 100, 20}}
    };

    std::span<const market::Event> view{events};

    engineA.replay(events);
    engineB.replay(view.first(3));
    engineB.replay(view.subspan(3));

    const std::vector<int> expected{300, 200, 150};

    assert(bookA.orderIdsAtPrice(market::Side::Buy, 100)
           == expected);
    assert(bookB.orderIdsAtPrice(market::Side::Buy, 100)
           == expected);

    assert(bookA.bestBidQuantity() == 100);
    assert(bookB.bestBidQuantity() == 100);
    assert(engineA.lastSequence() == 6);
    assert(engineB.lastSequence() == 6);
}

int main() {
    testSuccessfulReplay();
    testRejectedEvents();
    testDependencyInjection();
    testFIFO();
    testCrossedMarket();
    testSequenceValidation();
    testHistoricalUniqueness();
    testRejectedAdditions();
    testEmptyReplay();
    testMixedReplay();
    testDeterminism();
    testSplitReplay();
    testFIFODeterminism();
}