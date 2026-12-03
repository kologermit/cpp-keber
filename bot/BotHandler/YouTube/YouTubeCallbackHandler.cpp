#include <bot/BotHandler/YouTube/YouTubeCallbackHandler.hpp>
#include <bot/BotHandler/YouTube/Media/MediaHandler.hpp>
#include <bot/BotHandler/YouTube/Playlist/PlaylistHandler.hpp>
#include <bot/BotHandler/YouTube/YouTubeHandler.hpp>
#include <bot/BotHandler/Keys.hpp>
#include <utils/JSONKeys.hpp>
#include <utils/TGBotApi/JSONKeys.hpp>
#include <utils/TGBotApi/Types.hpp>

namespace Bot::BotHandler::YouTube {

    using nlohmann::json;
    using Utils::TGBotApi::JSONKeys::DATA_KEY;
    using Utils::TGBotApi::JSONKeys::CALLBACK_DATA_KEY;
    using Utils::TGBotApi::JSONKeys::CALLBACK_QUERY_ID_KEY;
    using Utils::TGBotApi::JSONKeys::CHAT_ID_KEY;
    using Utils::TGBotApi::JSONKeys::TEXT_KEY;
    using Utils::JSONKeys::USER_ID_KEY;
    using Bot::BotHandler::YouTube::Media::YOUTUBE_MEDIA_CALLBACK_HANDLER_NAME;
    using Bot::BotHandler::YouTube::Playlist::YOUTUBE_PLAYLIST_CALLBACK_HANDLER_NAME;

    const string& YouTubeCallbackHandler::get_name() const noexcept {
        static const string name = "YouTubeYouTubeCallbackHandler";
        return name;
    }

    bool YouTubeCallbackHandler::check(shared_ptr<BotHandlerContext> ctx) {
        return ctx->callback != nullptr
            && json::accept(ctx->callback->data)
            && (
                json::parse(ctx->callback->data)[0].get<string>() == YOUTUBE_MEDIA_CALLBACK_HANDLER_NAME
                || json::parse(ctx->callback->data)[0].get<string>() == YOUTUBE_PLAYLIST_CALLBACK_HANDLER_NAME
            );
    }

    ptrMessage YouTubeCallbackHandler::handle(shared_ptr<BotHandlerContext> ctx) {
        json callback_data = json::parse(ctx->callback->data);
        json data{
            {CALLBACK_DATA_KEY, callback_data},
            {TEXT_KEY, ctx->message->text},
        };
        global_ctx->redis->lpush(
            global_ctx->config->get_downloader_queue_name(),
            data.dump()
        );
        return global_ctx->bot->edit_text(
            ctx->chat->id,
            ctx->message->id,
            ADD_TO_QUEUE_PHRASE
        );
    }
}