#include <cassert>
#include "orderbook.h"

void testAddAndFind(market::OrderBook& book) {
    assert(book.size() == 0);

    market::Order order1{101, market::Side::Buy, 10000, 50};
    bool success = book.addOrder(order1);
    assert(success);
    assert(book.size() == 1);

    market::Order order2{102, market::Side::Sell, 10025, 30};
    success = book.addOrder(order2);
    assert(success);
    assert(book.size() == 2);

    market::Order order3{103, market::Side::Buy, 9990, 100};
    success = book.addOrder(order3);
    assert(success);
    assert(book.size() == 3);

    success = book.addOrder(order1);
    assert(!success);
    assert(book.size() == 3);

    if (book.findOrder(102)) {
        success = true;
    }
    else {
        success = false;
    }
    assert(success);
    assert(book.size() == 3);

    if (book.findOrder(999)) {
        success = true;
    }
    else {
        success = false;
    }
    assert(!success);
    assert(book.size() == 3);

    assert(book.contains(103));
    assert(book.size() == 3);

    assert(!book.contains(999));
    assert(book.size() == 3);

    market::Order order4{104, market::Side::Sell, 10050, 25};
    order4.cancel();
    success = book.addOrder(order4);
    assert(!success);
    assert(book.size() == 3);

    market::Order order5{105, market::Side::Sell, 10050, 5};
    order5.execute(5);
    success = book.addOrder(order5);
    assert(!success);
    assert(book.size() == 3);

    auto result{book.findOrder(101)};
    assert(result.has_value());

    success = {result->execute(20)};
    assert(success);
    assert(result->getQuantity() == 30);

    result = book.findOrder(101);
    assert(result && result->getQuantity() == 50);

    success = order1.execute(20);
    assert(success);
    assert(order1.getQuantity() == 30);

    result = book.findOrder(101);
    assert(result && result->getQuantity() == 50);
}

void testCancelAndExecute(market::OrderBook& book) {
    book.addOrder({101, market::Side::Buy, 100, 50});
    book.addOrder({102, market::Side::Buy, 100, 30});
    book.addOrder({103, market::Side::Sell, 105, 20});
    book.addOrder({104, market::Side::Buy, 100, 40});

    bool success = book.cancelOrder(102);
    assert(success);
    assert(book.size() == 3);
    assert(!book.contains(102));
    
    success = book.cancelOrder(102);
    assert(!success);
    assert(book.size() == 3);
    assert(!book.contains(102));

    success = book.executeOrder(101, 20);
    assert(success);
    assert(book.size() == 3);
    auto result = book.findOrder(101);
    assert(result && result->getQuantity() == 30);

    success = book.executeOrder(101, 40);
    assert(!success);
    assert(book.size() == 3);
    result = book.findOrder(101);
    assert(result && result->getQuantity() == 30);

    success = book.executeOrder(101, 30);
    assert(success);
    assert(book.size() == 2);
    assert(!book.contains(101));

    success = book.executeOrder(999, 10);
    assert(!success);
    assert(book.size() == 2);
    assert(!book.contains(999));

    success = book.executeOrder(103, 0);
    assert(!success);
    assert(book.size() == 2);
    assert(book.contains(103));

    success = book.executeOrder(103, -5);
    assert(!success);
    assert(book.size() == 2);
    assert(book.contains(103));

    success = book.cancelOrder(104);
    assert(success);
    assert(book.size() == 1);
    assert(book.contains(103));

    success = book.cancelOrder(103);
    assert(success);
    assert(book.size() == 0);
    assert(book.empty());

    for (int i = 1; i <= 10; i++) {
        book.addOrder({100+i, market::Side::Buy, 100, 50});
    }
    market::OrderBook bookCopy = book;

    success = bookCopy.cancelOrder(101);
    assert(success);
    assert(bookCopy.size() == 9);
    assert(!bookCopy.contains(101));

    bookCopy = book;
    success = bookCopy.cancelOrder(105);
    assert(success);
    assert(bookCopy.size() == 9);
    assert(!bookCopy.contains(105));

    bookCopy = book;
    success = bookCopy.cancelOrder(110);
    assert(success);
    assert(bookCopy.size() == 9);
    assert(!bookCopy.contains(110));
}

void testEmptyBook(market::OrderBook& book) {
    assert(book.bestBid() == std::nullopt);
    assert(book.bestAsk() == std::nullopt);
    assert(book.bestBidQuantity() == 0);
    assert(book.bestAskQuantity() == 0);
    std::vector<int> result{}; 
    assert(book.orderIdsAtPrice(market::Side::Buy, 10000) == result);
}

void testOneSidedBook(market::OrderBook& book) {
    book.addOrder({101, market::Side::Buy, 10000, 50});
    assert(book.bestBid() == 10000);
    assert(book.bestAsk() == std::nullopt);
    assert(book.bestBidQuantity() == 50);
    assert(book.bestAskQuantity() == 0);

    book.cancelOrder(101);
    book.addOrder({101, market::Side::Sell, 10000, 50});
    assert(book.bestBid() == std::nullopt);
    assert(book.bestAsk() == 10000);
    assert(book.bestBidQuantity() == 0);
    assert(book.bestAskQuantity() == 50);
}

