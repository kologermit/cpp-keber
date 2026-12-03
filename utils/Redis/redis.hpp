#pragma once

#include <sw/redis++/redis++.h>
#include <memory>
#include <string_view>

namespace Utils::Redis {
    using sw::redis::Redis;
    using std::unique_ptr;
    using std::string_view;

    unique_ptr<Redis> create_redis_connection(
        string_view host,
        long long port,
        string_view password,
        int connection_timeout_ms,
        int socket_timeout_ms
    );
}