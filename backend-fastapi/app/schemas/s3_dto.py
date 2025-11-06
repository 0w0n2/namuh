from pydantic import BaseModel, Field
from fastapi import UploadFile, File


class S3UploadResponseDTO(BaseModel):

    file_url: str = Field(..., description="업로드된 파일의 URL")

    class Config:
        json_schema_extra = {
            "example": {
                "file_url": "https://bucket-name.s3.region.amazonaws.com/test/filename.jpg"
            }
        }


class S3DeleteResponseDTO(BaseModel):
    deleted: bool = Field(..., description="파일 삭제 성공 여부")

    class Config:
        json_schema_extra = {"example": {"deleted": True}}
