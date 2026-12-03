#pragma once

#include <pqxx/pqxx>
#include <string_view>
#include <memory>

namespace Utils::Postgres {
    using std::unique_ptr;
    using std::string_view;
    using pqxx::connection;

    unique_ptr<connection> create_postgres_connection(
        string_view host,
        long long port,
        string_view dbname, 
        string_view user,
        string_view password,
        int connect_timeout_s
    );
}