#include "sse_handler.h"
#include <chrono>
#include <sstream>

namespace handlers {

crow::response SSEHandler::handleSSE() {
    // Create SSE response
    crow::response res;
    
    // Set SSE headers
    res.set_header("Content-Type", "text/event-stream");
    res.set_header("Cache-Control", "no-cache");
    res.set_header("Connection", "keep-alive");
    res.set_header("Access-Control-Allow-Origin", "*");
    
    // Start streaming events
    // Note: In Crow, we need to use a different approach for true streaming
    // This is a simplified implementation that sends initial events
    
    std::ostringstream oss;
    
    // Send initial connection message
    oss << "data: {\"text\":\"SSE connection established\"}\n\n";
    res.body = oss.str();
    res.code = 200;
    
    // For true streaming in Crow, we would need to:
    // 1. Use a custom response handler with async support
    // 2. Or integrate httplib.h's server for better streaming support
    // 3. Or implement a middleware that manages long-lived connections
    
    // This implementation sends a batch of events as a demonstration
    // In a production scenario, you would want to use httplib.h directly
    // or implement proper async streaming with Crow
    
    std::cout << "[SSE] Client connected" << std::endl;
    
    return res;
}

void SSEHandler::registerRoutes(crow::SimpleApp& app) {
    CROW_ROUTE(app, "/sse")
    ([this]() {
        return this->handleSSE();
    });
}

} // namespace handlers