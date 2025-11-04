import { useState, useEffect } from 'react'

export default function TopPanel() {
  const [time, setTime] = useState(new Date())

  useEffect(() => {
    const timer = setInterval(() => {
      setTime(new Date())
    }, 1000)
    return () => clearInterval(timer)
  }, [])

  return (
    <div className="absolute top-0 left-0 right-0 h-16 bg-black/50 backdrop-blur-md border-b border-cyan-500/30 z-20">
      <div className="h-full flex items-center justify-between px-6">
        <div className="flex items-center gap-4">
          <h1 className="text-2xl font-bold text-cyan-400">Humanoid Robot Monitoring System</h1>
        </div>

        <div className="flex items-center gap-6">
          {/* 시스템 상태 */}
          <div className="flex items-center gap-2">
            <div className="w-2 h-2 rounded-full bg-green-400 animate-pulse" />
            <span className="text-xs text-gray-400">System Online</span>
          </div>

          <div className="flex items-center gap-2">
            <div className="w-2 h-2 rounded-full bg-red-500 animate-pulse" />
            <span className="text-xs text-gray-400">Recording</span>
          </div>

          <div className="flex items-center gap-2">
            <div className="w-2 h-2 rounded-full bg-cyan-400" />
            <span className="text-xs text-gray-400">AI Active</span>
          </div>

          <div className="text-sm text-cyan-400 font-mono">
            {time.toLocaleTimeString()}
          </div>
        </div>
      </div>
    </div>
  )
}
