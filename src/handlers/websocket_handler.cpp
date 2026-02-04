#include "websocket_handler.h"
#include <chrono>
#include <sstream>

namespace handlers {

WebSocketHandler::WebSocketHandler() 
    : running_(false), heartbeat_counter_(0) {
}

WebSocketHandler::~WebSocketHandler() {
    stop();
}

void WebSocketHandler::stop() {
    if (running_) {
        running_ = false;
        if (heartbeat_thread_.joinable()) {
            heartbeat_thread_.join();
        }
    }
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

void WebSocketHandler::heartbeatThread() {
    while (running_) {
        std::this_thread::sleep_for(std::chrono::seconds(5));
        
        if (!running_) break;
        
        // Send heartbeat to all connected clients
        std::lock_guard<std::mutex> lock(connections_mutex_);
        
        if (connections_.empty()) {
            continue;
        }
        
        uint64_t count = heartbeat_counter_.fetch_add(1, std::memory_order_relaxed);
        std::ostringstream oss;
        oss << "Heartbeat #" << count << " - Server time: " 
            << std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::system_clock::now().time_since_epoch()
            ).count();
        
        std::string heartbeat_msg = oss.str();
        
        for (auto* conn : connections_) {
            try {
                conn->send_text(heartbeat_msg);
            } catch (const std::exception& e) {
                std::cerr << "[WebSocket] Error sending heartbeat: " 
                          << e.what() << std::endl;
            }
        }
        
        std::cout << "[WebSocket] Heartbeat sent to " << connections_.size() 
                  << " connection(s)" << std::endl;
    }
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
    
    // Start heartbeat thread
    running_ = true;
    heartbeat_thread_ = std::thread(&WebSocketHandler::heartbeatThread, this);
}

} // namespace handlers