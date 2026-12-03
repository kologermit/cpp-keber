#pragma once

#include <utils/HTTPServer/InterfaceHandler.hpp>

namespace Bot::HTTPHandler::Message {
    using nlohmann::json;
    using Utils::HTTPServer::InterfaceHandler;
    using Utils::HTTPServer::HandlerSignature;

    struct PATCHMessageHandler : InterfaceHandler {
        const HandlerSignature& get_signature() const noexcept override;
        json handle(ptrContext context) override;
    };
}