void testMarketDepth(market::OrderBook& book) {
    book.addOrder({101, market::Side::Buy, 10000, 50});
    book.addOrder({102, market::Side::Buy, 10005, 30});
    book.addOrder({103, market::Side::Sell, 10020, 40});
    book.addOrder({104, market::Side::Buy, 10005, 20});
    book.addOrder({105, market::Side::Sell, 10015, 60});
    book.addOrder({106, market::Side::Sell, 10015, 10});
    book.addOrder({107, market::Side::Buy, 9990, 100});
    assert(book.bestBid() == 10005);
    assert(book.bestAsk() == 10015);
    assert(book.bestBidQuantity() == 50);
    assert(book.bestAskQuantity() == 70);
    std::vector<int> result{102, 104};
    assert(book.orderIdsAtPrice(market::Side::Buy, 10005) == result);
    result = {105, 106};
    assert(book.orderIdsAtPrice(market::Side::Sell, 10015) == result);
    result = {};
    assert(book.orderIdsAtPrice(market::Side::Sell, 10005) == result);
}

void testDynamicUpdates(market::OrderBook& book) {
    book.addOrder({101, market::Side::Buy, 10000, 50});
    book.addOrder({102, market::Side::Buy, 10005, 30});
    book.addOrder({103, market::Side::Sell, 10020, 40});
    book.addOrder({104, market::Side::Buy, 10005, 20});
    book.addOrder({105, market::Side::Sell, 10015, 60});
    book.addOrder({106, market::Side::Sell, 10015, 10});
    book.addOrder({107, market::Side::Buy, 9990, 100});
    assert(book.bestBid() == 10005);
    assert(book.bestBidQuantity() == 50);
    assert(book.bestAsk() == 10015);
    assert(book.bestAskQuantity() == 70);

    book.executeOrder(102, 10);
    assert(book.bestBid() == 10005);
    assert(book.bestBidQuantity() == 40);
    assert(book.bestAsk() == 10015);
    assert(book.bestAskQuantity() == 70);
    std::vector<int> result{102, 104};
    assert(book.orderIdsAtPrice(market::Side::Buy, 10005) == result);

    book.cancelOrder(102);
    assert(book.bestBid() == 10005);
    assert(book.bestBidQuantity() == 20);
    assert(book.bestAsk() == 10015);
    assert(book.bestAskQuantity() == 70);
    result = {104};
    assert(book.orderIdsAtPrice(market::Side::Buy, 10005) == result);

    book.cancelOrder(104);
    assert(book.bestBid() == 10000);
    assert(book.bestBidQuantity() == 50);
    assert(book.bestAsk() == 10015);
    assert(book.bestAskQuantity() == 70);
    result = {};
    assert(book.orderIdsAtPrice(market::Side::Buy, 10005) == result);

    book.executeOrder(105, 60);
    assert(book.bestBid() == 10000);
    assert(book.bestBidQuantity() == 50);
    assert(book.bestAsk() == 10015);
    assert(book.bestAskQuantity() == 10);
    result = {106};
    assert(book.orderIdsAtPrice(market::Side::Sell, 10015) == result);

    book.cancelOrder(106);
    assert(book.bestBid() == 10000);
    assert(book.bestBidQuantity() == 50);
    assert(book.bestAsk() == 10020);
    assert(book.bestAskQuantity() == 40);
    result = {};
    assert(book.orderIdsAtPrice(market::Side::Sell, 10015) == result);

    book.cancelOrder(101);
    assert(book.bestBid() == 9990);
    assert(book.bestBidQuantity() == 100);
    assert(book.bestAsk() == 10020);
    assert(book.bestAskQuantity() == 40);
    result = {};
    assert(book.orderIdsAtPrice(market::Side::Buy, 10000) == result);

    book.cancelOrder(107);
    assert(book.bestBid() == std::nullopt);
    assert(book.bestBidQuantity() == 0);
    assert(book.bestAsk() == 10020);
    assert(book.bestAskQuantity() == 40);
    result = {};
    assert(book.orderIdsAtPrice(market::Side::Buy, 9990) == result);

    book.cancelOrder(103);
    assert(book.bestBid() == std::nullopt);
    assert(book.bestBidQuantity() == 0);
    assert(book.bestAsk() == std::nullopt);
    assert(book.bestAskQuantity() == 0);
    result = {};
    assert(book.orderIdsAtPrice(market::Side::Sell, 10020) == result);
}

void testOverflow(market::OrderBook& book) {
    book.addOrder({101, market::Side::Buy, 10000, 2000000000});
    book.addOrder({102, market::Side::Buy, 10000, 2000000000});
    assert(book.bestBidQuantity() == 4000000000LL);
}

void testOppositeSides(market::OrderBook& book) {
    book.addOrder({201, market::Side::Buy, 10000, 50});
    book.addOrder({202, market::Side::Sell, 10000, 30});
    assert(book.bestBid() == 10000);
    assert(book.bestAsk() == 10000);
    assert(book.bestBidQuantity() == 50);
    assert(book.bestAskQuantity() == 30);
    std::vector<int> result{201};
    assert(book.orderIdsAtPrice(market::Side::Buy, 10000) == result);
    result = {202};
    assert(book.orderIdsAtPrice(market::Side::Sell, 10000) == result);
}

void testFIFO(market::OrderBook& book) {
    book.addOrder({500, market::Side::Buy, 10000, 10});
    book.addOrder({200, market::Side::Buy, 10000, 20});
    book.addOrder({300, market::Side::Buy, 10000, 30});
    std::vector<int> result{500, 200, 300};
    assert(book.orderIdsAtPrice(market::Side::Buy, 10000) == result);

    book.cancelOrder(200);
    result = {500, 300};
    assert(book.orderIdsAtPrice(market::Side::Buy, 10000) == result);
}

int main() {
    market::OrderBook book{};
    testAddAndFind(book);

    book = {};
    testCancelAndExecute(book);

    book = {};
    testEmptyBook(book);

    book = {};
    testOneSidedBook(book);

    book = {};
    testMarketDepth(book);

    book = {};
    testDynamicUpdates(book);

    book = {};
    testOverflow(book);

    book = {};
    testOppositeSides(book);

    book = {};
    testFIFO(book);
}