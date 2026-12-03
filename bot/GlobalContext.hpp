#pragma once

#include <bot/Entity/Access/InterfaceAccessRepository.hpp>
#include <bot/Entity/Callback/InterfaceCallbackRepository.hpp>
#include <bot/Entity/Chat/InterfaceChatRepository.hpp>
#include <bot/Entity/Message/InterfaceMessageRepository.hpp>
#include <bot/Entity/User/InterfaceUserRepository.hpp>
#include <bot/Entity/YouTubeAudioSetting/InterfaceYouTubeAudioSettingRepository.hpp>
#include <bot/Config/InterfaceConfig.hpp>
#include <bot/MessageThread/InterfaceMessageThread.hpp>
#include <utils/YouTubeApi/InterfaceYouTubeApi.hpp>
#include <utils/TGBotApi/Bot/InterfaceBot.hpp>
#include <utils/TaskTrackerApi/InterfaceTaskTrackerApi.hpp>
#include <sw/redis++/redis++.h>
#include <thread>
#include <queue>
#include <mutex>

namespace Bot {
    using std::shared_ptr;
    using std::unique_ptr;
    using std::string;
    using std::map;
    using std::pair;
    using std::queue;
    using std::mutex;
    using std::jthread;
    using std::condition_variable;
    using std::optional;
    using sw::redis::Redis;
    using jed_utils::datetime;
    using Utils::YouTubeApi::InterfaceYouTubeApi;
    using Utils::TaskTrackerApi::InterfaceTaskTrackerApi;
    using Utils::TGBotApi::Bot::InterfaceBot;
    using TGMessage = Utils::TGBotApi::Types::Message;
    using TGCallbackQuery = Utils::TGBotApi::Types::CallbackQuery;
    using Bot::Config::InterfaceConfig;
    using Bot::Entity::Access::InterfaceAccessRepository;
    using Bot::Entity::Callback::InterfaceCallbackRepository;
    using Bot::Entity::Chat::InterfaceChatRepository;
    using Bot::Entity::Message::InterfaceMessageRepository;
    using Bot::Entity::User::InterfaceUserRepository;
    using Bot::Entity::User::User;
    using Bot::Entity::YouTubeAudioSetting::InterfaceYouTubeAudioSettingRepository;
    using Bot::MessageThread::InterfaceMessageThread;

    struct MinimalTask {
        string title = "";
        string description = "";
        datetime start_at = {};
    };

    struct ApiContext {
        unique_ptr<InterfaceTaskTrackerApi> task_tracker;
        unique_ptr<InterfaceYouTubeApi> youtube;
    };

    struct DBContext {
        unique_ptr<InterfaceAccessRepository> access;
        unique_ptr<InterfaceCallbackRepository> callback;
        unique_ptr<InterfaceChatRepository> chat;
        unique_ptr<InterfaceMessageRepository> message;
        unique_ptr<InterfaceUserRepository> user;
        unique_ptr<InterfaceYouTubeAudioSettingRepository> youtube_audio_setting;
    };

    struct WorkerTask {
        const int id;
        optional<TGMessage> tg_message;
        optional<TGCallbackQuery> tg_callback_query;
    };

    struct GlobalContext {
        unique_ptr<map<long long, MinimalTask>> task_tracker_cache;
        unique_ptr<queue<unique_ptr<WorkerTask> > > message_queue;
        unique_ptr<mutex> message_queue_mutex;
        unique_ptr<condition_variable> message_queue_cv;
        unique_ptr<InterfaceConfig> config;
        unique_ptr<InterfaceBot> bot;
        unique_ptr<DBContext> db;
        unique_ptr<ApiContext> api;
        unique_ptr<Redis> redis;
        unique_ptr<User> bot_user;
    };
}

extern std::unique_ptr<Bot::GlobalContext> global_ctx;