import boto3
from botocore.exceptions import ClientError
from fastapi import File, UploadFile
from app.core.load_settings import Settings
from app.core.exceptions.custom_exception import *
from typing import Optional
import uuid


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
        except ClientError as e:
            error_code = e.response.get("Error", {}).get("Code", "Unknown")
            raise S3ServiceException(message=f"S3 버킷 접근 실패: {error_code}")

    def upload_file(
        self, file: UploadFile = File(...), directory: Optional[str] = "test"
    ) -> str:
        try:
            file_extension = (
                file.filename.split(".")[-1] if "." in file.filename else ""
            )
            unique_filename = (
                f"{uuid.uuid4()}.{file_extension}"
                if file_extension
                else str(uuid.uuid4())
            )
            file_key = f"{directory}/{unique_filename}"
            self.s3.upload_fileobj(
                file.file,
                Bucket=self.settings.s3_bucket,
                Key=file_key,
            )
            file_url = self.BASE_S3_URL + file_key
            return file_url
        except ClientError as e:
            raise S3UploadException(message=f"S3 파일 업로드 실패: {e}")
        except Exception as e:
            raise S3UploadException(message=f"S3 파일 업로드 중 오류 발생: {e}")

    def file_exists(self, file_key: str) -> bool:
        try:
            self.s3.head_object(Bucket=self.settings.s3_bucket, Key=file_key)
            return True
        except ClientError:
            return False

    def download_file(self, file_key: str) -> bytes:
        if not self.file_exists(file_key):
            raise S3DownloadException(message=f"파일을 찾을 수 없습니다: {file_key}")
        try:
            response = self.s3.get_object(Bucket=self.settings.s3_bucket, Key=file_key)
            return response["Body"].read()
        except ClientError as e:
            error_code = e.response.get("Error", {}).get("Code", "Unknown")
            if error_code == "NoSuchKey":
                raise S3DownloadException(
                    message=f"파일을 찾을 수 없습니다: {file_key}"
                )
            else:
                error_message = e.response.get("Error", {}).get("Message", str(e))
                raise S3DownloadException(
                    message=f"S3 파일 다운로드 실패 [{error_code}]: {error_message}"
                )
        except Exception as e:
            raise S3DownloadException(
                message=f"파일 다운로드 중 예상치 못한 오류: {str(e)}"
            )

    def delete_file(self, file_key: str) -> bool:
        if not self.file_exists(file_key):
            raise S3DeleteException(message=f"파일을 찾을 수 없습니다: {file_key}")
        try:
            self.s3.delete_object(Bucket=self.settings.s3_bucket, Key=file_key)
            return True
        except ClientError as e:
            error_code = e.response.get("Error", {}).get("Code", "Unknown")
            error_message = e.response.get("Error", {}).get("Message", str(e))
            raise S3DeleteException(
                message=f"S3 파일 삭제 실패 [{error_code}]: {error_message}"
            )
        except Exception as e:
            raise S3DeleteException(message=f"파일 삭제 중 예상치 못한 오류: {str(e)}")

    def get_file_url(self, file_key: str) -> str:
        return self.BASE_S3_URL + file_key
