import logging
from typing import Optional
from fastapi import UploadFile, File
from ..s3_service import S3Service
from ...core.s3 import S3Client


class S3ServiceImpl(S3Service):
    def __init__(self, s3_client: S3Client, logger: logging.Logger) -> None:
        self.s3_client = s3_client
        self.logger = logger

    def upload_file(
        self, file: UploadFile = File(...), directory: Optional[str] = "test"
    ) -> str:
        return self.s3_client.upload_file(file, directory)

    def download_file(self, file_key: str) -> bytes:
        return self.s3_client.download_file(file_key)

    def delete_file(self, file_key: str) -> bool:
        return self.s3_client.delete_file(file_key)

    def get_file_url(self, file_key: str) -> str:
        return self.s3_client.get_file_url(file_key)

    def file_exists(self, file_key: str) -> bool:
        return self.s3_client.file_exists(file_key)
