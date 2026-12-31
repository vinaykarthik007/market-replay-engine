#pragma once

#include <unordered_set>
#include <span>
#include "orderbook.h"
#include "event.h"

namespace market {
    struct ReplayResult {
        std::size_t processed{};
        std::size_t accepted{};
        std::size_t rejected{};
    };

    class ReplayEngine {
        OrderBook& book_;
        SequenceNumber lastSequence_{};
        std::unordered_set<int> usedIds_;

        public:
            explicit ReplayEngine(OrderBook& book);
            bool apply(const Event& event);
            SequenceNumber lastSequence() const;
            ReplayResult replay(std::span<const Event> events);
    };
}