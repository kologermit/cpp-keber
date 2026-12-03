#pragma once

#include <utils/HTTPServer/InterfaceHandler.hpp>

namespace Utils::HTTPServer {
    using std::unique_ptr;
    
    struct NotFoundHandler : InterfaceHandler {
        json handle(shared_ptr<HandlerContext> ctx) override {
            ctx->response.status = 404;
            return "not found";
        }
        
        const HandlerSignature& get_signature() const noexcept override {
            static const HandlerSignature signature{
                .name = "NotFoundHandler",
                .pattern = "*",
                .method = RequestHandlerMethod::NONE,
                .is_auth = false,
            };
            return signature;
        }
    };
}