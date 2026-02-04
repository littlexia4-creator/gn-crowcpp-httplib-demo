#include "http_handler.h"
#include <chrono>

namespace handlers {

crow::response HttpHandler::handleGet() {
    // Increment counter for each request
    uint64_t current_count = counter_.fetch_add(1, std::memory_order_relaxed);
    
    // Get current timestamp
    auto now = std::chrono::system_clock::now();
    auto timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()
    ).count();
    
    // Create JSON response
    crow::json::wvalue response;
    response["timestamp"] = timestamp;
    response["counter"] = current_count;
    response["message"] = "Hello from HTTP endpoint";
    
    return crow::response(200, response);
}

void HttpHandler::registerRoutes(crow::SimpleApp& app) {
    CROW_ROUTE(app, "/")
    ([this]() {
        return this->handleGet();
    });
}

} // namespace handlers