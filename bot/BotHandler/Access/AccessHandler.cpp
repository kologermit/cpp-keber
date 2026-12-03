#include <bot/BotHandler/Access/AccessHandler.hpp>
#include <bot/BotHandler/Menu/MenuHandler.hpp>
#include <bot/BotHandler/Keys.hpp>
#include <utils/TGBotApi/Types.hpp>
#include <fmt/format.h>
#include <map>
#include <algorithm>
#include <cctype>

namespace Bot::BotHandler::Access {

    using std::make_unique;
    using std::make_shared;
    using std::map;
    using std::ranges::all_of;
    using std::isdigit;
    using std::unique_ptr;
    using std::stoi;
    using std::to_string;
    using std::pair;
    using nlohmann::json;
    using Entity::Access::AccessType;
    using Entity::User::User;
    using Entity::User::UserScreen;
    using Bot::BotHandler::Menu::MenuHandler;
    using Utils::TGBotApi::Types::ReplyKeyboard;
    using Utils::TGBotApi::Types::ReplyButtons;
    using Utils::TGBotApi::Types::ReplyButton;
    using Utils::TGBotApi::Types::ReplyLane;
    using Utils::TGBotApi::Types::InlineKeyboard;
    using Utils::TGBotApi::Types::InlineButtons;
    using Utils::TGBotApi::Types::InlineButton;
    using Utils::TGBotApi::Types::InlineLane;

    const string& AccessHandler::get_name() const noexcept {
        static const string& name = "AccessHandler";
        return name;
    }

    bool AccessHandler::check(shared_ptr<BotHandlerContext> ctx) {
        return (ctx->access.full || ctx->access.access)
        && ctx->callback == nullptr
        && ctx->user->screen == UserScreen::ACCESS
        && ctx->message->text.size() <= 20
        && (
            ctx->message->text.starts_with("@")
            || all_of(ctx->message->text, [](char c) {return isdigit(c);})
            || ctx->message->text == BACK_WORD
        );
    }

    ptrMessage AccessHandler::handle(shared_ptr<BotHandlerContext> ctx) {
        if (ctx->message->text == BACK_WORD) {
            return MenuHandler::to_menu(ctx);
        }
        unique_ptr<User> find_user = nullptr;
        if (ctx->message->text.starts_with("@")) {
            find_user = global_ctx->db->user->get_by_username(ctx->message->text.substr(1));
        } else {
            find_user = global_ctx->db->user->get_by_id(stoi(ctx->message->text));
        }
        if (find_user == nullptr) {
            ctx->base_message_parameters.text = fmt::format(USER_NOT_FOUND_PHRASE, ctx->message->text);
            return global_ctx->bot->send_message(ctx->base_message_parameters);
        }
        const auto find_user_access = global_ctx->db->access->get_by_user_id(find_user->id);
        return send_message_with_access_keyboard(ctx, *find_user, find_user_access);
    }

    ptrMessage AccessHandler::send_message_with_access_keyboard(
        shared_ptr<BotHandlerContext> ctx,
        const User& user,
        UserAccess user_access
    ) {
        InlineButtons buttons;
        for (auto&[word, data] : map<const char*, pair<AccessType, bool> >{
            {BASE_WORD, {AccessType::BASE, user_access.base}},
            {FULL_WORD, {AccessType::FULL, user_access.full}},
            {ACCESS_WORD, {AccessType::ACCESS, user_access.access}},
            {YOUTUBE_WORD, {AccessType::YOUTUBE, user_access.youtube}},
            {TASK_TRACKER_WORD, {AccessType::TASK_TRACKER, user_access.task_tracker}},
            {DOCKER_WORD, {AccessType::DOCKER, user_access.docker}},
            {SERVER_WORD, {AccessType::SERVER, user_access.server}},
        }) {
            auto [access_type, access_value] = data;
            auto button = make_shared<InlineButton>(
                fmt::format("{} {}", word, (access_value ? SUCCESS_SYMBOL : ERROR_SYMBOL)),
                "",
                json{
                    ACCESS_CALLBACK_NAME,
                    user.id,
                    access_type,
                    !access_value,
                    word,
                }.dump()
            );
            buttons.push_back(InlineLane(1, button));
        }
        ctx->base_message_parameters.text = fmt::format(USER_TEMPLATE,
            user.name,
            user.id,
            "@" + user.username
        );
        ctx->base_message_parameters.inline_keyboard = make_unique<InlineKeyboard>(std::move(buttons));
        return global_ctx->bot->send_message(ctx->base_message_parameters);
    }

    ptrMessage AccessHandler::to_access(shared_ptr<BotHandlerContext> ctx) {
        string access_answer = "";
        for (auto&[fst, snd] : map<const char*, bool>{
            {BASE_WORD, ctx->access.base},
            {FULL_WORD, ctx->access.full},
            {ACCESS_WORD, ctx->access.access},
            {YOUTUBE_WORD, ctx->access.youtube},
            {TASK_TRACKER_WORD, ctx->access.task_tracker},
            {DOCKER_WORD, ctx->access.docker},
            {SERVER_WORD, ctx->access.server},
        }) {
            if (snd) {
                access_answer += string(fst) + " ";
            }
        }

        ctx->user->screen = UserScreen::ACCESS;
        global_ctx->db->user->update(*ctx->user);

        ctx->base_message_parameters.text = fmt::format(ACCESS_PHRASE, access_answer);
        ctx->base_message_parameters.reply_keyboard = make_unique<ReplyKeyboard>(ReplyButtons{
            {make_shared<ReplyButton>(BACK_WORD)}
        });
        return global_ctx->bot->send_message(ctx->base_message_parameters);
    }
}