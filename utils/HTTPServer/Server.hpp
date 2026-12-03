#pragma once

#include <utils/HTTPServer/InterfaceServer.hpp>
#include <httplib.h>
#include <string_view>

namespace Utils::HTTPServer {
    using std::string_view;

    struct Server : InterfaceServer {
        Server(string_view ip, int port, string_view auth_key);

        void add_handler(ptrIHandler handler) noexcept override;
        void add_handlers(const vector<ptrIHandler>& handlers) noexcept override;
        void run() override;
        void stop() override;

        private:
        vector<ptrIHandler> _handlers;
        const string _ip;
        const int _port;
        const string _auth_key;
        httplib::Server _server;
    };
}