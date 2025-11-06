from .action_base import ActionBase


class ActionRock(ActionBase):
    def run(self, cancel_event=None) -> str:
        left = [180, 0, 90, 90, 180, 180]
        return self.run_pose(left, "rock", cancel_event)
