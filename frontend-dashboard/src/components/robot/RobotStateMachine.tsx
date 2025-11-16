import { useState, useEffect, useRef } from 'react'
import SockJS from 'sockjs-client'
import { Client } from '@stomp/stompjs'
import RobotDiagram from './RobotDiagram'
import { stateConfig, RobotState } from './stateConfig'
import { useRobotState } from '../../context/RobotStateContext'
import PortalTooltip from '../ui/PortalTooltip'

interface StateHistory {
  timestamp: string
  from: RobotState
  to: RobotState
  reason?: string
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
  indigo: { 
    background: 'bg-gradient-to-br from-indigo-500/20 to-indigo-500/5', 
    border: 'border-indigo-500/50', 
    text: 'text-indigo-400',
    indicator: 'bg-indigo-400'
  },
  red: { 
    background: 'bg-gradient-to-br from-red-500/20 to-red-500/5', 
    border: 'border-red-500/50', 
    text: 'text-red-400',
    indicator: 'bg-red-400'
  },
}

// 백엔드에서 실제로 보내는 데이터 구조
type BackendStatusMessage = {
  id: number      // robotId
  status: string  // 상태값 (string)
}

// 프론트엔드에서 사용할 데이터 구조 (현재는 사용하지 않지만 향후 확장용)
// type StatusMessage = {
//   robotId: number
//   status: RobotState
//   ts: number
// }

// 상태별 메시지 매핑
const stateMessages: Record<RobotState, string> = {
  IDLE: '대기중',
  HEART: '사랑해',
  HUG: '안아줘',
  HI: '안녕',
  WARMUP: '준비운동',
  ROCK: '바위',
  SCISSORS: '가위',
  PAPER: '보',
  GOOD_MORNING: '좋은 아침',
  GOOD_NIGHT: '잘자',
  ATE_ALL: '배불러',
  HUNGRY: '배고파',
  UNKNOWN: '모르겠어',
}

