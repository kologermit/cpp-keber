#pragma once

#include <utils/HTTPServer/InterfaceHandler.hpp>

namespace TaskTracker::HTTPHandler::Task {

    using nlohmann::json;
    using Utils::HTTPServer::InterfaceHandler;
    using Utils::HTTPServer::HandlerSignature;

    struct GETTaskByUserHandler : InterfaceHandler {
        const HandlerSignature& get_signature() const noexcept override;
        json handle(ptrContext ctx) override;
    };
}