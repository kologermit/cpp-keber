#pragma once

#include <task_tracker/GlobalContext.hpp>
#include <utils/HTTPServer/InterfaceServer.hpp>

namespace TaskTracker::HTTPHandler {
    using Utils::HTTPServer::InterfaceServer;
    void init_server(InterfaceServer& server);
}