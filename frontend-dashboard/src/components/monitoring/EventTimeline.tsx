import { useState, useEffect } from 'react'

type EventType = 'STT' | 'STATE' | 'ACTION' | 'TTS' | 'AI' | 'VIDEO' | 'API' | 'ERROR'

interface TimelineEvent {
  timestamp: string
  type: EventType
  message: string
  details?: string
}

const eventTypeConfig: Record<EventType, {
  color: string
  icon: string
  label: string
  borderClass: string
  buttonBorderClass: string
  bgClass: string
  bgHoverClass: string
  textClass: string
  tagBgClass: string
}> = {
  STT: {
    color: 'cyan',
    icon: '',
    label: 'Speech-to-Text',
    borderClass: 'border-cyan-500',
    buttonBorderClass: 'border-cyan-500/50',
    bgClass: 'bg-gradient-to-r from-cyan-500/10 to-transparent',
    bgHoverClass: 'hover:from-cyan-500/20',
    textClass: 'text-cyan-400',
    tagBgClass: 'bg-cyan-500/20'
  },
  STATE: {
    color: 'purple',
    icon: '',
    label: 'State Change',
    borderClass: 'border-purple-500',
    buttonBorderClass: 'border-purple-500/50',
    bgClass: 'bg-gradient-to-r from-purple-500/10 to-transparent',
    bgHoverClass: 'hover:from-purple-500/20',
    textClass: 'text-purple-400',
    tagBgClass: 'bg-purple-500/20'
  },
  ACTION: {
    color: 'green',
    icon: '',
    label: 'Robot Action',
    borderClass: 'border-green-500',
    buttonBorderClass: 'border-green-500/50',
    bgClass: 'bg-gradient-to-r from-green-500/10 to-transparent',
    bgHoverClass: 'hover:from-green-500/20',
    textClass: 'text-green-400',
    tagBgClass: 'bg-green-500/20'
  },
  TTS: {
    color: 'blue',
    icon: '',
    label: 'Text-to-Speech',
    borderClass: 'border-blue-500',
    buttonBorderClass: 'border-blue-500/50',
    bgClass: 'bg-gradient-to-r from-blue-500/10 to-transparent',
    bgHoverClass: 'hover:from-blue-500/20',
    textClass: 'text-blue-400',
    tagBgClass: 'bg-blue-500/20'
  },
  AI: {
    color: 'pink',
    icon: '',
    label: 'AI Inference',
    borderClass: 'border-pink-500',
    buttonBorderClass: 'border-pink-500/50',
    bgClass: 'bg-gradient-to-r from-pink-500/10 to-transparent',
    bgHoverClass: 'hover:from-pink-500/20',
    textClass: 'text-pink-400',
    tagBgClass: 'bg-pink-500/20'
  },
  VIDEO: {
    color: 'orange',
    icon: '',
    label: 'Video',
    borderClass: 'border-orange-500',
    buttonBorderClass: 'border-orange-500/50',
    bgClass: 'bg-gradient-to-r from-orange-500/10 to-transparent',
    bgHoverClass: 'hover:from-orange-500/20',
    textClass: 'text-orange-400',
    tagBgClass: 'bg-orange-500/20'
  },
  API: {
    color: 'teal',
    icon: '',
    label: 'API Call',
    borderClass: 'border-teal-500',
    buttonBorderClass: 'border-teal-500/50',
    bgClass: 'bg-gradient-to-r from-teal-500/10 to-transparent',
    bgHoverClass: 'hover:from-teal-500/20',
    textClass: 'text-teal-400',
    tagBgClass: 'bg-teal-500/20'
  },
  ERROR: {
    color: 'red',
    icon: '',
    label: 'Error',
    borderClass: 'border-red-500',
    buttonBorderClass: 'border-red-500/50',
    bgClass: 'bg-gradient-to-r from-red-500/10 to-transparent',
    bgHoverClass: 'hover:from-red-500/20',
    textClass: 'text-red-400',
    tagBgClass: 'bg-red-500/20'
  },
}

