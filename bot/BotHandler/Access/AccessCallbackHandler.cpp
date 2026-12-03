#include <bot/BotHandler/Access/AccessCallbackHandler.hpp>
#include <bot/BotHandler/Access/AccessHandler.hpp>
#include <bot/BotHandler/Keys.hpp>
#include <fmt/format.h>

namespace Bot::BotHandler::Access {

    using Bot::Entity::Access::AccessType;
    using Bot::Entity::Access::Access;
    using Utils::TGBotApi::Bot::SendMessageParameters;
    using nlohmann::json;
    using std::stoi;
    using std::string_view;
    const string& AccessCallbackHandler::get_name() const noexcept {
        static const string name = "AccessCallbackHandler";
        return name;
    }

    bool AccessCallbackHandler::check(shared_ptr<BotHandlerContext> ctx) {
        return (ctx->access.full || ctx->access.access)
            && ctx->callback != nullptr
            && json::accept(ctx->callback->data)
            && json::parse(ctx->callback->data)[0].get<string>() == ACCESS_CALLBACK_NAME
        ;
    }

    ptrMessage AccessCallbackHandler::handle(shared_ptr<BotHandlerContext> ctx) {
        auto data = json::parse(ctx->callback->data);
        long long user_id = data[1];
        auto access_type = static_cast<AccessType>(data[2]);
        const bool access_value = data[3];
        const string word = data[4];

        auto user = global_ctx->db->user->get_by_id(user_id);
        if (user == nullptr) {
            global_ctx->bot->answer_callback_query(
                ctx->callback->id,
                fmt::format(USER_NOT_FOUND_PHRASE, user_id),
                true
            );
            return nullptr;
        }

        global_ctx->bot->answer_callback_query(ctx->callback->id);
        auto raw_user_access = global_ctx->db->access->get_raw_by_user_id(user->id);
        for (auto& access : *raw_user_access) {
            if (access.type == access_type) {
                global_ctx->db->access->del(access.id);
            }
        }

        if (access_value) {
            global_ctx->db->access->create(Access(
                user->id,
                access_type
            ));
        }

        try {
            ctx->base_message_parameters.text = (access_value
                ? fmt::format(ADD_ACCESS_PHRASE, word, ctx->user->name)
                : fmt::format(REMOVE_ACCESS_PHRASE, word, ctx->user->name)
            );
            global_ctx->bot->send_message(ctx->base_message_parameters);
        } catch (...) {}

        auto result_message = AccessHandler::send_message_with_access_keyboard(
            ctx,
            *user,
            global_ctx->db->access->get_by_user_id(user->id)
        );

        return result_message;
    }
}