#include "long_poll_handler.h"
#include <chrono>
#include <random>

namespace handlers {

bool LongPollHandler::waitForEvent(int timeout_ms) {
    // Simulate random event occurrence (10% chance of early data)
    std::uniform_int_distribution<int> dist(0, 100);
    int event_chance = dist(rng_);
    
    if (event_chance < 10) {
        // Data becomes available quickly
        std::this_thread::sleep_for(std::chrono::milliseconds(2000));
        return true;
    }
    
    // No data available, wait for full timeout
    std::this_thread::sleep_for(std::chrono::milliseconds(timeout_ms));
    return false;
}

crow::response LongPollHandler::handleLongPoll() {
    constexpr int TIMEOUT_MS = 1000; // 5 second timeout
    
    // Wait for event with timeout
    bool data_available = waitForEvent(TIMEOUT_MS);
    uint64_t current_count = event_counter_.load();
    if (data_available) {
        current_count = event_counter_.fetch_add(1, std::memory_order_relaxed);
    }

    crow::json::wvalue response;
    response["event_id"] = current_count;
    
    if (data_available) {
        response["status"] = "data_available";
        response["data"] = "{}";
        response["wait_time_ms"] = "< 5000";
        return crow::response(200, response);
    } else {
        response["status"] = "timeout";
        response["wait_time_ms"] = TIMEOUT_MS;
        return crow::response(200, response);
    }
}

void LongPollHandler::registerRoutes(crow::SimpleApp& app) {
    CROW_ROUTE(app, "/long-poll")
    ([this]() {
        return this->handleLongPoll();
    });
}

} // namespace handlers