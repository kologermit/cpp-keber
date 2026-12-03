#pragma once

#include <bot/GlobalContext.hpp>
#include <utils/HTTPServer/InterfaceServer.hpp>

namespace Bot::HTTPHandler {
    using std::shared_ptr;
    using Utils::HTTPServer::InterfaceServer;
    void init_server(InterfaceServer& server);
}