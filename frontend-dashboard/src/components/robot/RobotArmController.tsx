interface RobotArmControllerProps {
  leftArm: {
    joint0: number
    joint1: number
    joint2: number
    joint3: number
    joint4: number
    gripper: number
  }
  rightArm: {
    joint0: number
    joint1: number
    joint2: number
    joint3: number
    joint4: number
    gripper: number
  }
  onLeftArmChange: (joint: string, value: number) => void
  onRightArmChange: (joint: string, value: number) => void
}

export default function RobotArmController({
  leftArm,
  rightArm,
  onLeftArmChange,
  onRightArmChange
}: RobotArmControllerProps) {
  const joints = [
    { key: 'joint0', label: 'Joint 0 (Base)' },
    { key: 'joint1', label: 'Joint 1 (Shoulder)' },
    { key: 'joint2', label: 'Joint 2 (Elbow)' },
    { key: 'joint3', label: 'Joint 3 (Wrist 1)' },
    { key: 'joint4', label: 'Joint 4 (Wrist 2)' },
    { key: 'gripper', label: 'Gripper' }
  ]

  return (
    <div className="space-y-4">
      {/* Left Arm Controls */}
      <div className="bg-black/40 border border-cyan-500/20 rounded p-4">
        <h3 className="text-sm font-semibold text-cyan-400 mb-3">Left Arm</h3>
        <div className="space-y-3">
          {joints.map(({ key, label }) => (
            <div key={`left-${key}`}>
              <div className="flex items-center justify-between mb-1">
                <label className="text-xs text-gray-400">{label}</label>
                <span className="text-xs text-cyan-400 font-mono">
                  {leftArm[key as keyof typeof leftArm]}°
                </span>
              </div>
              <input
                type="range"
                min="0"
                max="180"
                value={leftArm[key as keyof typeof leftArm]}
                onChange={(e) => onLeftArmChange(key, Number(e.target.value))}
                className="w-full h-2 bg-black/60 rounded-lg appearance-none cursor-pointer accent-cyan-500"
              />
            </div>
          ))}
        </div>
      </div>

      {/* Right Arm Controls */}
      <div className="bg-black/40 border border-purple-500/20 rounded p-4">
        <h3 className="text-sm font-semibold text-purple-400 mb-3">Right Arm</h3>
        <div className="space-y-3">
          {joints.map(({ key, label }) => (
            <div key={`right-${key}`}>
              <div className="flex items-center justify-between mb-1">
                <label className="text-xs text-gray-400">{label}</label>
                <span className="text-xs text-purple-400 font-mono">
                  {rightArm[key as keyof typeof rightArm]}°
                </span>
              </div>
              <input
                type="range"
                min="0"
                max="180"
                value={rightArm[key as keyof typeof rightArm]}
                onChange={(e) => onRightArmChange(key, Number(e.target.value))}
                className="w-full h-2 bg-black/60 rounded-lg appearance-none cursor-pointer accent-purple-500"
              />
            </div>
          ))}
        </div>
      </div>
    </div>
  )
}
