import { useState, useEffect } from 'react'

type RobotState = 'IDLE' | 'WORKING' | 'HEART' | 'HUG' | 'HI' | 'GAME' | 'SCISSORS' | 'ROCK' | 'PAPER'

interface StateHistory {
  timestamp: string
  from: RobotState
  to: RobotState
  reason?: string
}

const stateConfig: Record<RobotState, { color: string; label: string; emoji: string }> = {
  IDLE: { color: 'gray', label: 'Idle', emoji: '😴' },
  WORKING: { color: 'cyan', label: 'Working', emoji: '🤖' },
  HEART: { color: 'pink', label: 'Heart', emoji: '💖' },
  HUG: { color: 'purple', label: 'Hug', emoji: '🤗' },
  HI: { color: 'green', label: 'Hi', emoji: '👋' },
  GAME: { color: 'yellow', label: 'Game', emoji: '🎮' },
  SCISSORS: { color: 'blue', label: 'Scissors', emoji: '✌️' },
  ROCK: { color: 'orange', label: 'Rock', emoji: '✊' },
  PAPER: { color: 'teal', label: 'Paper', emoji: '✋' },
}

const stateStyles: Record<string, { 
  background: string; 
  border: string; 
  text: string; 
  indicator: string 
}> = {
  gray: { 
    background: 'bg-gradient-to-br from-gray-500/20 to-gray-500/5', 
    border: 'border-gray-500/50', 
    text: 'text-gray-400',
    indicator: 'bg-gray-400'
  },
  cyan: { 
    background: 'bg-gradient-to-br from-cyan-500/20 to-cyan-500/5', 
    border: 'border-cyan-500/50', 
    text: 'text-cyan-400',
    indicator: 'bg-cyan-400'
  },
  pink: { 
    background: 'bg-gradient-to-br from-pink-500/20 to-pink-500/5', 
    border: 'border-pink-500/50', 
    text: 'text-pink-400',
    indicator: 'bg-pink-400'
  },
  purple: { 
    background: 'bg-gradient-to-br from-purple-500/20 to-purple-500/5', 
    border: 'border-purple-500/50', 
    text: 'text-purple-400',
    indicator: 'bg-purple-400'
  },
  green: { 
    background: 'bg-gradient-to-br from-green-500/20 to-green-500/5', 
    border: 'border-green-500/50', 
    text: 'text-green-400',
    indicator: 'bg-green-400'
  },
  yellow: { 
    background: 'bg-gradient-to-br from-yellow-500/20 to-yellow-500/5', 
    border: 'border-yellow-500/50', 
    text: 'text-yellow-400',
    indicator: 'bg-yellow-400'
  },
  blue: { 
    background: 'bg-gradient-to-br from-blue-500/20 to-blue-500/5', 
    border: 'border-blue-500/50', 
    text: 'text-blue-400',
    indicator: 'bg-blue-400'
  },
  orange: { 
    background: 'bg-gradient-to-br from-orange-500/20 to-orange-500/5', 
    border: 'border-orange-500/50', 
    text: 'text-orange-400',
    indicator: 'bg-orange-400'
  },
  teal: { 
    background: 'bg-gradient-to-br from-teal-500/20 to-teal-500/5', 
    border: 'border-teal-500/50', 
    text: 'text-teal-400',
    indicator: 'bg-teal-400'
  },
}

