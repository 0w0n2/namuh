from enum import Enum
from typing import Any, Dict

from fastapi import HTTPException


class ErrorCode(Enum):
    """에러 코드 enum"""

    # 인증 관련 에러 (401)
    UNAUTHORIZED = "UNAUTHORIZED"
    INVALID_TOKEN = "INVALID_TOKEN"

    # 요청 관련 에러 (400)
    BAD_REQUEST = "BAD_REQUEST"
    INVALID_INPUT = "INVALID_INPUT"

    # 서버 관련 에러 (500)
    INTERNAL_SERVER_ERROR = "INTERNAL_SERVER_ERROR"


class ErrorMessage(Enum):
    """에러 메시지 enum"""

    UNAUTHORIZED = "인증이 필요합니다"
    INVALID_TOKEN = "유효하지 않은 토큰입니다"

    BAD_REQUEST = "잘못된 요청입니다"
    INVALID_INPUT = "입력 데이터가 올바르지 않습니다"

    INTERNAL_SERVER_ERROR = "서버 내부 오류가 발생했습니다"


class SuccessMessage(Enum):
    """성공 메시지 enum"""

    OPERATION_SUCCESSFUL = "요청이 성공적으로 처리되었습니다"


class ErrorResponse:
    @staticmethod
    def create_http_exception(
        error_code: ErrorCode, details: Dict[str, Any] = None
    ) -> HTTPException:
        default_status_codes = {
            ErrorCode.UNAUTHORIZED: 401,
            ErrorCode.INVALID_TOKEN: 401,
            ErrorCode.BAD_REQUEST: 400,
            ErrorCode.INVALID_INPUT: 400,
            ErrorCode.INTERNAL_SERVER_ERROR: 500,
        }

        try:
            message = ErrorMessage[error_code.value].value
        except KeyError:
            message = "알 수 없는 오류가 발생했습니다"

        status_code = default_status_codes.get(error_code, 500)

        response = {
            "error": True,
            "code": error_code.value,
            "message": message,
            "status_code": status_code,
        }

        if details:
            response["details"] = details

        return HTTPException(status_code=status_code, detail=response)


class SuccessResponse:
    @staticmethod
    def create_success_response(
        message: str, data: Dict[str, Any] = None, status_code: int = 200
    ) -> Dict[str, Any]:

        response = {"error": False, "message": message, "status_code": status_code}

        if data:
            response["data"] = data

        return response
