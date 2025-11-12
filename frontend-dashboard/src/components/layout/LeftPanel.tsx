import RobotStateMachine from '../robot/RobotStateMachine'
import VoiceMonitor from '../voice/VoiceMonitor'
import RobotArmController from '../robot/RobotArmController'
import SystemStatus from '../monitoring/SystemStatus'
import TodayStatistics from '../monitoring/TodayStatistics'
import QuickActionButtons from '../ui/QuickActionButtons'
import { JointAngles } from '../types/robot'
import { useMqttRobot } from '../../hooks/useMqttRobot'

interface LeftPanelProps {
  // MQTT 연결로 로봇 상태를 받으므로 props 불필요
}

export default function LeftPanel({}: LeftPanelProps) {
  const { leftArm, rightArm, connectionStatus } = useMqttRobot()
  return (
    <div className="absolute top-16 left-0 bottom-0 w-96 bg-black/40 backdrop-blur-md border-r border-cyan-500/30 z-10 overflow-y-auto">
      <div className="p-6">
        {/* System Status */}
        <h2 className="text-lg font-semibold text-cyan-400 mb-4">System Status</h2>
        <div className="mb-8">
          <SystemStatus />
        </div>

        {/* Voice Monitor (STT/TTS) */}
        <h2 className="text-lg font-semibold text-cyan-400 mb-4">Voice Monitor</h2>
        <div className="mb-8">
          <VoiceMonitor />
        </div>

        {/* Robot State Machine */}
        <h2 className="text-lg font-semibold text-cyan-400 mb-4">Robot State Machine</h2>
        <div className="mb-8">
          <RobotStateMachine />
        </div>

        {/* Robot Arm Status */}
        <h2 className="text-lg font-semibold text-cyan-400 mb-4">Robot Arm Status</h2>
        <div className="mb-8">
          <RobotArmController
            leftArm={leftArm}
            rightArm={rightArm}
            connectionStatus={connectionStatus}
          />
        </div>

        {/* Today's Statistics */}
        <h2 className="text-lg font-semibold text-cyan-400 mb-4">Today's Statistics</h2>
        <div className="mb-8">
          <TodayStatistics />
        </div>

        {/* Quick Actions */}
        <h2 className="text-lg font-semibold text-cyan-400 mb-4">Quick Actions</h2>
        <QuickActionButtons />
      </div>
    </div>
  )
}