from .action_base import ActionBase


class ActionScissors(ActionBase):
    def run(self, cancel_event=None) -> str:
        left = [90, 0, 90, 90, 180, 180]
        return self.run_pose(left, "scissors", cancel_event)
