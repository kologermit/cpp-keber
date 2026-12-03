#include <memory>
#include <csignal>
#include <pqxx/pqxx>
#include <iostream>
#include <utils/Random/Random.hpp>
#include <utils/Logger/Logger.hpp>
#include <utils/TGBotApi/Bot/Bot.hpp>
#include <utils/YouTubeApi/YouTubeApi.hpp>
#include <utils/TaskTrackerApi/TaskTrackerApi.hpp>
#include <utils/HTTPServer/Server.hpp>
#include <utils/Postgres/postgres.hpp>
#include <utils/Redis/redis.hpp>
#include <bot/Config/Config.hpp>
#include <bot/GlobalContext.hpp>
#include <bot/HTTPHandler/Init.hpp>
#include <bot/Entity/Access/AccessRepository.hpp>
#include <bot/Entity/Callback/CallbackRepository.hpp>
#include <bot/Entity/Chat/ChatRepository.hpp>
#include <bot/Entity/Message/MessageRepository.hpp>
#include <bot/Entity/User/UserRepository.hpp>
#include <bot/Entity/YouTubeAudioSetting/YouTubeAudioSettingRepository.hpp>
#include <bot/MessageThread/MessageThread.hpp>

std::unique_ptr<Utils::HTTPServer::InterfaceServer> server;

std::unique_ptr<Bot::MessageThread::InterfaceMessageThread> message_queue_thread;
std::unique_ptr<pqxx::connection> db;
std::unique_ptr<sw::redis::Redis> redis;
namespace Utils::Logger {
    unique_ptr<InterfaceLogger> logger;
}

void graceful_shutdown_by_signal(const int signal) {
    using std::to_string;
    using Utils::Logger::logger;
    logger->info("SIGNAL", to_string(signal), __FILE__, __LINE__);
    logger->info("SIGNAL", "STOPPING message thread", __FILE__, __LINE__);
    message_queue_thread->stop();
    logger->info("SIGNAL", "STOPPING server", __FILE__, __LINE__);
    server->stop();
    logger->info("SIGNAL", "STOPPING postgres connection", __FILE__, __LINE__);
    db->close();
    logger->info("SIGNAL", "STOPPING redis connection", __FILE__, __LINE__);
    global_ctx->redis.reset();
    logger->info("SIGNAL", "FULLY STOPPED", __FILE__, __LINE__);
}

std::unique_ptr<Bot::GlobalContext> global_ctx;

int main(int argc, const char* argv[]) {
    using std::map;
    using std::shared_ptr;
    using std::unique_ptr;
    using std::make_shared;
    using std::make_unique;
    using std::to_string;
    using std::cout;
    using std::endl;
    using std::jthread;
    using std::queue;
    using std::pair;
    using std::mutex;
    using std::condition_variable;
    using pqxx::connection;
    using Utils::Random::init_random;
    using Utils::Logger::logger;
    using Utils::Logger::Logger;
    using Utils::Logger::InterfaceLogger;
    using TGBot = Utils::TGBotApi::Bot::Bot;
    using Utils::TGBotApi::Types::ptrMessage;
    using Utils::YouTubeApi::YouTubeApi;
    using Utils::TaskTrackerApi::TaskTrackerApi;
    using Utils::HTTPServer::Server;
    using Utils::Postgres::create_postgres_connection;
    using Utils::Redis::create_redis_connection;
    using Bot::Config::InterfaceConfig;
    using Bot::Config::Config;
    using Bot::MinimalTask;
    using Bot::GlobalContext;
    using Bot::WorkerTask;
    using Bot::DBContext;
    using Bot::ApiContext;
    using Bot::HTTPHandler::init_server;
    using Bot::Entity::Access::AccessRepository;
    using Bot::Entity::Callback::CallbackRepository;
    using Bot::Entity::Chat::ChatRepository;
    using Bot::Entity::Message::MessageRepository;
    using Bot::Entity::User::UserRepository;
    using Bot::Entity::YouTubeAudioSetting::YouTubeAudioSettingRepository;
    using Bot::MessageThread::MessageThread;

    init_random();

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
    auto redis = create_redis_connection(
        config->get_redis_host(),
        config->get_redis_port(),
        config->get_redis_password(),
        3000,
        3000
    );
    auto bot = make_unique<TGBot>(
        config->get_bot_token(), 
        config->get_telegram_api_url(),
        config->get_proxy_host(),
        config->get_proxy_port()
    );

    auto db_ctx = make_unique<DBContext>(DBContext{
        .access = make_unique<AccessRepository>(*db),
        .callback = make_unique<CallbackRepository>(*db),
        .chat = make_unique<ChatRepository>(*db),
        .message = make_unique<MessageRepository>(*db),
        .user = make_unique<UserRepository>(*db),
        .youtube_audio_setting = make_unique<YouTubeAudioSettingRepository>(*db),
    });

    auto api_ctx = make_unique<ApiContext>(ApiContext{
        .task_tracker = make_unique<TaskTrackerApi>(config->get_task_tracker_url(), config->get_auth_key()),
        .youtube = make_unique<YouTubeApi>(config->get_youtube_api_url()),
    });

    auto bot_user = db_ctx->user->get_by_telegram_user(bot->get_user());

    server = make_unique<Server>(
        config->get_listen_ip(),
        static_cast<int>(config->get_listen_port()),
        config->get_auth_key()
    );

    if (!bot->set_webhook(config->get_webhook_url())) {
        logger->error("WEBHOOK", "Failed to set webhook", __FILE__, __LINE__ );
        return 1;
    };
    bot->send_message({
        .chat_id = config->get_bot_admins()[0],
        .text = "START BOT"
    });

    global_ctx = make_unique<GlobalContext>(
        GlobalContext{
            .task_tracker_cache = make_unique<map<long long, MinimalTask> >(),
            .message_queue = make_unique<queue<unique_ptr<WorkerTask> > >(),
            .message_queue_mutex = make_unique<mutex>(),
            .message_queue_cv = make_unique<condition_variable>(),
            .config = std::move(config),
            .bot = std::move(bot),
            .db = std::move(db_ctx),
            .api = std::move(api_ctx),
            .redis = std::move(redis),
            .bot_user = std::move(bot_user),
        }
    );

    message_queue_thread = make_unique<MessageThread>();

    signal(SIGINT, graceful_shutdown_by_signal);
    signal(SIGTERM, graceful_shutdown_by_signal);
    
    init_server(*server);

    message_queue_thread->run();
    server->run();

    return 0;
}
