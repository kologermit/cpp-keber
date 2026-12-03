from peewee import Model, BigIntegerField, IntegerField, JSONField, TimestampField
from datetime import datetime
from enum import IntEnum

class DownloadType(IntEnum):
    AUDIO = 0
    VIDEO_720P = 1
    VIDEO_BEST = 2
    PLAYLIST_AUDIO = 3
    PLAYLIST_VIDEO_720P = 4
    PLAYLIST_VIDEO_BEST = 5


class YouTubeDownload(Model):
    id: int = BigIntegerField(null=False) # type: ignore
    youtube_download_type: DownloadType = IntegerField(null=False) # type: ignore
    user_id: int = IntegerField(null=False) # type: ignore
    data: list[str] = JSONField(null=False) # type: ignore
    created_at: datetime = TimestampField(null=False) # type: ignore
    update_at: datetime = TimestampField(null=False)  # type: ignore
    downloading_start_at: datetime|None = TimestampField(null=True) # type: ignore
    downloading_end_at: datetime|None = TimestampField(null=True) # type: ignore
    merging_start_at: datetime|None = TimestampField(null=True) # type: ignore
    merging_end_at: datetime|None = TimestampField(null=True) # type: ignore
    deleted_at: datetime|None = TimestampField(null=True) # type: ignore