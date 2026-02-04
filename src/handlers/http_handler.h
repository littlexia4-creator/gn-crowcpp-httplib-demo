#pragma once

#include <crow.h>
#include <chrono>
#include <thread>
#include <atomic>

namespace handlers {

/**
 * @brief HTTP endpoint handler module
 * 
 */
class HttpHandler {
public:
    /**
     * @brief Handle GET / requests
     * @return JSON response with timestamp and counter
     */
    crow::response handlelongLink();
    crow::response handleShowLink();

    /**
     * @brief Register HTTP routes with the Crow application
     * @param app Reference to the Crow application
     */
    void registerRoutes(crow::SimpleApp& app);

private:
};

} // namespace handlers