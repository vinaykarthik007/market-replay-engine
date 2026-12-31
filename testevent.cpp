#include <vector>
#include <cassert>
#include <variant>
#include "event.h"

int main() {
    market::Event event1 = {1, market::AddEvent{101, market::Side::Buy, 10000, 50}};
    market::Event event2 = {2, market::AddEvent{102, market::Side::Sell, 10025, 30}};
    market::Event event3 = {3, market::AddEvent{103, market::Side::Buy, 10010, 20}};
    market::Event event4 = {4, market::ExecuteEvent{101, 15}};
    market::Event event5 = {5, market::CancelEvent{102}};
    market::Event event6 = {6, market::ExecuteEvent{103, 20}};
    std::vector<market::Event> events = {event1, event2, event3, event4, event5, event6};

    assert(events.size() == 6);

    for (std::size_t i{0}; i < events.size(); ++i) {
        const auto& event = events.at(i);
        assert(event.sequence == i+1);

        if (i+1 >= 1 && i+1 <= 3) {
            assert(std::holds_alternative<market::AddEvent>(event.data));

            if (i+1 == 1) {
                const auto& result = std::get<market::AddEvent>(event.data);
                assert(result.id == 101);
                assert(result.side == market::Side::Buy);
                assert(result.price == 10000);
                assert(result.quantity == 50);
            }

            if (i+1 == 2) {
                assert(std::get_if<market::ExecuteEvent>(&event.data) == nullptr);
            }
        }
        else if (i+1 == 4 || i+1 == 6) {
            assert(std::holds_alternative<market::ExecuteEvent>(event.data));

            if (i+1 == 4) {
                const auto& result = std::get<market::ExecuteEvent>(event.data);
                assert(result.quantity == 15);
            }

            if (i+1 == 6) {
                bool exception = false;
                try {
                    std::get<market::AddEvent>(event.data);
                }
                catch (const std::bad_variant_access&) {
                    exception = true;
                }
                assert(exception);
            }
        }
        else if (i+1 == 5) {
            assert(std::holds_alternative<market::CancelEvent>(event.data));
            const auto& result = std::get<market::CancelEvent>(event.data);
            assert(result.id == 102);
        }
    }


}