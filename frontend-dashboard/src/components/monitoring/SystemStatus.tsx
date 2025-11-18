import {useState, useEffect} from 'react'

// Recording 웨이브폼 애니메이션
function RecordingStatus() {
  const NUM_BARS = 12
  const [barData, setBarData] = useState(Array(NUM_BARS).fill(0))
  const [isConnected, setIsConnected] = useState(false)

  useEffect(() => {
    const SERVER_URI = import.meta.env.VITE_RASPBERRY_URI
    let socket: WebSocket | null = null
    let reconnectTimeout: NodeJS.Timeout | null = null

    const connect = () => {
      socket = new WebSocket(`ws://${SERVER_URI}`)

      socket.onopen = () => {
        console.log("WebSocket connected")
        setIsConnected(true)
      }

      socket.onmessage = (event) => {
        try {
          const message = JSON.parse(event.data)

          if (message.type === "waveform" && message.samples) {
            const audioData = message.samples
            const dataLength = audioData.length

            const newBarData = Array(NUM_BARS).fill(0)
            const samplePerBar = Math.floor(dataLength / NUM_BARS)

            for (let i = 0; i < NUM_BARS; i++) {
              let peak = 0
              const startIndex = i * samplePerBar
              const endIndex = (i + 1) * samplePerBar

              for (let j = startIndex; j < endIndex; j++) {
                const absVal = Math.abs(audioData[j] || 0)
                if (absVal > peak) {
                  peak = absVal
                }
              }
              newBarData[i] = peak
            }

            setBarData(newBarData)
          }
        } catch (error) {
          console.error("Error parsing WebSocket message:", error)
        }
      }

      socket.onclose = () => {
        console.log("WebSocket closed, attempting reconnect...")
        setIsConnected(false)
        reconnectTimeout = setTimeout(connect, 3000)
      }

      socket.onerror = (error) => {
        console.error("WebSocket error:", error)
        setIsConnected(false)
      }
    }

    connect()

    return () => {
      if (reconnectTimeout) clearTimeout(reconnectTimeout)
      if (socket) socket.close()
    }
  }, [])

  return (
    <div className="p-3 bg-black/40 border border-red-500/20 rounded hover:border-red-500/40 transition-all">
      <div className="flex items-center justify-between mb-2">
        <div className="flex items-center gap-2">
          <div className={`w-2 h-2 rounded-full ${isConnected ? 'bg-red-500 animate-pulse' : 'bg-gray-500'}`}/>
          <span className="text-sm text-gray-400">Recording</span>
        </div>
        <span className={`text-md font-bold ${isConnected ? 'text-red-400' : 'text-gray-500'}`}>
          {isConnected ? 'Active' : 'Disconnected'}
        </span>
      </div>

      <div className="relative h-8 bg-black/60 rounded flex items-center justify-around px-1 gap-0.5">
        {barData.map((value, i) => (
          <div
            key={i}
            className="w-1 bg-red-400 rounded-full"
            style={{
              height: `${Math.max(4, value * 30)}px`,
              opacity: isConnected ? 0.6 + value * 0.4 : 0.2,
              transition: 'height 0.05s ease-out',
              boxShadow: isConnected ? '0 0 4px rgba(248, 113, 113, 0.6)' : 'none'
            }}
          />
        ))}
      </div>

      <div className="text-sm text-gray-500 mt-1 pl-1">2h 34m</div>
    </div>
  )
}

// AI 모델 상태
function AIModelStatus() {
  return (
    <div className="p-3 bg-black/40 border border-blue-500/20 rounded hover:border-blue-500/40 transition-all">
      <div className="flex items-center justify-between mb-2">
        <div className="flex items-center gap-2">
          <div className="w-2 h-2 rounded-full bg-blue-500"/>
          <span className="text-sm text-gray-400">AI Model</span>
        </div>
        <span className="text-md font-bold text-blue-400">Running</span>
      </div>
      <div className="text-sm text-gray-500">
        <div>Model: v2.1.0</div>
        <div>Inference: 12ms avg</div>
      </div>
    </div>
  )
}

// 연결 상태
function ConnectionStatus() {
  return (
    <div className="p-3 bg-black/40 border border-green-500/20 rounded hover:border-green-500/40 transition-all">
      <div className="flex items-center justify-between mb-2">
        <div className="flex items-center gap-2">
          <div className="w-2 h-2 rounded-full bg-green-500"/>
          <span className="text-sm text-gray-400">Connection</span>
        </div>
        <span className="text-md font-bold text-green-400">Stable</span>
      </div>
      <div className="text-sm text-gray-500">
        <div>Latency: 24ms</div>
        <div>Signal: 94.4%</div>
      </div>
    </div>
  )
}

export default function SystemStatus() {
  return (
    <div className="space-y-3">
      <h2 className="text-md font-semibold text-white mb-4">SYSTEM STATUS</h2>
      <RecordingStatus/>
      <AIModelStatus/>
      <ConnectionStatus/>
    </div>
  )
}