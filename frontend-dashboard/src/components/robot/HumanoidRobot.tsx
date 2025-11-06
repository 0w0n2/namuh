import { useRef } from 'react'
import { useFrame } from '@react-three/fiber'
import { Group } from 'three'
import RobotArm from './RobotArm'

interface JointAngles {
  joint0: number
  joint1: number
  joint2: number
  joint3: number
  joint4: number
  joint5: number
  gripper: number
}

interface HumanoidRobotProps {
  leftArm?: JointAngles
  rightArm?: JointAngles
}

export default function HumanoidRobot({
  leftArm = { joint0: 90, joint1: 90, joint2: 90, joint3: 90, joint4: 90, joint5: 90, gripper: 0 },
  rightArm = { joint0: 90, joint1: 90, joint2: 90, joint3: 90, joint4: 90, joint5: 90, gripper: 0 }
}: HumanoidRobotProps = {}) {
  const headRef = useRef<Group>(null)
  const torsoRef = useRef<Group>(null)

  // 부드러운 호흡 애니메이션
  useFrame((state) => {
    const t = state.clock.getElapsedTime()

    if (headRef.current) {
      // 머리 좌우 회전
      headRef.current.rotation.y = Math.sin(t * 0.3) * 0.2
    }

    if (torsoRef.current) {
      // 몸통 호흡 효과
      torsoRef.current.scale.y = 1 + Math.sin(t * 0.5) * 0.02
    }
  })

  // 화이트 상체 - 매끈한 쉘
  const whiteTorsoMaterial = {
    color: '#f0f0f0',
    metalness: 0.3,
    roughness: 0.2,
  }

  // 블랙 하체/팔 - 메커니컬
  const blackMaterial = {
    color: '#1a1a1a',
    metalness: 0.6,
    roughness: 0.3,
  }


  return (
    <group position={[0, 0, 0]} scale={[1.5, 1.5, 1.5]}>
      {/* 베이스 플랫폼 - 블랙 */}
      <mesh position={[0, 0.2, 0]}>
        <cylinderGeometry args={[1.2, 1.4, 0.3, 32]} />
        <meshStandardMaterial {...blackMaterial} />
      </mesh>

      {/* 몸통 */}
      <group ref={torsoRef} position={[0, 2.5, 0]}>
        {/* 하체 연결부 - 블랙 */}
        <mesh position={[0, -1.8, 0]}>
          <cylinderGeometry args={[0.5, 0.7, 1, 16]} />
          <meshStandardMaterial {...blackMaterial} />
        </mesh>

        {/* 골반/복부 - 블랙 */}
        <mesh position={[0, -0.8, 0]}>
          <boxGeometry args={[1.4, 1, 0.8]} />
          <meshStandardMaterial {...blackMaterial} />
        </mesh>

        {/* 가슴 - 화이트 매끈한 쉘 (약간 볼록) */}
        <mesh position={[0, 0.4, 0]} scale={[1, 1, 1.1]}>
          <boxGeometry args={[1.8, 1.6, 1]} />
          <meshStandardMaterial {...whiteTorsoMaterial} />
        </mesh>

        {/* 목 - 블랙 */}
        <mesh position={[0, 1.4, 0]}>
          <cylinderGeometry args={[0.3, 0.35, 0.5, 16]} />
          <meshStandardMaterial {...blackMaterial} />
        </mesh>

        {/* 머리 */}
        <group ref={headRef} position={[0, 2, 0]}>
          {/* 머리 메인 - 블랙, 매끈한 헬멧 */}
          <mesh>
            <sphereGeometry args={[0.65, 32, 32]} />
            <meshStandardMaterial {...blackMaterial} />
          </mesh>
        </group>

        {/* 왼팔 - 허수아비 포즈 */}
        <group position={[-1.2, 0.9, 0]} rotation={[0, 0, Math.PI / 2]} scale={[0.8, 0.8, 0.8]}>
          <RobotArm {...leftArm} />
        </group>

        {/* 오른팔 - 허수아비 포즈 */}
        <group position={[1.2, 0.9, 0]} rotation={[0, 0, -Math.PI / 2]} scale={[-0.8, 0.8, 0.8]}>
          <RobotArm {...rightArm} />
        </group>
      </group>
    </group>
  )
}
