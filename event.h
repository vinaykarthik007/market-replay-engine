#pragma once

#include <cstdint>
#include <variant>
#include "order.h"

namespace market {
    struct AddEvent {
        int id{};
        Side side{Side::Buy};
        int price{};
        int quantity{};
    };

    struct CancelEvent {
        int id{};
    };

    struct ExecuteEvent {
        int id{};
        int quantity{};
    };

    using SequenceNumber = std::uint64_t;
    using EventData = std::variant<AddEvent, CancelEvent, ExecuteEvent>;

    struct Event {
        SequenceNumber sequence{};
        EventData data{};
    };
}