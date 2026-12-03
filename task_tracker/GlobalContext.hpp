#pragma once

#include <task_tracker/Entity/Task/InterfaceTaskRepository.hpp>
#include <task_tracker/Config/InterfaceConfig.hpp>
#include <utils/Logger/InterfaceLogger.hpp>
#include <utils/BotApi/InterfaceBotApi.hpp>

namespace TaskTracker {
    using std::unique_ptr;
    using TaskTracker::Entity::Task::InterfaceTaskRepository;
    using TaskTracker::Config::InterfaceConfig;
    using Utils::Logger::InterfaceLogger;
    using Utils::BotApi::InterfaceBotApi;

    struct DBContext {
        unique_ptr<InterfaceTaskRepository> task;
    };

    struct GlobalContext {
        unique_ptr<InterfaceConfig> config;
        unique_ptr<DBContext> db;
        unique_ptr<InterfaceBotApi> bot_api;
    };
}

extern std::unique_ptr<TaskTracker::GlobalContext> global_ctx;