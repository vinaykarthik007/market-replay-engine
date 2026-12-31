#include <variant>
#include <optional>
#include <stdexcept>
#include "replayengine.h"

namespace market {
    ReplayEngine::ReplayEngine(OrderBook& book) : book_{book} {}

    bool ReplayEngine::apply(const Event& event) {
        bool success = false;

        if (event.sequence <= lastSequence()) {
            return false;
        }

        if (const auto *add = std::get_if<market::AddEvent>(&event.data)) {
            std::optional<market::Order> order;
            try {
                order.emplace(add->id, add->side, add->price, add->quantity);
            }
            catch (const std::invalid_argument&) {
                return false;
            }

            const auto [it, inserted] = usedIds_.insert(add->id);
            if (!inserted) {
                return false;
            }
            
            try {
                success = book_.addOrder(*order);
            }
            catch (...) {
                usedIds_.erase(it);
                throw;
            }
            if (!success) {
                usedIds_.erase(it);
                return false;
            }
        }
        else if (const auto *cancel = std::get_if<market::CancelEvent>(&event.data)) {
            success = book_.cancelOrder(cancel->id);
        }
        else if (const auto *execute = std::get_if<market::ExecuteEvent>(&event.data)) {
            success = book_.executeOrder(execute->id, execute->quantity);
        }

        if (success) {
            lastSequence_ = event.sequence;
        }

        return success;
    }

    SequenceNumber ReplayEngine::lastSequence() const {
        return lastSequence_;
    }

    ReplayResult ReplayEngine::replay(std::span<const Event> events) {
        ReplayResult result{};
        for (const auto& event : events) {
            bool success = apply(event);

            result.processed++;

            if (success) {
                result.accepted++;
            }
            else {
                result.rejected++;
            }
        }

        return result;
    }
}