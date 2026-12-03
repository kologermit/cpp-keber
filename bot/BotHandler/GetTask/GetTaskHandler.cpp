#include <bot/BotHandler/GetTask/GetTaskHandler.hpp>
#include <bot/BotHandler/TaskTracker/TaskTrackerHandler.hpp>
#include <pystring.h>
#include <fmt/format.h>

namespace Bot::BotHandler::GetTask {

    using Bot::BotHandler::TaskTracker::TaskTrackerHandler;
    using Utils::TaskTrackerApi::Task;
    using pystring::split;
    using std::exception;
    using std::vector;
    using std::stoll;
    using std::unique_ptr;

    const string& GetTaskHandler::get_name() const noexcept {
        static const string name = "GetTaskHandler";
        return name;
    }

    bool GetTaskHandler::check(ptrContext ctx) {
        // Пример /get_task task_id
        return (ctx->access.full || ctx->access.task_tracker)
            && ctx->message->text.starts_with("/get_task ");
    }

    ptrMessage GetTaskHandler::handle(ptrContext ctx) {
        vector<string> words = split(ctx->message->text, " ");
        long long task_id;
        try {
            task_id = stoll(words[1]);
        } catch (const exception& exc) {
            ctx->base_message_parameters.text = fmt::format("Не получилось определить id {}. Ошибка {}", words[1], exc.what());
            return global_ctx->bot->send_message(ctx->base_message_parameters);
        }

        unique_ptr<Task> task = global_ctx->api->task_tracker->get_task(task_id, ctx->user->id);
        if (task == nullptr) {
            ctx->base_message_parameters.text = "Задача не найдена";
            return global_ctx->bot->send_message(ctx->base_message_parameters);
        }

        return TaskTrackerHandler::send_task(ctx, *task);
    }
}