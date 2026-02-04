#include "websocket_handler.h"
#include <chrono>
#include <sstream>

namespace handlers {

WebSocketHandler::WebSocketHandler() 
    : heartbeat_counter_(0) {
}

WebSocketHandler::~WebSocketHandler() {
}

void WebSocketHandler::onOpen(crow::websocket::connection& conn) {
    std::lock_guard<std::mutex> lock(connections_mutex_);
    connections_.insert(&conn);
    
    // Log connection
    std::cout << "[WebSocket] New connection established. Total connections: " 
              << connections_.size() << std::endl;
}

void WebSocketHandler::onMessage(crow::websocket::connection& conn, 
                                 const std::string& message, 
                                 bool is_binary) {
    // Echo message back with prefix
    std::string response = "Echo: " + message;
    conn.send_text(response);
    
    std::cout << "[WebSocket] Received message: " << message 
              << " (binary: " << (is_binary ? "true" : "false") << ")" 
              << std::endl;
}

void WebSocketHandler::onClose(crow::websocket::connection& conn, 
                               const std::string& reason, 
                               uint16_t code) {
    std::lock_guard<std::mutex> lock(connections_mutex_);
    connections_.erase(&conn);
    
    // Log disconnection
    std::cout << "[WebSocket] Connection closed. Reason: " << reason 
              << ", Code: " << code 
              << ", Total connections: " << connections_.size() << std::endl;
}

void WebSocketHandler::registerRoutes(crow::SimpleApp& app) {
    CROW_ROUTE(app, "/ws")
    .websocket(&app)
    .onopen([this](crow::websocket::connection& conn) {
        this->onOpen(conn);
    })
    .onmessage([this](crow::websocket::connection& conn, 
                      const std::string& message, 
                      bool is_binary) {
        this->onMessage(conn, message, is_binary);
    })
    .onclose([this](crow::websocket::connection& conn, 
                    const std::string& reason, 
                    uint16_t code) {
        this->onClose(conn, reason, code);
    });
}

} // namespace handlers