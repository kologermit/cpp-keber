#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace Bot::Config {

    using std::string;
    using std::vector;

    struct InterfaceConfig {
        virtual ~InterfaceConfig() = default;

        virtual bool is_help() const noexcept = 0;
        virtual void throw_if_has_exception() const = 0;
        virtual const string& get_help() const noexcept = 0;
        virtual const string& get_telegram_api_url() const noexcept = 0;
        virtual const string& get_bot_token() const noexcept = 0;
        virtual const vector<long long>& get_bot_admins() const noexcept = 0;
        virtual const string& get_webhook_url() const noexcept = 0;
        virtual const string& get_webhook_path() const noexcept = 0;
        virtual const string& get_listen_ip() const noexcept = 0;
        virtual long long get_listen_port() const noexcept = 0;
        virtual const string& get_auth_key() const noexcept = 0;
        virtual const string& get_proxy_host() const noexcept = 0;
        virtual long long get_proxy_port() const noexcept = 0;
        virtual const string& get_db_host() const noexcept = 0;
        virtual long long get_db_port() const noexcept = 0;
        virtual const string& get_db_name() const noexcept = 0;
        virtual const string& get_db_user() const noexcept = 0;
        virtual const string& get_db_password() const noexcept = 0;
        virtual const string& get_redis_host() const noexcept = 0;
        virtual long long get_redis_port() const noexcept = 0;
        virtual const string& get_redis_password() const noexcept = 0;
        virtual const string& get_downloader_queue_name() const noexcept = 0;
        virtual const string& get_youtube_api_url() const noexcept = 0;
        virtual const string& get_task_tracker_url() const noexcept = 0;
        virtual const string& get_tmp_path() const noexcept = 0;
        virtual const string& get_logs_path() const noexcept = 0;
        virtual const string& get_shared_path() const noexcept = 0;
        virtual const string& get_file_buffer_path() const noexcept = 0;

    };
}