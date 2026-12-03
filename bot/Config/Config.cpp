#include <fmt/format.h>
#include <utils/Config/ConfigParser.hpp>
#include <bot/Config/Config.hpp>
#include <vector>
#include <memory>

#ifndef NDEBUG
#include <iostream>
#endif

namespace Bot::Config {
    using std::make_shared;
    using std::invalid_argument;
    using std::vector;
    using Utils::Config::parse_config;
    using Utils::Config::Argument;
    using Utils::Config::get_help_by_vector_arguments;

    #ifndef NDEBUG
    using std::cout;
    using std::endl;
    #endif

    Config::Config(const int argc, const char *argv[]) {
        _arguments = vector<Argument>{
            Argument{
                .name = "TELEGRAM_API_URL",
                .default_value = "https://api.telegram.org",
                .string_value = &_telegram_api_url,
            },
            Argument{
                .name = "BOT_TOKEN",
                .is_required = true,
                .string_value = &_bot_token,
            },
            Argument{
                .name = "BOT_ADMINS",
                .default_value = "[]",
                .is_required = true,
                .vector_long_long_value = & _bot_admins,
            },
            Argument{
                .name = "WEBHOOK_URL",
                .is_required = true,
                .string_value = &_webhook_url,
            },
            Argument{
                .name = "WEBHOOK_PATH",
                .default_value = "/webhook",
                .string_value = &_webhook_path,
            },
            Argument{
                .name = "LISTEN_IP",
                .default_value = "0.0.0.0",
                .string_value = &_listen_ip,
            },
            Argument{
                .name = "LISTEN_PORT",
                .default_value = "8080",
                .long_long_value = &_listen_port,
            },
            Argument{
                .name = "AUTH_KEY",
                .default_value = "qwerty",
                .string_value = &_auth_key,
            },
            Argument{
                .name = "PROXY_HOST",
                .default_value = "",
                .string_value = &_proxy_host,
            },
            Argument{
                .name = "PROXY_PORT",
                .default_value = "-1",
                .long_long_value = &_proxy_port,
            },
            Argument{
                .name = "DB_HOST",
                .default_value = "localhost",
                .string_value = &_db_host,
            },
            Argument{
                .name = "DB_PORT",
                .default_value = "5432",
                .long_long_value = &_db_port,
            },
            Argument{
                .name = "DB_NAME",
                .default_value = "bot",
                .string_value = &_db_name,
            },
            Argument{
                .name = "DB_USER",
                .default_value = "bot",
                .string_value = &_db_user,
            },
            Argument{
                .name = "DB_PASSWORD",
                .default_value = "qwerty",
                .string_value = &_db_password,
            },
            Argument{
                .name = "REDIS_HOST",
                .default_value = "localhost",
                .string_value = &_redis_host,
            },
            Argument{
                .name = "REDIS_PORT",
                .default_value = "6379",
                .long_long_value = &_redis_port,
            },
            Argument{
                .name = "REDIS_PASSWORD",
                .default_value = "qwerty",
                .string_value = &_redis_password,
            },
            Argument{
                .name = "DOWNLOADER_QUEUE_NAME",
                .default_value = "downloader",
                .string_value = &_downloader_queue_name,
            },
            Argument{
                .name = "YOUTUBE_API_URL",
                .default_value = "http://localhost:8081",
                .string_value = &_youtube_api_url,
            },
            Argument{
                .name = "TASK_TRACKER_URL",
                .default_value = "http://localhost:8082",
                .string_value = &_task_tracker_url,
            },
            Argument{
                .name = "TMP_PATH",
                .default_value = "./tmp",
                .string_value = &_tmp_path,
            },
            Argument{
                .name = "LOGS_PATH",
                .default_value = "./logs",
                .string_value = &_logs_path,
            },
            Argument{
                .name = "SHARED_PATH",
                .default_value = "./shared",
                .string_value = &_shared_path,
            },
            Argument{
                .name = "FILE_BUFFER_PATH",
                .default_value = "./file_buffer",
                .string_value = &_file_buffer_path,
            },
        };
        auto result = parse_config(argc, argv, _arguments);
        _exception = result.first;
        _is_help = result.second;

        if (_bot_admins.empty() && _exception != nullptr) {
            _exception = make_shared<invalid_argument>("BOT_ADMINS array is empty!");
        }
        _help = get_help_by_vector_arguments("cpp-keber-bot", _arguments);
    }
    
    void Config::throw_if_has_exception() const {
        if (_exception != nullptr) {
            throw *_exception;
        }
    }

    bool Config::is_help() const noexcept {
        return _is_help;
    }

    const string& Config::get_help() const noexcept {
        return _help;
    }

    const string& Config::get_telegram_api_url() const noexcept {
        return _telegram_api_url;
    }

    const string& Config::get_bot_token() const noexcept {
        return _bot_token;
    }

    const vector<long long>& Config::get_bot_admins() const noexcept {
        return _bot_admins;
    }

    const string& Config::get_webhook_url() const noexcept {
        return _webhook_url;
    }

    const string& Config::get_webhook_path() const noexcept {
        return _webhook_path;
    }

    const string& Config::get_listen_ip() const noexcept {
        return _listen_ip;
    }

    long long Config::get_listen_port() const noexcept {
        return _listen_port;
    }
    
    const string& Config::get_proxy_host() const noexcept {
        return _proxy_host;
    }

    long long Config::get_proxy_port() const noexcept {
        return _proxy_port;
    }

    const string& Config::get_auth_key() const noexcept {
        return _auth_key;
    }

    const string& Config::get_db_host() const noexcept {
        return _db_host;
    }

    long long Config::get_db_port() const noexcept {
        return _db_port;
    }

    const string& Config::get_db_name() const noexcept {
        return _db_name;
    }

    const string& Config::get_db_user() const noexcept {
        return _db_user;
    }

    const string& Config::get_db_password() const noexcept {
        return _db_password;
    }

    const string& Config::get_redis_host() const noexcept {
        return _redis_host;
    }

    long long Config::get_redis_port() const noexcept {
        return _redis_port;
    }

    const string& Config::get_redis_password() const noexcept {
        return _redis_password;
    }

    const string& Config::get_downloader_queue_name() const noexcept {
        return _downloader_queue_name;
    }

    const string& Config::get_youtube_api_url() const noexcept {
        return _youtube_api_url;
    }

    const string& Config::get_task_tracker_url() const noexcept {
        return _task_tracker_url;
    }

    const string& Config::get_tmp_path() const noexcept {
        return _tmp_path;
    }

    const string& Config::get_logs_path() const noexcept {
        return _logs_path;
    }

    const string& Config::get_shared_path() const noexcept {
        return _shared_path;
    }

    const string& Config::get_file_buffer_path() const noexcept {
        return _file_buffer_path;
    }
}
