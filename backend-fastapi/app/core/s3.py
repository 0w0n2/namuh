import boto3
from botocore.exceptions import ClientError
from fastapi import File, UploadFile
from app.core.load_settings import Settings
from typing import Optional


class S3Client:
    def __init__(self, settings: Settings) -> None:
        self.settings = settings
        self.s3 = boto3.client(
            "s3",
            aws_access_key_id=settings.s3_access_key,
            aws_secret_access_key=settings.s3_secret_key,
            region_name=settings.s3_region_static,
        )
        self.BASE_S3_URL = f"https://{settings.s3_bucket}.s3.{settings.s3_region_static}.amazonaws.com/"

    def _is_bucket_accessible(self) -> bool:
        try:
            self.s3.head_bucket(Bucket=self.settings.s3_bucket)
            return True
        except ClientError:
            return False

    def upload_file(
        self, file: UploadFile = File(...), directory: Optional[str] = "test"
    ) -> str:
        try:
            self.s3.upload_fileobj(
                file.file,
                Bucket=self.settings.s3_bucket,
                Key=f"{directory}/{file.filename}",
            )
            file_url = self.BASE_S3_URL + f"{directory}/{file.filename}"
            return file_url
        except ClientError as e:
            raise Exception(f"S3 파일 업로드 실패: {e}")

    def download_file(self, file_key: str) -> bytes:
        try:
            response = self.s3.get_object(Bucket=self.settings.s3_bucket, Key=file_key)
            return response["Body"].read()
        except ClientError as e:
            raise Exception(f"S3 파일 다운로드 실패: {e}")

    def delete_file(self, file_key: str) -> bool:
        try:
            self.s3.delete_object(Bucket=self.settings.s3_bucket, Key=file_key)
            return True
        except ClientError as e:
            raise Exception(f"S3 파일 삭제 실패: {e}")

    def get_file_url(self, file_key: str) -> str:
        return self.BASE_S3_URL + file_key

    def file_exists(self, file_key: str) -> bool:
        try:
            self.s3.head_object(Bucket=self.settings.s3_bucket, Key=file_key)
            return True
        except ClientError:
            return False
