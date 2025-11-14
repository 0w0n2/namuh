export default function RobotPOV() {
  return (
    <div className="w-full h-full bg-black border border-cyan-500/30 rounded relative overflow-hidden">
      {/* Robot POV 이미지 */}
      <img
        src="/robot-pov.png"
        alt="Robot POV Camera"
        className="w-full h-full object-cover"
      />

      {/* REC 표시등 */}
      <div className="absolute top-4 left-4 flex items-center gap-2 bg-black/70 px-3 py-2 rounded">
        <div className="w-3 h-3 rounded-full bg-red-500 animate-pulse" />
        <span className="text-red-400 text-sm font-bold">REC</span>
      </div>

      {/* 타임스탬프 */}
      <div className="absolute top-4 right-4 bg-black/70 px-3 py-2 rounded font-mono text-cyan-400 text-sm">
        {new Date().toLocaleTimeString()}
      </div>

      {/* 하단 정보 바 */}
      <div className="absolute bottom-0 left-0 right-0 bg-black/80 p-3 border-t border-cyan-500/30">
        <div className="flex items-center justify-between text-xs">
          <div className="flex items-center gap-4">
            <span className="text-gray-400">Resolution: <span className="text-cyan-400">1920x1080</span></span>
            <span className="text-gray-400">FPS: <span className="text-green-400">30</span></span>
            <span className="text-gray-400">Bitrate: <span className="text-cyan-400">5.2 Mbps</span></span>
          </div>
          <div className="flex items-center gap-2">
            <span className="text-gray-400">AI Model:</span>
            <span className="px-2 py-0.5 bg-cyan-500/20 text-cyan-400 rounded">Active</span>
          </div>
        </div>
      </div>

      {/* 그리드 오버레이 (미래지향적 느낌) */}
      <div className="absolute inset-0 pointer-events-none opacity-10">
        <div className="w-full h-full" style={{
          backgroundImage: 'linear-gradient(#00f0ff 1px, transparent 1px), linear-gradient(90deg, #00f0ff 1px, transparent 1px)',
          backgroundSize: '50px 50px'
        }} />
      </div>
    </div>
  )
}