export default function RobotStateMachine() {
  const [currentState, setCurrentState] = useState<RobotState>('IDLE')
  const [stateHistory, setStateHistory] = useState<StateHistory[]>([
    { timestamp: '14:30:12', from: 'IDLE', to: 'WORKING', reason: 'Wake word detected' },
    { timestamp: '14:30:45', from: 'WORKING', to: 'HEART', reason: 'STT: "사랑해"' },
    { timestamp: '14:30:50', from: 'HEART', to: 'IDLE', reason: 'Action completed' },
  ])

  // 시뮬레이션: 5초마다 랜덤 상태 변경
  useEffect(() => {
    const interval = setInterval(() => {
      const states: RobotState[] = ['IDLE', 'WORKING', 'HEART', 'HUG', 'HI', 'GAME', 'SCISSORS', 'ROCK', 'PAPER']
      const randomState = states[Math.floor(Math.random() * states.length)]

      if (randomState !== currentState) {
        const now = new Date().toLocaleTimeString()
        setStateHistory(prev => [
          { timestamp: now, from: currentState, to: randomState, reason: 'Demo transition' },
          ...prev.slice(0, 4), // Keep last 5 items
        ])
        setCurrentState(randomState)
      }
    }, 5000)

    return () => clearInterval(interval)
  }, [currentState])

  const config = stateConfig[currentState]
  const styles = stateStyles[config.color]

  return (
    <div className="space-y-3">
      {/* 현재 상태 */}
      <div className={`p-4 ${styles.background} border-2 ${styles.border} rounded-lg`}>
        <div className="flex items-center justify-between mb-2">
          <span className="text-xs text-gray-400 font-semibold">CURRENT STATE</span>
          <div className="flex items-center gap-2">
            <div className={`w-2 h-2 rounded-full ${styles.indicator} animate-pulse`} />
            <span className="text-xs text-gray-400">Active</span>
          </div>
        </div>

        <div className="flex items-center gap-3">
          <div className="text-4xl">{config.emoji}</div>
          <div>
            <div className={`text-2xl font-bold ${styles.text}`}>{currentState}</div>
            <div className="text-xs text-gray-500">{config.label}</div>
          </div>
        </div>

        {/* 상태 바 */}
        <div className="mt-3 h-1 bg-black/60 rounded-full overflow-hidden">
          <div
            className={`h-full bg-${config.color}-400`}
            style={{
              width: '100%',
              animation: 'pulse 2s ease-in-out infinite'
            }}
          />
        </div>
      </div>

      {/* 상태 전환 히스토리 */}
      <div className="bg-black/40 border border-cyan-500/20 rounded p-3">
        <div className="text-xs text-gray-400 font-semibold mb-2">STATE TRANSITION HISTORY</div>
        <div className="space-y-2 max-h-48 overflow-y-auto">
          {stateHistory.map((history, index) => {
            const fromConfig = stateConfig[history.from]
            const toConfig = stateConfig[history.to]

            return (
              <div
                key={index}
                className="p-2 bg-black/40 border border-cyan-500/10 rounded text-xs hover:border-cyan-500/30 transition-all"
              >
                <div className="flex items-center justify-between mb-1">
                  <span className="text-gray-500 font-mono">{history.timestamp}</span>
                  <div className="flex items-center gap-1">
                    <span className={`text-${fromConfig.color}-400`}>{history.from}</span>
                    <span className="text-gray-600">→</span>
                    <span className={`text-${toConfig.color}-400 font-bold`}>{history.to}</span>
                  </div>
                </div>
                {history.reason && (
                  <div className="text-gray-600 text-xs italic">
                    {history.reason}
                  </div>
                )}
              </div>
            )
          })}
        </div>
      </div>

      {/* 상태 다이어그램 (간단한 버전) */}
      <div className="bg-black/40 border border-cyan-500/20 rounded p-3">
        <div className="text-xs text-gray-400 font-semibold mb-2">STATE DIAGRAM</div>
        <div className="grid grid-cols-3 gap-2">
          {Object.entries(stateConfig).map(([state, cfg]) => (
            <div
              key={state}
              className={`p-2 rounded text-center transition-all ${
                currentState === state
                  ? `bg-${cfg.color}-500/30 border-2 border-${cfg.color}-500`
                  : 'bg-black/40 border border-gray-700/30'
              }`}
            >
              <div className="text-lg">{cfg.emoji}</div>
              <div className={`text-xs font-bold ${
                currentState === state ? `text-${cfg.color}-400` : 'text-gray-600'
              }`}>
                {state}
              </div>
            </div>
          ))}
        </div>
      </div>
    </div>
  )
}
