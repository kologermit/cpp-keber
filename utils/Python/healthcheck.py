from urllib.request import urlopen
from http.client import HTTPResponse
from sys import argv

def main() -> int:
    url = "http://localhost:8080/health"
    if len(argv) > 1:
        url = argv[1]
    print(f'url={url}')
    try:
        res: HTTPResponse = urlopen(url, timeout=2)
        if res.status >= 300 or res.status < 200:
            raise RuntimeError(f"Bad status code: {res.status}")
        print(f'status={res.status}')
        return 0
    except Exception as err:
        print(f'err={err}')
        return 1
exit(main())