#include "http_handler.h"
#include <chrono>

namespace handlers {

crow::response HttpHandler::handlelongLink() {
    return crow::response(200, "hello world!");
}

crow::response HttpHandler::handleShowLink() {
    crow::response res(200, "hello world!");
    res.set_header("Connection", "close");
    return res;
}

void HttpHandler::registerRoutes(crow::SimpleApp& app) {
    CROW_ROUTE(app, "/")
    ([this]() {
        crow::response res;
        res.redirect("/long-link");
        return res;
    });
    CROW_ROUTE(app, "/long-link")
    ([this]() {
        return this->handlelongLink();
    });
    CROW_ROUTE(app, "/short-link")
    ([this]() {
        return this->handleShowLink();
    });
}

} // namespace handlers