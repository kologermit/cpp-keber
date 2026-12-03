#include <utils/Postgres/postgres.hpp>
#include <utils/Logger/InterfaceLogger.hpp>
#include <fmt/format.h>
#include <unistd.h>

namespace Utils::Postgres {
    using std::make_unique;
    using std::string;
    using pqxx::broken_connection;
    using Utils::Logger::logger;
    
    unique_ptr<connection> create_postgres_connection(
        string_view host,
        long long port,
        string_view dbname, 
        string_view user,
        string_view password,
        int connect_timeout_s
    ) {
        const string conn_str = fmt::format(
            "host={} port={} dbname={} user={} password={} connect_timeout={}",
            host,
            port,
            dbname,
            user,
            password,
            connect_timeout_s
        );
        #ifndef NDEBUG
        logger->debug("POSTGRES::CONN_STR", conn_str, __FILE__, __LINE__);
        #endif
        while (true) {
            try {
                return make_unique<connection>(conn_str.data());
            } catch (const broken_connection& exc) {
                logger->warning("POSTGRES::CONNECTION", fmt::format(
                    "Failed to connect: {}",
                    exc.what()
                ), __FILE__, __LINE__);
                sleep(connect_timeout_s);
            }
        }
    }
}