#include <memory>
#include <csignal>
#include <iostream>
#include <pqxx/pqxx>
#include <utils/Logger/Logger.hpp>
#include <utils/HTTPServer/Server.hpp>
#include <utils/Postgres/postgres.hpp>
#include <utils/BotApi/BotApi.hpp>
#include <task_tracker/Config/Config.hpp>
#include <task_tracker/GlobalContext.hpp>
#include <task_tracker/HTTPHandler/init.hpp>
#include <task_tracker/Entity/Task/TaskRepository.hpp>

std::unique_ptr<Utils::HTTPServer::Server::InterfaceServer> server;

std::unique_ptr<pqxx::connection> db;

namespace Utils::Logger {
    std::unique_ptr<InterfaceLogger> logger;
}

void signal_handler(const int signal) {
    using Utils::Logger::logger;
    logger->info("SIGNAL", std::to_string(signal), __FILE__, __LINE__);
    logger->info("SIGNAL", "STOPPING server", __FILE__, __LINE__);
    server->stop();
    logger->info("SIGNAL", "CLOSE postgres connection", __FILE__, __LINE__);
    db->close();
}

std::unique_ptr<TaskTracker::GlobalContext> global_ctx;

int main(int argc, const char* argv[]) {
    using std::unique_ptr;
    using std::make_unique;
    using std::to_string;
    using std::runtime_error;
    using std::nullopt;
    using std::cout;
    using std::endl;
    using pqxx::connection;
    using Utils::Logger::logger;
    using Utils::Logger::Logger;
    using Utils::Logger::InterfaceLogger;
    using Utils::HTTPServer::InterfaceServer;
    using Utils::HTTPServer::Server;
    using Utils::Postgres::create_postgres_connection;
    using Utils::BotApi::BotApi;
    using Utils::BotApi::InterfaceBotApi;
    using TaskTracker::Config::InterfaceConfig;
    using TaskTracker::Config::Config;
    using TaskTracker::GlobalContext;
    using TaskTracker::DBContext;
    using TaskTracker::HTTPHandler::init_server;
    using TaskTracker::Entity::Task::TaskRepository;

    unique_ptr<InterfaceConfig> config = make_unique<Config>(argc, argv);
    if (config->is_help()) {
        cout << config->get_help() << endl;
        return 0;
    }
    config->throw_if_has_exception();

    logger = make_unique<Logger>(config->get_logs_path());
    db = create_postgres_connection(
        config->get_db_host(),
        config->get_db_port(),
        config->get_db_name(),
        config->get_db_user(),
        config->get_db_password(),
        3
    );

    server = make_unique<Server>(
        config->get_listen_ip(),
        static_cast<int>(config->get_listen_port()),
        config->get_auth_key()
    );

    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    init_server(*server);

    unique_ptr<InterfaceBotApi> bot_api = 
        make_unique<BotApi>(
            config->get_bot_url(), 
            config->get_auth_key()
    );

    global_ctx = make_unique<GlobalContext>(
        GlobalContext{
            .config = std::move(config),
            .db = make_unique<DBContext>(DBContext{
                .task = make_unique<TaskRepository>(*db)
            }),
            .bot_api = std::move(bot_api),
        }
    );

    try {
        global_ctx->bot_api->post_message(
            nullopt,
            "START TASK TRACKER"
        );
    } catch (const runtime_error& exc) {
        logger->warning(
            "SEND_START_MESSAGE",
            exc.what(),
            __FILE__, __LINE__
        );
    }
    server->run();

    return 0;
}
