#include <bot/MessageThread/MessageThread.hpp>
#include <bot/BotHandler/InterfaceBotHandler.hpp>
#include <bot/BotHandler/ListHandlers.hpp>
#include <fmt/format.h>
#include <chrono>

namespace Bot::MessageThread {
    using std::stop_token;
    using std::unique_lock;
    using std::make_shared;
    using std::ranges::find;
    using std::exception;
    using std::chrono::high_resolution_clock;
    using std::chrono::duration_cast;
    using std::chrono::milliseconds;
    using nlohmann::json;
    using Utils::TGBotApi::Types::ptrMessage;
    using Utils::TGBotApi::Bot::SendMessageParameters;
    using Utils::Logger::logger;
    using Bot::Entity::User::User;
    using Bot::Entity::Chat::Chat;
    using Bot::Entity::Message::Message;
    using Bot::Entity::Callback::Callback;
    using Bot::Entity::Access::Access;
    using Bot::Entity::Access::AccessType;
    using Bot::BotHandler::BotHandlerContext;
    using Bot::BotHandler::get_list_bot_handlers;

    void MessageThread::run() {
        _thread = jthread(_worker);
    }

    void MessageThread::stop() {
        global_ctx->message_queue_cv->notify_all();
        _thread.request_stop();
    }

    void MessageThread::_worker(stop_token st) {
        while (!st.stop_requested()) {
            unique_ptr<WorkerTask> task;
            if (global_ctx->message_queue->empty()) {
                unique_lock lock(*global_ctx->message_queue_mutex);
                global_ctx->message_queue_cv->wait(lock, [&st]{return st.stop_requested() || !global_ctx->message_queue->empty();});
                if (st.stop_requested()) {
                    break;
                }
            }
            const auto start = high_resolution_clock::now();
            task = std::move(global_ctx->message_queue->front());
            global_ctx->message_queue->pop();

            shared_ptr<Callback> callback = (
                task->tg_callback_query.has_value()
                ? global_ctx->db->callback->get_by_telegram_callback(task->tg_callback_query.value())
                : nullptr
            );

            auto tg_message = make_shared<TGMessage>(
                task->tg_callback_query.has_value()
                ? std::move(*task->tg_callback_query.value().message)
                : std::move(task->tg_message.value())
            );

            shared_ptr<User> user = global_ctx->db->user->get_by_telegram_user(*tg_message->from);
            shared_ptr<Chat> chat = global_ctx->db->chat->get_by_telegram_chat(*tg_message->chat);
            shared_ptr<Message> message =global_ctx-> db->message->get_by_telegram_message(*tg_message);

            auto access = global_ctx->db->access->get_by_user_id(user->id);

            if (!access.full && find(global_ctx->config->get_bot_admins(), user->id) != global_ctx->config->get_bot_admins().end()) {
                Access admin_access;
                admin_access.type = AccessType::FULL;
                admin_access.user_id = user->id;
                global_ctx->db->access->create(admin_access);
                access = global_ctx->db->access->get_by_user_id(user->id);
            }

            auto bot_handler_ctx = make_shared<BotHandlerContext>(BotHandlerContext{
                .message = message,
                .callback = callback,
                .chat = chat,
                .user = user,
                .access = access,
                .base_message_parameters = SendMessageParameters{
                    .chat_id = chat->id,
                    .reply_message_id = message->id,
                },
            });

            ptrMessage result;

            try {
                for (const auto& handler : get_list_bot_handlers()) {
                    if (!handler->check(bot_handler_ctx)) {
                        continue;
                    }
                    ptrMessage result_tg_message = handler->handle(bot_handler_ctx);
                    json json_result = nullptr;
                    if (result_tg_message != nullptr) {
                        auto new_message = global_ctx->db->message->get_by_telegram_message(*result_tg_message);
                        json_result = new_message->id;
                    }
                    const auto end = high_resolution_clock::now();
                    const long long duration = duration_cast<milliseconds>(end - start).count();
                    logger->info("BOT_HANDLER::HANDLE", fmt::format(
                        "{}|{}|{}ms|{} -- {}",
                        handler->get_name(),
                        task->id,
                        duration,
                        user->name,
                        (result_tg_message != nullptr ? result_tg_message->text : "No message")
                    ), __FILE__, __LINE__);
                    break;
                }
            } catch (const exception& err) {
                logger->error("BOT_HANDLER::EXCEPTION", fmt::format(
                    "({}): {}", 
                    task->id    ,
                    err.what()
                ), __FILE__, __LINE__);
                bot_handler_ctx->base_message_parameters.text = fmt::format(
                    "<b>Произошла ошибка: </b><i>{}</i>",
                    err.what()
                );
                result = global_ctx->bot->send_message(bot_handler_ctx->base_message_parameters);
            }
        }
    }
}