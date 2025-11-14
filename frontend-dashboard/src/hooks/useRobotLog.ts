import { useCallback } from 'react'

const LOG_KEY = 'LOG'

export interface RobotLogEntry {
  type: string
  ts: string | number
  rb_command: string
  sound: string
}

interface RobotLogInput {
  type: string
  ts: string | number
  rb_command: string
}

const commandToState: Record<string, string> = {
  make_heart: '사랑해',
  make_hug: '안아줄게',
  make_hi: '안녕?',
  warm_up: '시작할게',
  make_rock: '바위',
  make_scissors: '가위',
  make_paper: '보',
  good_morning: '좋은아침~',
  good_night: '잘자~',
  ate_all: '이 닦을 시간이야~',
  hungry: '배고프다 밥먹을 시간이야!',
}

// MQTT.type → 저장될 타입
const typeToMessage: Record<string, string> = {
  command: '동작시작',
  joint_state: '동작중',
  result: '동작완료',
  error: '에러',
}

function getMappedType(type: string): string {
  return typeToMessage[type] ?? type
}

function getSound(command: string): string {
  return commandToState[command] ?? '모르는 명령이야...'
}

function getStoredLogs(): RobotLogEntry[] {
  try {
    const raw = localStorage.getItem(LOG_KEY)
    if (!raw) return []
    const parsed = JSON.parse(raw)
    return Array.isArray(parsed) ? parsed : []
  } catch {
    return []
  }
}

export function useRobotLog(maxLogs: number = 20) {
  const appendLog = useCallback(
    (entry: RobotLogInput) => {
      const { type, ts, rb_command } = entry

      // 기본 로그 저장
      const baseLog: RobotLogEntry = {
        type: getMappedType(type), // 동작시작
        ts,
        rb_command,
        sound: getSound(rb_command),
      }

      const prevLogs = getStoredLogs()
      let logs: RobotLogEntry[] = [...prevLogs, baseLog]

      // 저장 개수 제한
      if (logs.length > maxLogs) {
        logs = logs.slice(logs.length - maxLogs)
      }

      localStorage.setItem(LOG_KEY, JSON.stringify(logs))

      // ⭐ command 일 때 1초 뒤 "동작중" 저장
      if (type === 'command') {
        setTimeout(() => {
          const runningLog: RobotLogEntry = {
            ...baseLog,
            type: getMappedType('joint_state'), // "동작중"
          }

          const prev = getStoredLogs()
          let updated = [...prev, runningLog]

          if (updated.length > maxLogs) {
            updated = updated.slice(updated.length - maxLogs)
          }

          localStorage.setItem(LOG_KEY, JSON.stringify(updated))
        }, 1000) // ⬅️ 1초(1000ms) 뒤 실행
      }
    },
    [maxLogs]
  )

  const getLogs = useCallback(() => getStoredLogs(), [])
  const clearLogs = useCallback(() => localStorage.removeItem(LOG_KEY), [])

  return { appendLog, getLogs, clearLogs }
}
