#include "long_poll_handler.h"
#include <chrono>
#include <random>

namespace handlers {

bool LongPollHandler::waitForEvent(int timeout_ms) {
    // Simulate random event occurrence (30% chance of early data)
    std::uniform_int_distribution<int> dist(0, 100);
    int event_chance = dist(rng_);
    
    if (event_chance < 30) {
        // Data becomes available quickly
        std::this_thread::sleep_for(std::chrono::milliseconds(
            std::uniform_int_distribution<int>(100, 2000)(rng_)
        ));
        return true;
    }
    
    // No data available, wait for full timeout
    std::this_thread::sleep_for(std::chrono::milliseconds(timeout_ms));
    return false;
}

crow::response LongPollHandler::handleLongPoll() {
    const int TIMEOUT_MS = 5000; // 5 second timeout
    
    // Wait for event with timeout
    bool data_available = waitForEvent(TIMEOUT_MS);
    
    uint64_t current_count = event_counter_.fetch_add(1, std::memory_order_relaxed);
    auto now = std::chrono::system_clock::now();
    auto timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()
    ).count();
    
    crow::json::wvalue response;
    response["timestamp"] = timestamp;
    response["event_id"] = current_count;
    
    if (data_available) {
        response["status"] = "data_available";
        response["data"] = "Simulated event data received";
        response["wait_time_ms"] = "< 5000";
        return crow::response(200, response);
    } else {
        response["status"] = "timeout";
        response["data"] = "";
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