export type RobotState = 'IDLE' | 'HEART' | 'HUG' | 'HI' | 'WARMUP' | 'ROCK' | 'SCISSORS' | 'PAPER' | 'GOOD_MORNING' | 'GOOD_NIGHT' | 'ATE_ALL' | 'HUNGRY' | 'UNKNOWN'

export const stateConfig: Record<RobotState, { color: string; label: string; emoji: string }> = {
  IDLE: { color: 'gray', label: 'Idle', emoji: '😴' },
  HEART: { color: 'pink', label: 'Heart', emoji: '💖' },
  HUG: { color: 'purple', label: 'Hug', emoji: '🤗' },
  HI: { color: 'green', label: 'Hi', emoji: '👋' },
  WARMUP: { color: 'yellow', label: 'Warmup', emoji: '🤸‍♂️' },
  SCISSORS: { color: 'blue', label: 'Scissors', emoji: '✌️' },
  ROCK: { color: 'orange', label: 'Rock', emoji: '✊' },
  PAPER: { color: 'teal', label: 'Paper', emoji: '✋' },
  GOOD_MORNING: { color: 'yellow', label: 'Good Morning', emoji: '🌅' },
  GOOD_NIGHT: { color: 'indigo', label: 'Good Night', emoji: '🌙' },
  ATE_ALL: { color: 'green', label: 'Ate All', emoji: '😋' },
  HUNGRY: { color: 'red', label: 'Hungry', emoji: '🍽️' },
  UNKNOWN: { color: 'gray', label: 'Unknown', emoji: '❓' },
}


