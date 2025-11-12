import Scene3D from '../3d/Scene3D'
import RobotPOV from '../monitoring/RobotPOV'
import TopPanel from './TopPanel'
import LeftPanel from './LeftPanel'
import RightPanel from './RightPanel'
import { useMqttRobot } from '../../hooks/useMqttRobot'

export default function Dashboard() {
  const { leftArm, rightArm } = useMqttRobot()

  return (
    <div className="w-full h-screen bg-black relative overflow-hidden">
      {/* 배경 */}
      <div className="absolute inset-0 bg-gradient-to-br from-gray-900 via-black to-gray-900" />

      {/* UI 패널들 */}
      <TopPanel />
      <LeftPanel />
      <RightPanel />

      {/* 중앙 콘텐츠 영역 */}
      <div className="absolute top-16 left-96 right-80 bottom-0 p-4">
        <div className="w-full h-full flex flex-col gap-4">
          {/* 상단: 로봇 POV (50%) */}
          <div className="flex-[5] min-h-0">
            <RobotPOV />
          </div>

          {/* 하단: 3D 로봇 모델 (50%) */}
          <div className="flex-[5] min-h-0 bg-black border border-cyan-500/30 rounded relative overflow-hidden">
            <div className="absolute inset-0">
              <Scene3D leftArm={leftArm} rightArm={rightArm} />
            </div>
            {/* 레이블 */}
            <div className="absolute top-2 left-2 bg-black/70 px-3 py-1 rounded text-xs text-cyan-400 font-bold z-10">
              ROBOT STATUS - 3D VIEW
            </div>
          </div>
        </div>
      </div>
    </div>
  )
}