export default function EventTimeline() {
  const [events, setEvents] = useState<TimelineEvent[]>([
    { timestamp: '14:32:51', type: 'VIDEO', message: 'Clip saved (10s)', details: 'smile_20250101_143251.mp4' },
    { timestamp: '14:32:51', type: 'AI', message: 'Smile detected (96.5%)', details: 'confidence: 96.5%, duration: 3.2s' },
    { timestamp: '14:32:50', type: 'STATE', message: 'HEART → IDLE', details: 'Action completed' },
    { timestamp: '14:32:48', type: 'TTS', message: '"사랑해" playing', details: 'duration: 1.2s' },
    { timestamp: '14:32:46', type: 'ACTION', message: 'Heart gesture started', details: 'progress: 0% → 100%' },
    { timestamp: '14:32:45', type: 'STATE', message: 'IDLE → HEART', details: 'triggered by STT' },
    { timestamp: '14:32:45', type: 'STT', message: '"사랑해" detected', details: 'confidence: 96.5%' },
    { timestamp: '14:30:12', type: 'API', message: 'POST /api/robot/state → 200 OK', details: 'latency: 12ms' },
  ])

  const [filter, setFilter] = useState<EventType | 'ALL'>('ALL')
  const [autoScroll, setAutoScroll] = useState(true)

  // 시뮬레이션: 새 이벤트 추가
  useEffect(() => {
    const eventTypes: EventType[] = ['STT', 'STATE', 'ACTION', 'TTS', 'AI', 'VIDEO', 'API']
    const messages: Record<EventType, string[]> = {
      STT: ['"안녕" detected', '"사랑해" detected', '"안아줘" detected'],
      STATE: ['IDLE → WORKING', 'WORKING → HEART', 'HEART → IDLE'],
      ACTION: ['Heart gesture started', 'Hug action started', 'Wave gesture started'],
      TTS: ['"안녕" playing', '"사랑해" playing', '"재밌겠다!" playing'],
      AI: ['Smile detected (94.2%)', 'Hand gesture recognized', 'Face tracking active'],
      VIDEO: ['Clip saved (10s)', 'Recording started', 'Recording stopped'],
      API: ['POST /api/clips → 200 OK', 'GET /api/state → 200 OK', 'POST /api/stt → 200 OK'],
      ERROR: ['Connection timeout', 'STT service unavailable']
    }

    const interval = setInterval(() => {
      const type = eventTypes[Math.floor(Math.random() * eventTypes.length)]
      const messageList = messages[type]
      const message = messageList[Math.floor(Math.random() * messageList.length)]
      const now = new Date().toLocaleTimeString()

      setEvents(prev => [
        { timestamp: now, type, message, details: 'Auto-generated event' },
        ...prev.slice(0, 19) // Keep last 20 events
      ])
    }, 5000)

    return () => clearInterval(interval)
  }, [])

  const filteredEvents = filter === 'ALL' ? events : events.filter(e => e.type === filter)

  return (
    <div className="bg-black/40 border border-cyan-500/20 rounded">
      {/* Header */}
      <div className="p-3 border-b border-cyan-500/20">
        <div className="flex items-center justify-between mb-2">
          <div className="text-sm font-semibold text-cyan-400">EVENT TIMELINE</div>
          <div className="flex items-center gap-2">
            <button
              onClick={() => setAutoScroll(!autoScroll)}
              className={`text-xs px-2 py-1 rounded transition-all ${
                autoScroll
                  ? 'bg-green-500/20 text-green-400 border border-green-500/50'
                  : 'bg-gray-500/20 text-gray-400 border border-gray-500/50'
              }`}
            >
              {autoScroll ? 'Auto-scroll ON' : 'Auto-scroll OFF'}
            </button>
          </div>
        </div>

        {/* Filter buttons */}
        <div className="flex flex-wrap gap-1">
          <button
            onClick={() => setFilter('ALL')}
            className={`text-xs px-2 py-1 rounded transition-all ${
              filter === 'ALL'
                ? 'bg-cyan-500/30 text-cyan-400 border border-cyan-500/50'
                : 'bg-black/40 text-gray-500 border border-gray-700/50 hover:border-gray-500/50'
            }`}
          >
            ALL
          </button>
          {Object.entries(eventTypeConfig).map(([type, config]) => (
            <button
              key={type}
              onClick={() => setFilter(type as EventType)}
              className={`text-xs px-2 py-1 rounded transition-all border ${
                filter === type
                  ? `${config.tagBgClass} ${config.textClass} ${config.buttonBorderClass}`
                  : 'bg-black/40 text-gray-500 border-gray-700/50 hover:border-gray-500/50'
              }`}
            >
              {type}
            </button>
          ))}
        </div>
      </div>

      {/* Timeline */}
      <div className="p-3 space-y-2 max-h-[500px] overflow-y-auto">
        {filteredEvents.length === 0 ? (
          <div className="text-center text-gray-600 text-xs italic py-8">
            No events to display
          </div>
        ) : (
          filteredEvents.map((event, index) => {
            const config = eventTypeConfig[event.type]

            return (
              <div
                key={index}
                className={`group p-2 border-l-2 ${config.borderClass} ${config.bgClass} rounded ${config.bgHoverClass} transition-all cursor-pointer`}
              >
                <div className="flex items-start gap-2">
                  <div className="flex-1 min-w-0">
                    <div className="flex items-center justify-between gap-2 mb-1">
                      <div className="flex items-center gap-2">
                        <span className={`text-xs px-1.5 py-0.5 ${config.tagBgClass} ${config.textClass} rounded font-mono`}>
                          {event.type}
                        </span>
                        <span className="text-xs text-gray-500 font-mono">{event.timestamp}</span>
                      </div>
                    </div>
                    <div className="text-sm text-white font-medium mb-1">{event.message}</div>
                    {event.details && (
                      <div className="text-xs text-gray-500 italic group-hover:text-gray-400 transition-colors">
                        {event.details}
                      </div>
                    )}
                  </div>
                </div>
              </div>
            )
          })
        )}
      </div>

      {/* Footer */}
      <div className="p-2 border-t border-cyan-500/20 text-center">
        <div className="text-xs text-gray-500">
          Showing {filteredEvents.length} of {events.length} events
        </div>
      </div>
    </div>
  )
}
