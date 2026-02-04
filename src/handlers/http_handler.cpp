#include "http_handler.h"
#include <chrono>

namespace handlers {

crow::response HttpHandler::handleGet() {
    return crow::response(200, "hello world!");
}

void HttpHandler::registerRoutes(crow::SimpleApp& app) {
    CROW_ROUTE(app, "/")
    ([this]() {
        return this->handleGet();
    });
}

} // namespace handlers