#pragma once

#include <crow.h>
#include <chrono>
#include <thread>
#include <atomic>
#include <random>
#include <condition_variable>
#include <mutex>

namespace handlers {

/**
 * @brief HTTP Long Polling endpoint handler module
 * 
 * Implements long polling behavior where the server holds the connection
 * open for a period (up to 5 seconds) waiting for data to become available.
 */
class LongPollHandler {
public:
    LongPollHandler() : event_counter_(0) {}

    /**
     * @brief Handle GET /long-poll requests
     * 
     * Simulates waiting for an event with a 5-second timeout.
     * May respond earlier if simulated data becomes available.
     * 
     * @return JSON response with event data or timeout indication
     */
    crow::response handleLongPoll();

    /**
     * @brief Register long polling routes with the Crow application
     * @param app Reference to the Crow application
     */
    void registerRoutes(crow::SimpleApp& app);

private:
    /**
     * @brief Simulate waiting for an event
     * @param timeout_ms Maximum time to wait in milliseconds
     * @return true if data became available, false if timeout occurred
     */
    bool waitForEvent(int timeout_ms);

    std::atomic<uint64_t> event_counter_;
    std::mt19937 rng_{std::random_device{}()};
};

} // namespace handlers