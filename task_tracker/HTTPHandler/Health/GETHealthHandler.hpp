#pragma once

#include <utils/HTTPServer/InterfaceHandler.hpp>

namespace TaskTracker::HTTPHandler::Health {

    using nlohmann::json;
    using Utils::HTTPServer::InterfaceHandler;
    using Utils::HTTPServer::HandlerSignature;

    struct GETHealthHandler : InterfaceHandler {
        const HandlerSignature& get_signature() const noexcept override;
        json handle(ptrContext context) override;
    };

}