export default function RobotStateMachine({ robotId = 1 }: { robotId?: number }) {
  const { currentState, setCurrentState } = useRobotState()
  const cardRef = useRef<HTMLDivElement | null>(null)
  const [isHovering, setIsHovering] = useState(false)
  const [anchorRect, setAnchorRect] = useState<DOMRect | null>(null)
  const [stateHistory, setStateHistory] = useState<StateHistory[]>([
    { timestamp: '14:30:12', from: 'IDLE', to: 'HEART', reason: 'STT: "사랑해"' },
    { timestamp: '14:30:45', from: 'HEART', to: 'HI', reason: 'Gesture detected' },
    { timestamp: '14:30:50', from: 'HI', to: 'IDLE', reason: 'Action completed' },
  ])
  const [isConnected, setIsConnected] = useState(false)
  const clientRef = useRef<Client | null>(null)

  // WebSocket 연결 및 구독
  useEffect(() => {
    const WS_URL = process.env.NODE_ENV === 'production' 
      ? 'https://api.buriburi.monster/spring'
      : 'https://api.buriburi.monster/spring'
    
    const socket = new SockJS(`${WS_URL}/ws-stomp`)
    const client = new Client({
      webSocketFactory: () => socket,
      reconnectDelay: 3000,
      onConnect: () => {
        console.log('WebSocket connected')
        setIsConnected(true)
        
        // 로봇 상태 구독
        client.subscribe(`/sub/robot/${robotId}`, (frame) => {
          try {
            // 백엔드 데이터 구조로 파싱
            const backendMessage = JSON.parse(frame.body) as BackendStatusMessage
            // console.log('robot_state: ', backendMessage)

            // 상태값 검증 및 변환
            const statusString = backendMessage.status.toUpperCase()
            const isValidStatus = Object.keys(stateConfig).includes(statusString)
            const newState = isValidStatus ? (statusString as RobotState) : 'UNKNOWN'
            
            // 타임스탬프 생성 (클라이언트에서)
            const timestamp = new Date().toLocaleTimeString()
            const previousState = currentState
            
            // console.log('WebSocket message received:', {
            //   robotId: backendMessage.id,
            //   status: backendMessage.status,
            //   parsedState: newState,
            //   timestamp
            // })
            
            setCurrentState(newState)
            
            if (previousState !== newState) {
              setStateHistory(prev => [
                { 
                  timestamp, 
                  from: previousState, 
                  to: newState, 
                  reason: 'Robot status update' 
                },
                ...prev.slice(0, 4)
              ])
            }
          } catch (error) {
            console.error('Error parsing WebSocket message:', error)
          }
        })
      },
      onDisconnect: () => {
        console.log('WebSocket disconnected')
        setIsConnected(false)
      },
      onStompError: (error) => {
        console.error('STOMP error:', error)
        setIsConnected(false)
      }
    })
    
    client.activate()
    clientRef.current = client

    return () => {
      client.deactivate()
      clientRef.current = null
    }
  }, [robotId, currentState])

  const config = stateConfig[currentState]
  const styles = stateStyles[config.color]

  // 호버 중 위치 갱신 (스크롤/리사이즈 대응)
  useEffect(() => {
    if (!isHovering) return
    const updateRect = () => {
      if (cardRef.current) setAnchorRect(cardRef.current.getBoundingClientRect())
    }
    updateRect()
    window.addEventListener('scroll', updateRect, true)
    window.addEventListener('resize', updateRect)
    return () => {
      window.removeEventListener('scroll', updateRect, true)
      window.removeEventListener('resize', updateRect)
    }
  }, [isHovering])

  return (
    <div className="space-y-3 bg-gray-700/40 rounded-2xl p-4">
      <h2 className="text-lg font-semibold text-white mb-4">
      Robot State Machine</h2>
      {/* 현재 상태 */}
      <div
        ref={cardRef}
        onMouseEnter={() => {
          setIsHovering(true)
          if (cardRef.current) setAnchorRect(cardRef.current.getBoundingClientRect())
        }}
        onMouseLeave={() => setIsHovering(false)}
        className={`p-4 ${styles.background} border-2 ${styles.border} rounded-lg relative`}
      >
        <div className="flex items-center justify-between mb-2">
          <span className="text-xs text-gray-400 font-semibold">ROBOT #{robotId} STATE</span>
          <div className="flex items-center gap-2">
            <div className={`w-2 h-2 rounded-full ${
              isConnected ? 'bg-green-400 animate-pulse' : 'bg-red-400'
            }`} />
            <span className="text-xs text-gray-400">
              {isConnected ? 'Connected' : 'Disconnected'}
            </span>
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

        {/* 상태 다이어그램 툴팁 */}
      </div>

      {/* 상태 메시지 */}
      <div className={`p-4 ${styles.background} border-2 ${styles.border} rounded-lg relative`}>
        <div className="flex items-center justify-between mb-2">
          <span className="text-xs text-gray-400 font-semibold">ROBOT #{robotId} MESSAGE</span>
          <div className="flex items-center gap-2">
            <div className={`w-2 h-2 rounded-full ${
              isConnected ? 'bg-green-400 animate-pulse' : 'bg-red-400'
            }`} />
            <span className="text-xs text-gray-400">
              {isConnected ? 'Connected' : 'Disconnected'}
            </span>
          </div>
        </div>

        <div className="flex items-center gap-3">
          <div className="text-4xl">{config.emoji}</div>
          <div>
            <div className={`text-2xl font-bold ${styles.text}`}>{stateMessages[currentState]}</div>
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

      {/* 포털 툴팁 (LeftPanel 경계 밖으로 표시) */}
      <PortalTooltip
        anchorRect={anchorRect}
        visible={isHovering}
        placement="right"
        offset={8}
        className="w-72"
      >
        <RobotDiagram currentState={currentState} />
      </PortalTooltip>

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
    </div>
  )
}
