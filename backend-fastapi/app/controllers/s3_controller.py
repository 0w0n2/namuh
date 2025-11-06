from fastapi import APIRouter, Depends, UploadFile, File
from dependency_injector.wiring import Provide, inject

from app.core.containers import Container
from app.services.s3_service import S3Service
from app.core.exceptions.custom_exception import *
from app.core.base_response import BaseResponse

from app.schemas.s3_dto import *


@inject
def s3_controller(
    s3_service: S3Service = Depends(Provide[Container.s3_service]),
) -> APIRouter:
    router = APIRouter(prefix="/s3", tags=["S3"])

    @router.post(
        "/upload",
        summary="파일 업로드",
        description="파일을 S3에 업로드합니다.",
        response_model=S3UploadResponseDTO,
    )
    async def upload_file(
        file: UploadFile = File(..., description="업로드할 파일"),
        directory: str = "test",
    ):
        try:
            file_url = s3_service.upload_file(file=file, directory=directory)
            return S3UploadResponseDTO(file_url=file_url)
        except Exception as e:
            raise S3UploadException(message=str(e))

    @router.delete(
        "/delete",
        summary="파일 삭제",
        description="S3에서 파일을 삭제합니다.",
    )
    async def delete_file(file_key: str):
        try:
            result = s3_service.delete_file(file_key=file_key)
            return BaseResponse.success_response(
                message="파일이 성공적으로 삭제되었습니다.", data={"deleted": result}
            )
        except Exception as e:
            raise S3DeleteException(message=str(e))

    return router
