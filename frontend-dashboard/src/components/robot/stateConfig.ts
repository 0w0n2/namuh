export type RobotState = 'IDLE' | 'HEART' | 'HUG' | 'HI' | 'GAME' | 'SCISSORS' | 'ROCK' | 'PAPER'

export const stateConfig: Record<RobotState, { color: string; label: string; emoji: string }> = {
  IDLE: { color: 'gray', label: 'Idle', emoji: '😴' },
  HEART: { color: 'pink', label: 'Heart', emoji: '💖' },
  HUG: { color: 'purple', label: 'Hug', emoji: '🤗' },
  HI: { color: 'green', label: 'Hi', emoji: '👋' },
  GAME: { color: 'yellow', label: 'Game', emoji: '🎮' },
  SCISSORS: { color: 'blue', label: 'Scissors', emoji: '✌️' },
  ROCK: { color: 'orange', label: 'Rock', emoji: '✊' },
  PAPER: { color: 'teal', label: 'Paper', emoji: '✋' },
}


