#include <bot/BotHandler/YouTube/Playlist/PlaylistHandler.hpp>
#include <bot/BotHandler/YouTube/YouTubeHandler.hpp>
#include <bot/BotHandler/Keys.hpp>
#include <utils/TGBotApi/Types.hpp>
#include <utils/YouTubeApi/YouTubeApi.hpp>

namespace Bot::BotHandler::YouTube::Playlist {
    using Bot::Entity::User::User;
    using Bot::Entity::User::UserScreen;
    using Utils::TGBotApi::Types::ReplyKeyboard;
    using Utils::TGBotApi::Types::ReplyButtons;
    using Utils::TGBotApi::Types::ReplyButton;
    using Utils::TGBotApi::Types::InlineKeyboard;
    using Utils::TGBotApi::Types::InlineButtons;
    using Utils::TGBotApi::Types::InlineButton;
    using nlohmann::json;
    using std::make_unique;
    using std::make_shared;
    using std::istringstream;
    using std::getline;

    ptrMessage PlaylistHandler::to_youtube_playlist(shared_ptr<BotHandlerContext> ctx, bool is_video) {
        ctx->user->screen = (is_video ? UserScreen::YOUTUBE_PLAYLIST_VIDEO : UserScreen::YOUTUBE_PLAYLIST_AUDIO);
        global_ctx->db->user->update(*ctx->user);

        ctx->base_message_parameters.text = fmt::format(
            fmt::runtime(SEND_MEDIA_URL_PHRASE), (is_video ? VIDEO_PLAYLIST_WORD : AUDIO_PLAYLIST_WORD));
        ctx->base_message_parameters.reply_keyboard = make_unique<ReplyKeyboard>(
            ReplyButtons{{make_shared<ReplyButton>(BACK_WORD)}});
        return global_ctx->bot->send_message(ctx->base_message_parameters);
    }

    const string& PlaylistHandler::get_name() const noexcept {
        static const string name = "YouTubePlaylistHandler";
        return name;
    }

    bool PlaylistHandler::check(shared_ptr<BotHandlerContext> ctx) {
        return (ctx->access.full || ctx->access.youtube)
        && (ctx->user->screen == UserScreen::YOUTUBE_PLAYLIST_VIDEO || ctx->user->screen == UserScreen::YOUTUBE_PLAYLIST_AUDIO)
        && (ctx->message->text.starts_with("https://") || ctx->message->text == BACK_WORD);
    }

    ptrMessage PlaylistHandler::handle(shared_ptr<BotHandlerContext> ctx) {
        if (ctx->message->text == BACK_WORD) {
            return YouTubeHandler::to_youtube(ctx);
        }

        const char* PLAYLIST_TYPE_WORD = (
            ctx->user->screen == UserScreen::YOUTUBE_PLAYLIST_VIDEO
            ? VIDEO_PLAYLIST_WORD
            : AUDIO_PLAYLIST_WORD
        );

        istringstream stream(ctx->message->text);
        string buffer, answer;
        int count = 0;
        while (getline(stream, buffer)) {
            if (buffer.empty()) {
                continue;
            }
            auto playlist = global_ctx->api->youtube->get_playlist(buffer);
            if (playlist == nullptr) {
                ctx->base_message_parameters.text = fmt::format(
                    MEDIA_NOT_FOUND_PHRASE, PLAYLIST_TYPE_WORD, buffer);
                return global_ctx->bot->send_message(ctx->base_message_parameters);
            }

            answer += "\n\n" + fmt::format(MEDIA_TEMPLATE,
                playlist->title,
                playlist->video_urls.size(),
                playlist->playlist_url
            );

            count++;
        }

        ctx->base_message_parameters.text = fmt::format(
            DOWNLOAD_MEDIA_PHRASE,
            PLAYLIST_TYPE_WORD,
            count,
            answer
        );
        ctx->base_message_parameters.inline_keyboard = make_unique<InlineKeyboard>(
            ctx->user->screen == UserScreen::YOUTUBE_PLAYLIST_VIDEO
            ? InlineButtons{
                {make_shared<InlineButton>(DELETE_WORD, "", "delete")},
                {
                    make_shared<InlineButton>(ADD_720P_QUALITY_PHRASE, "", json{
                        YOUTUBE_PLAYLIST_CALLBACK_HANDLER_NAME,
                        DownloadType::PLAYLIST_VIDEO_720P,
                    }.dump()),
                    make_shared<InlineButton>(ADD_BEST_QUALITY_PHRASE, "", json{
                        YOUTUBE_PLAYLIST_CALLBACK_HANDLER_NAME,
                        DownloadType::PLAYLIST_VIDEO_BEST,
                    }.dump())
                }
            }
            : InlineButtons{
                {
                    make_shared<InlineButton>(DELETE_WORD, "", "delete"),
                    make_shared<InlineButton>(ADD_WORD, "", json{
                        YOUTUBE_PLAYLIST_CALLBACK_HANDLER_NAME,
                        DownloadType::PLAYLIST_AUDIO,
                    }.dump())
                }
            }
        );
        return global_ctx->bot->send_message(ctx->base_message_parameters);
    }
}