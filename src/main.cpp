#include "crow.h"
#include "handlers/http_handler.h"
#include "handlers/long_poll_handler.h"
#include "handlers/websocket_handler.h"
#include "handlers/sse_handler.h"
#include <iostream>
#include <csignal>
#include <memory>

// Global pointer to WebSocket handler for cleanup on signal
std::unique_ptr<handlers::WebSocketHandler> g_ws_handler;
crow::SimpleApp* g_app = nullptr;

// Signal handler for graceful shutdown
void signalHandler(int signal) {
    std::cout << "\n[Server] Received signal " << signal 
              << ", shutting down gracefully..." << std::endl;
    
    // Stop WebSocket heartbeat thread
    if (g_ws_handler) {
        g_ws_handler->stop();
    }
    
    // Stop the Crow app
    if (g_app) {
        g_app->stop();
    }
    
    exit(0);
}

int main() {
    // Set up signal handlers for graceful shutdown
    std::signal(SIGINT, signalHandler);
    std::signal(SIGTERM, signalHandler);

    std::cout << "========================================" << std::endl;
    std::cout << "  HTTP/WebSocket Demo Server Starting..." << std::endl;
    std::cout << "========================================" << std::endl;

    // Create Crow application
    auto app = std::make_unique<crow::SimpleApp>();
    g_app = app.get();
    
    // Keep app alive for the duration of main
    crow::SimpleApp* app_ptr = app.get();

    // Create and register handlers
    auto http_handler = std::make_unique<handlers::HttpHandler>();
    auto long_poll_handler = std::make_unique<handlers::LongPollHandler>();
    auto ws_handler = std::make_unique<handlers::WebSocketHandler>();
    auto sse_handler = std::make_unique<handlers::SSEHandler>();

    // Store global pointer for cleanup
    g_ws_handler = std::move(ws_handler);

    // Register all routes
    http_handler->registerRoutes(*app_ptr);
    long_poll_handler->registerRoutes(*app_ptr);
    g_ws_handler->registerRoutes(*app_ptr);
    sse_handler->registerRoutes(*app_ptr);

    // Configure server
    const int port = 18080;
    const std::string bind_address = "0.0.0.0";

    // Print server information
    std::cout << "\n[Server] Available endpoints:" << std::endl;
    std::cout << "  - HTTP GET        : http://" << bind_address << ":" << port << "/" << std::endl;
    std::cout << "  - Long Polling    : http://" << bind_address << ":" << port << "/long-poll" << std::endl;
    std::cout << "  - WebSocket       : ws://" << bind_address << ":" << port << "/ws" << std::endl;
    std::cout << "  - SSE             : http://" << bind_address << ":" << port << "/sse" << std::endl;
    std::cout << "Press Ctrl+C to stop the server\n" << std::endl;

    // Run the server (blocking call)
    app_ptr->bindaddr(bind_address).port(port).multithreaded().run();

    // Cleanup
    if (g_ws_handler) {
        g_ws_handler->stop();
    }

    std::cout << "[Server] Shutdown complete." << std::endl;
    return 0;
}