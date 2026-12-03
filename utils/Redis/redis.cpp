#include <utils/Redis/redis.hpp>
#include <utils/Logger/InterfaceLogger.hpp>
#include <fmt/format.h>

#include <limits>
#include <stdexcept>
#include <thread>

namespace Utils::Redis {
    using Utils::Logger::logger;
    using std::chrono::milliseconds;
    using sw::redis::ConnectionOptions;
    using sw::redis::Error;
    using sw::redis::ReplyError;
    using std::make_unique;
    using std::string;

    unique_ptr<Redis> create_redis_connection(
        string_view host,
        long long port,
        string_view password,
        int connect_timeout_ms,
        int socket_timeout_ms
    ) {
        ConnectionOptions options;
        options.host = string(host);
        options.port = static_cast<int>(port);
        options.password = string(password);
        options.connect_timeout = milliseconds(connect_timeout_ms);
        options.socket_timeout = milliseconds(socket_timeout_ms);
        options.keep_alive = true;

        #ifndef NDEBUG
        logger->debug("REDIS::CONN_STR", fmt::format(
            "host={} port={} password={} connect_timeout={} socket_timeout={}",
            host,
            port,
            password,
            connect_timeout_ms,
            socket_timeout_ms
        ), __FILE__, __LINE__);
        #endif

        while (true) {
            try {
                auto connection = make_unique<Redis>(options);
                return connection;
            } catch (const Error& exc) {
                logger->warning("REDIS_CONNECTION", fmt::format(
                    "Failed to connect to {}:{}: {}. Retrying in {}ms",
                    host,
                    port,
                    exc.what(),
                    connect_timeout_ms
                ), __FILE__, __LINE__);
                std::this_thread::sleep_for(milliseconds(connect_timeout_ms));
            }
        }
    }
}
