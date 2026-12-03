import sys; sys.path.extend(['../'*i for i in range(10)]+['.'])

from utils.Python.config import (
    LOGS_DIR, 
    PROXY_HOST,
    PROXY_PORT,
    DB_HOST,
    DB_PORT,
    DB_NAME,
    DB_USER,
    DB_PASSWORD,
    REDIS_HOST,
    REDIS_PASSWORD,
    REDIS_PORT,
    DOWNLOADER_QUEUE_NAME,
    MERGER_QUEUE_NAME,
    TEST_YOUTUBE_VIDEO,
    BOT_URL,
    BOT_ADMINS,
    USE_OAUTH,
    AUTH_KEY,
    default_config
)
from utils.Python.parse_config import (
    parse_config_to_exec,
    project_summary,
    required,
)

PROJECT_NAME = 'cpp-keber-downloader'
PROJECT_SUMMARY = 'Сервис скачивания видео и аудио'

keys = [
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
    LOGS_DIR,
    PROXY_HOST,
    PROXY_PORT,
]

default_config = {key: value for key, value in default_config.items() if key in keys}

for key in keys:
    default_config[key][required] = True

default_config[LOGS_DIR][required] = False
default_config[PROXY_HOST][required] = False
default_config[PROXY_PORT][required] = False # type: ignore

exec(parse_config_to_exec({
    **default_config,
    project_summary: PROJECT_SUMMARY, # type: ignore
}))