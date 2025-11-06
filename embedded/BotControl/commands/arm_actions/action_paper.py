from .action_base import ActionBase


class ActionPaper(ActionBase):
    def run(self, cancel_event=None) -> str:
        left = [90, 90, 90, 90, 90, 0]
        return self.run_pose(left, "paper", cancel_event)
