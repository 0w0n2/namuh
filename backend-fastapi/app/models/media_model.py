from sqlalchemy import Column, Integer, String, DateTime, Text
from sqlalchemy.ext.declarative import declarative_base
from datetime import datetime, timedelta, timezone

Base = declarative_base()

kst = timezone(timedelta(hours=9))


class Media(Base):
    __tablename__ = "media"

    id = Column(Integer, primary_key=True, autoincrement=True)
    mime_type = Column(String(30), nullable=False)
    owner_id = Column(Integer, nullable=False)
    s3key_or_url = Column(String(255), nullable=False)
    seq_no = Column(Integer, nullable=True)
    type = Column(Text, nullable=True)
    created_at = Column(DateTime, default=datetime.now(kst), nullable=False)
    updated_at = Column(
        DateTime,
        default=datetime.now(kst),
        onupdate=datetime.now(kst),
        nullable=False,
    )
