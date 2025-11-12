import Scene3D from '../3d/Scene3D'
import TopPanel from './TopPanel'
import LeftPanel from './LeftPanel'
import RightPanel from './RightPanel'
import RobotPOV from '../monitoring/RobotPOV'
import { useState } from 'react'
import { useMqttRobot } from '../../hooks/useMqttRobot'

export default function Dashboard() {
  const { leftArm, rightArm } = useMqttRobot()
  const [isRobotModalOpen, setIsRobotModalOpen] = useState(false)

  return (
    <div className="w-full h-screen bg-black">      

      {/* UI 패널들 */}
      <TopPanel />
      <LeftPanel />
      <RightPanel />

      {/* 중앙 콘텐츠 영역 */}
      <div className="absolute top-16 left-96 right-80 bottom-0 p-4">
        {/* 3D 로봇 모델 (전체 영역) */}
        <div className="w-full h-full bg-black border border-cyan-500/30 rounded relative overflow-hidden">
          <div className="absolute inset-0">
            <Scene3D leftArm={leftArm} rightArm={rightArm} />
          </div>
          {/* 레이블 */}
          <div className="absolute top-2 left-2 bg-black/70 px-3 py-1 rounded text-xs text-cyan-400 font-bold z-10">
            ROBOT STATUS - 3D VIEW
          </div>
        </div>
      </div>

      {/* Robot POV Modal */}
      {isRobotModalOpen && (
        <div
          className="fixed inset-0 z-50 bg-black/80 flex items-center justify-center p-4"
          onClick={() => setIsRobotModalOpen(false)}
        >
          <div
            className="relative w-[90vw] max-w-6xl h-[80vh] bg-black border border-cyan-500/30 rounded overflow-hidden"
            onClick={(e) => e.stopPropagation()}
          >
            {/* <button
              className="absolute top-3 right-3 z-10 px-3 py-1.5 bg-black/60 border border-cyan-500/40 rounded text-cyan-200 text-sm hover:bg-black/80"
              onClick={() => setIsRobotModalOpen(false)}
            >
              닫기
            </button> */}
            <RobotPOV />
          </div>
        </div>
      )}
    </div>
  )
}
