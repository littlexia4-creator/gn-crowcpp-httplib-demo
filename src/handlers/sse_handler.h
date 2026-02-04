#pragma once

#include <crow.h>
#include <chrono>
#include <thread>
#include <atomic>
#include <memory>
#include <string>

namespace handlers {

/**
 * @brief Server-Sent Events (SSE) endpoint handler module
 * 
 * Implements SSE using chunked transfer encoding to stream continuous events.
 * 
 * NOTE: Crow does not natively support streaming responses well for SSE.
 * This implementation uses Crow's response object with chunked transfer encoding
 * by manually managing the response body and keeping the connection alive.
 * 
 * Alternative approach: For production SSE, consider using httplib.h directly
 * or implementing a custom Crow middleware for proper streaming support.
 */
class SSEHandler {
public:
    SSEHandler() : event_counter_(0) {}

    /**
     * @brief Handle GET /sse requests
     * 
     * Streams SSE events with counter and timestamp.
     * Format: data: {"text":"message"}\n\n
     * 
     * @return SSE stream response
     */
    crow::response handleSSE();

    /**
     * @brief Register SSE routes with the Crow application
     * @param app Reference to the Crow application
     */
    void registerRoutes(crow::SimpleApp& app);

private:
    std::atomic<uint64_t> event_counter_;
};

} // namespace handlers