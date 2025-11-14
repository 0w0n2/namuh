import { Canvas } from '@react-three/fiber'
import { OrbitControls, Grid, PerspectiveCamera } from '@react-three/drei'
import { EffectComposer, Bloom } from '@react-three/postprocessing'
import HumanoidRobot from '../robot/HumanoidRobot'

import { JointAngles } from '../types/robot'

interface Scene3DProps {
  leftArm?: JointAngles
  rightArm?: JointAngles
}

function GridFloor() {
  return (
    <Grid
      args={[50, 50]}
      cellSize={1}
      cellThickness={1}
      cellColor="#00f0ff"
      sectionSize={5}
      sectionThickness={1.5}
      sectionColor="#8b5cf6"
      fadeDistance={50}
      fadeStrength={1}
      followCamera={false}
      infiniteGrid={true}
    />
  )
}

interface CentralObjectProps {
  leftArm?: JointAngles
  rightArm?: JointAngles
}

function CentralObject({ leftArm, rightArm }: CentralObjectProps) {
  return (
    <group>
      {/* 중앙 휴머노이드 로봇 */}
      <HumanoidRobot leftArm={leftArm} rightArm={rightArm} />
    </group>
  )
}

export default function Scene3D({ leftArm, rightArm }: Scene3DProps) {
  return (
    <div className="w-full h-full">
      <Canvas>
        <PerspectiveCamera makeDefault position={[6, 5, 6]} fov={45} />

        {/* 조명 */}
        <ambientLight intensity={0.2} />
        <pointLight position={[10, 10, 10]} intensity={1} color="#00f0ff" />
        <pointLight position={[-10, 5, -10]} intensity={0.5} color="#8b5cf6" />

        {/* 3D 객체들 */}
        <GridFloor />
        <CentralObject leftArm={leftArm} rightArm={rightArm} />

        {/* 컨트롤 */}
        <OrbitControls
          enableDamping
          dampingFactor={0.05}
          minDistance={3}
          maxDistance={25}
          maxPolarAngle={Math.PI / 2}
        />

        {/* 포스트 프로세싱 (글로우 효과) */}
        <EffectComposer>
          <Bloom
            intensity={0.5}
            luminanceThreshold={0.2}
            luminanceSmoothing={0.9}
          />
        </EffectComposer>
      </Canvas>
    </div>
  )
}
