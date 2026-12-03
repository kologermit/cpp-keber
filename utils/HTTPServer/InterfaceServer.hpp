#pragma once

#include <utils/HTTPServer/InterfaceHandler.hpp>
#include <vector>
#include <memory>

namespace Utils::HTTPServer {
    using std::shared_ptr;
    using std::vector;
    using Utils::HTTPServer::InterfaceHandler;

    struct InterfaceServer {
        virtual ~InterfaceServer() = default;

        using ptrIHandler = shared_ptr<InterfaceHandler>;
        virtual void add_handler(ptrIHandler handler) noexcept = 0;
        virtual void add_handlers(const vector<ptrIHandler>& handlers) noexcept = 0;
        virtual void run() = 0;
        virtual void stop() = 0;
    };
}