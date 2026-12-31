CXX = clang++
CXXFLAGS = -std=c++20 -Wall -Wextra -Wpedantic -Wshadow -g

TARGETS = market testorder testorderbook testevent testreplayengine
OBJS = main.o market.o order.o orderbook.o replayengine.o testorder.o testorderbook.o testevent.o testreplayengine.o

.PHONY: all test clean

all: $(TARGETS)

test: testorder testorderbook testevent testreplayengine
	./testorder
	./testorderbook
	./testevent
	./testreplayengine

market: main.o market.o order.o
	$(CXX) $(CXXFLAGS) $^ -o $@

testorder: testorder.o order.o
	$(CXX) $(CXXFLAGS) $^ -o $@

testorderbook: testorderbook.o orderbook.o order.o
	$(CXX) $(CXXFLAGS) $^ -o $@

testevent: testevent.o
	$(CXX) $(CXXFLAGS) $^ -o $@

testreplayengine: testreplayengine.o replayengine.o orderbook.o order.o
	$(CXX) $(CXXFLAGS) $^ -o $@

orderbook.o: orderbook.cpp orderbook.h order.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

main.o: main.cpp market.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

market.o: market.cpp market.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

order.o: order.cpp order.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

replayengine.o: replayengine.cpp replayengine.h event.h orderbook.h order.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

testorder.o: testorder.cpp order.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

testorderbook.o: testorderbook.cpp orderbook.h order.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

testevent.o: testevent.cpp event.h order.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

testreplayengine.o: testreplayengine.cpp replayengine.h event.h orderbook.h order.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGETS) $(OBJS)