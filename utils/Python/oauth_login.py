import sys; sys.path.append('/app')
from utils.Python.config import PROXY_HOST, PROXY_PORT, TEST_YOUTUBE_VIDEO, default_config, required
from utils.Python.parse_config import parse_config_to_exec
from pytubefix import YouTube

default_config[TEST_YOUTUBE_VIDEO][required] = True
default_config[PROXY_HOST][required] = False
default_config[PROXY_PORT][required] = False # type: ignore
exec(parse_config_to_exec(default_config))

proxies = {
    "http": f"http://{PROXY_HOST}:{PROXY_PORT}",
    'https': f"http://{PROXY_HOST}:{PROXY_PORT}"
} if PROXY_HOST and PROXY_PORT > 0 else None

v = YouTube(TEST_YOUTUBE_VIDEO, use_oauth=True, proxies=proxies)
print(f'Title={v.title}')
print(f'Steams={v.streams}')