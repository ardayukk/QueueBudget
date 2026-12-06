#pragma once

// Numeric codes from the LOBSTER message CSV.
enum class EventType : int {
    AddOrder = 1,
    PartialCancellation = 2,
    DeleteOrder = 3,
    VisibleExecution = 4,
    HiddenExecution = 5,
    CrossTrade = 6,
    TradingHalt = 7
};

inline const char* event_type_name(EventType type) {
    switch (type) {
        case EventType::AddOrder:            return "Add order";
        case EventType::PartialCancellation: return "Partial cancellation";
        case EventType::DeleteOrder:         return "Delete order";
        case EventType::VisibleExecution:    return "Visible execution";
        case EventType::HiddenExecution:     return "Hidden execution";
        case EventType::CrossTrade:          return "Cross trade";
        case EventType::TradingHalt:         return "Trading status";
    }
    return "Unknown event type";
}
