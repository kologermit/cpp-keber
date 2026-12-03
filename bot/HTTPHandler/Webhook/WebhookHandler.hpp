#pragma once

#include <utils/HTTPServer/InterfaceHandler.hpp>
namespace Bot::HTTPHandler::Webhook {
    
    using nlohmann::json;
    using Utils::HTTPServer::InterfaceHandler;
    using Utils::HTTPServer::HandlerSignature;

    struct WebhookHandler : InterfaceHandler {
        const HandlerSignature& get_signature() const noexcept override;
        json handle(ptrContext context) override;
    };
}