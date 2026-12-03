#pragma once

#include <utils/HTTPServer/InterfaceHandler.hpp>

namespace Bot::HTTPHandler::Message {
    
    using nlohmann::json;
    using Utils::HTTPServer::InterfaceHandler;
    using Utils::HTTPServer::HandlerSignature;

    constexpr const char* IS_ADMIN_KEY = "is_admin";

    struct POSTMessageHandler : InterfaceHandler {
        const HandlerSignature& get_signature() const noexcept override;
        json handle(ptrContext context) override;
    };
}