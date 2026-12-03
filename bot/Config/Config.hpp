#pragma once

#include <bot/Config/InterfaceConfig.hpp>
#include <utils/Config/ConfigParser.hpp>
#include <memory>
#include <stdexcept>
#include <vector>

namespace Bot::Config {

    using std::shared_ptr;
    using std::invalid_argument;
    using Utils::Config::Argument;

    struct Config final : InterfaceConfig {

        bool is_help() const noexcept override;
        void throw_if_has_exception() const override;
        const string& get_help() const noexcept override;
        const string& get_telegram_api_url() const noexcept override;
        const string& get_bot_token() const noexcept override;
        const vector<long long>& get_bot_admins() const noexcept override;
        const string& get_webhook_url() const noexcept override;
        const string& get_webhook_path() const noexcept override;
        const string& get_listen_ip() const noexcept override;
        long long get_listen_port() const noexcept override;
        const string& get_auth_key() const noexcept override;
        const string& get_proxy_host() const noexcept override;
        long long get_proxy_port() const noexcept override;
        const string& get_db_host() const noexcept override;
        long long get_db_port() const noexcept override;
        const string& get_db_name() const noexcept override;
        const string& get_db_user() const noexcept override;
        const string& get_db_password() const noexcept override;
        const string& get_redis_host() const noexcept override;
        long long get_redis_port() const noexcept override;
        const string& get_redis_password() const noexcept override;
        const string& get_downloader_queue_name() const noexcept override;
        const string& get_youtube_api_url() const noexcept override;
        const string& get_task_tracker_url() const noexcept override;
        const string& get_tmp_path() const noexcept override;
        const string& get_logs_path() const noexcept override;
        const string& get_shared_path() const noexcept override;
        const string& get_file_buffer_path() const noexcept override;

        Config(const int argc, const char* argv[]);

        private:

        vector<Argument> _arguments;
        string _help;
        bool _is_help = false;
        shared_ptr<invalid_argument> _exception = nullptr;
        string _telegram_api_url;
        string _bot_token;
        vector<long long> _bot_admins;
        string _webhook_url;
        string _webhook_path;
        string _listen_ip;
        long long _listen_port;
        string _auth_key;
        string _proxy_host;
        long long _proxy_port;
        string _db_host;
        long long _db_port;
        string _db_name;
        string _db_user;
        string _db_password;
        string _redis_host;
        long long _redis_port;
        string _redis_password;
        string _downloader_queue_name;
        string _youtube_api_url;
        string _task_tracker_url;
        string _tmp_path;
        string _logs_path;
        string _shared_path;
        string _file_buffer_path;

    };

}