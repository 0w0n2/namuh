from enum import Enum


class TTSInputMapping(str, Enum):
    MAKE_HEART = "사랑해"
    MAKE_HUG = "안아줄게"
    MAKE_HELLO = "안녕"
    SCISSORS = "가위!"
    ROCK = "바위!"
    PAPER = "보!"
    GOOD_MORNING = "좋은 아침!"
    GOOD_NIGHT = "잘자요~"
    ATE_ALL = "이 닦을 시간이야~"
    HUNGRY = "밥 먹을 시간이야~"
    INIT_POSE = "초기 자세로 이동할게"


# Command Enum을 TTSInputMapping 변환하는 함수
def get_text_from_command(command: str) -> str:
    mapping = {
        "make_heart": TTSInputMapping.MAKE_HEART.value,
        "make_hug": TTSInputMapping.MAKE_HUG.value,
        "make_hello": TTSInputMapping.MAKE_HELLO.value,
        "scissors": TTSInputMapping.SCISSORS.value,
        "rock": TTSInputMapping.ROCK.value,
        "paper": TTSInputMapping.PAPER.value,
        "good_morning": TTSInputMapping.GOOD_MORNING.value,
        "good_night": TTSInputMapping.GOOD_NIGHT.value,
        "ate_all": TTSInputMapping.ATE_ALL.value,
        "hungry": TTSInputMapping.HUNGRY.value,
        "init_pose": TTSInputMapping.INIT_POSE.value,
    }
    temp = mapping.get(command, None)

    return temp if temp is not None else command
