#pragma once

#include <crow.h>
#include <chrono>
#include <thread>
#include <atomic>

namespace handlers {

/**
 * @brief HTTP endpoint handler module
 * 
 * Provides a simple HTTP GET endpoint that returns a JSON response
 * with a timestamp and counter value.
 */
class HttpHandler {
public:
    HttpHandler() : counter_(0) {}

    /**
     * @brief Handle GET / requests
     * @return JSON response with timestamp and counter
     */
    crow::response handleGet();

    /**
     * @brief Register HTTP routes with the Crow application
     * @param app Reference to the Crow application
     */
    void registerRoutes(crow::SimpleApp& app);

private:
    std::atomic<uint64_t> counter_;
};

} // namespace handlers