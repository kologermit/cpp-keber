# # Встроенные модули
# from json import dumps

# Внутренниие модули
from config import (
    LOGS_DIR, 
    PROXY_HOST,
    PROXY_PORT,
    PROJECT_NAME,
    TEST_YOUTUBE_VIDEO,
    USE_OAUTH,
    BOT_URL,
    BOT_ADMINS,
    AUTH_KEY,
    DB_HOST,
    DB_PORT,
    DB_NAME,
    DB_USER,
    DB_PASSWORD,
    REDIS_HOST,
    REDIS_PORT,
    REDIS_PASSWORD,
    DOWNLOADER_QUEUE_NAME,
    MERGER_QUEUE_NAME,
)
from utils.Python.logger import init as init_logger, logger, log_err_with_code
from utils.Python.bot_api import BotAPI
from utils.Python.check_oauth import is_logined

# Внешние модули
from peewee import PostgresqlDatabase
from redis import Redis
# from bottle import route, run, response, request
# from pytubefix import YouTube, Channel, Playlist
# from pytubefix.exceptions import RegexMatchError, VideoUnavailable

PROXIES = {
    'http': f'http://{PROXY_HOST}:{PROXY_PORT}',
    'https': f'http://{PROXY_HOST}:{PROXY_PORT}',
} if PROXY_HOST and PROXY_PORT > 0 else None

def main():
    init_logger(LOGS_DIR)
    bot = BotAPI(BOT_URL, AUTH_KEY, BOT_ADMINS)
    if not is_logined(TEST_YOUTUBE_VIDEO, USE_OAUTH, proxies=PROXIES):
        bot.send_message_to_admins(f'{PROJECT_NAME}: oauth not logged in. Logging in and reload program')
        logger.warning({'event': 'OAUTH_NOT_LOGGED_IN', 'message': 'YouTube OAuth is not logged in. Logging in and reload program'})
        try:
            while True:
                pass
        except KeyboardInterrupt:
            return 0
    bot.send_message_to_admins(f'START {PROJECT_NAME}')
    logger.info({'event': 'START_SERVICE', 'service': {PROJECT_NAME}, 'listen_query': f'{REDIS_HOST}:{REDIS_PORT}/{DOWNLOADER_QUEUE_NAME}'})
    redis = Redis(
        host=REDIS_HOST,
        port=REDIS_PORT,
        password=REDIS_PASSWORD,
    )
    redis.ping()
    return 0

if __name__ == '__main__':
    exit(main())