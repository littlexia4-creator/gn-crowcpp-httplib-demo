#pragma once

#include <crow.h>
#include <chrono>
#include <thread>
#include <atomic>
#include <memory>
#include <string>
#include <set>

namespace handlers {

/**
 * @brief WebSocket endpoint handler module
 * 
 * Implements WebSocket communication with:
 * - Connection logging
 * - Message echoing with prefix
 * - Periodic heartbeat messages every 5 seconds
 */
class WebSocketHandler {
public:
    WebSocketHandler();
    ~WebSocketHandler();

    /**
     * @brief Register WebSocket routes with the Crow application
     * @param app Reference to the Crow application
     */
    void registerRoutes(crow::SimpleApp& app);

    /**
     * @brief Stop the heartbeat thread
     */
    void stop();

private:
    /**
     * @brief Handle new WebSocket connection
     * @param conn WebSocket connection object
     */
    void onOpen(crow::websocket::connection& conn);

    /**
     * @brief Handle incoming WebSocket messages
     * @param conn WebSocket connection object
     * @param message Received message string
     * @param is_binary Whether the message is binary
     */
    void onMessage(crow::websocket::connection& conn, 
                   const std::string& message, 
                   bool is_binary);

    /**
     * @brief Handle WebSocket connection close
     * @param conn WebSocket connection object
     * @param reason Close reason string
     * @param code Close code
     */
    void onClose(crow::websocket::connection& conn, 
                 const std::string& reason, 
                 uint16_t code);

    /**
     * @brief Heartbeat thread function
     * Sends heartbeat messages to all connected clients every 5 seconds
     */
    void heartbeatThread();

    std::set<crow::websocket::connection*> connections_;
    std::mutex connections_mutex_;
    std::atomic<bool> running_;
    std::thread heartbeat_thread_;
    std::atomic<uint64_t> heartbeat_counter_;
};

} // namespace handlers