import { useRef, Suspense } from 'react'
import { useFrame } from '@react-three/fiber'
import { Group } from 'three'
import RobotArm from './RobotArm'
import STLModel from './STLModel'
import { JointAngles } from '../types/robot'

interface HumanoidRobotProps {
  leftArm?: JointAngles
  rightArm?: JointAngles
  waistRotationY?: number
  waistRotationX?: number
  neckRotationY?: number
  neckRotationX?: number
  robotState?: string
}

export default function HumanoidRobot({
  leftArm = { joint0: 90, joint1: 90, joint2: 90, joint3: 90, joint4: 90, joint5: 90, gripper: 0 },
  rightArm = { joint0: 90, joint1: 90, joint2: 90, joint3: 90, joint4: 90, joint5: 90, gripper: 0 },
  waistRotationY = 0,
  waistRotationX = 0,
  neckRotationY = 0,
  neckRotationX = 0,
  robotState = 'IDLE'
}: HumanoidRobotProps = {}) {
  const headRef = useRef<Group>(null)
  const torsoRef = useRef<Group>(null)

  // IDLE 상태일 때 오른팔 첫 번째와 다섯 번째 관절을 아래로 내리기
  const adjustedRightArm = robotState === 'IDLE' ? {
    ...rightArm,
    joint0: rightArm.joint0 + 180,  // 베이스에 180도 추가 (아래쪽으로)
    joint4: rightArm.joint4 + 180   // 손목에 180도 추가 (아래쪽으로)
  } : rightArm

  // 디버깅용 로그
  // console.log('Robot State:', robotState)
  // console.log('Original rightArm:', rightArm)
  // console.log('Adjusted rightArm:', adjustedRightArm)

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

  // 네온 시안 와이어프레임 머티리얼
  const neonMaterial = {
    color: '#00f0ff',
    wireframe: true,
    transparent: true,
    opacity: 0.8,
  }

  // 네온 옐로우 와이어프레임 머티리얼
  const neonYellowMaterial = {
    color: '#ffff00',
    wireframe: true,
    transparent: true,
    opacity: 0.8,
  }


  return (
    <group position={[0, 0, 0]} scale={[1.5, 1.5, 1.5]} rotation={[0, Math.PI, 0]}>
      {/* 베이스 플랫폼 - 네온 */}
      <mesh position={[0, 0.2, 0]}>
        <cylinderGeometry args={[1.2, 1.4, 0.3, 32]} />
        <meshBasicMaterial {...neonMaterial} />
      </mesh>

      {/* 하체 연결부 - 네온 */}
      <mesh position={[0, 0.7, 0]}>
        <cylinderGeometry args={[0.5, 0.7, 1, 16]} />
        <meshBasicMaterial {...neonMaterial} />
      </mesh>

      {/* 골반/복부 - 네온 */}
      <mesh position={[0, 1.7, 0]}>
        <boxGeometry args={[1.4, 1, 0.8]} />
        <meshBasicMaterial {...neonMaterial} />
      </mesh>

      {/* ========== 허리 관절 시스템 ========== */}
      <group position={[0, 2.3, 0]}>
        {/* 허리 아래쪽 - Y축 좌우 회전 - 옐로우 */}
        <group rotation={[0, waistRotationY, 0]}>
          <mesh>
            <cylinderGeometry args={[0.4, 0.45, 0.3, 16]} />
            <meshBasicMaterial {...neonYellowMaterial} />
          </mesh>

          {/* 허리 위쪽 - X축 앞뒤 끄덕 - 옐로우 */}
          <group position={[0, 0.2, 0]} rotation={[waistRotationX, 0, 0]}>
            <mesh>
              <cylinderGeometry args={[0.35, 0.4, 0.3, 16]} />
              <meshBasicMaterial {...neonYellowMaterial} />
            </mesh>

            {/* ========== 상체 (가슴) ========== */}
            <group ref={torsoRef} position={[-0.25, 1.5, 0.6]} rotation={[Math.PI / -2, 0, 0]}>
              <Suspense fallback={null}>
                {/* 상체 내부 척추 */}
                {/* <STLModel path="torso_spine.stl" position={[0, 0.4, 0]} scale={0.01} /> */}

                {/* 상체 커버 - 앞면/뒷면 */}
                <STLModel path="torso_front.stl" position={[0, 0.4, 2]} scale={0.01} />
                <STLModel path="torso_back.stl" position={[0, 0.4, 2]} scale={0.01} />

                {/* 어깨 커버 - 네온 그린 */}
                <STLModel path="shoulder_left.stl" position={[0, 0.4, 2]} scale={0.01} color="#00f0ff" />
                <STLModel path="shoulder_right.stl" position={[0, 0.4, 2 ]} scale={0.01} color="#00f0ff" />
              </Suspense>

              {/* 왼팔 시스템 */}
              <group position={[-0.4, 0.4, 0.3]}>
                <Suspense fallback={null}>
                  {/* 서보모터-상체 연결 - 핑크 */}
                  {/* <STLModel path="servo_torso_left.stl" scale={0.01} color="#ff00ff" /> */}

                  {/* 서보모터-팔 연결 - 핑크 */}
                  {/* <STLModel path="servo_arm_left.stl" scale={0.01} color="#ff00ff" /> */}

                  {/* 팔-로봇팔 연결 - 핑크 */}
                  {/* <STLModel path="arm_connector.stl" scale={0.01} color="#ff00ff" /> */}
                </Suspense>

                {/* RobotArm - 허수아비 포즈 */}
                <group rotation={[0, 0, Math.PI / 2]} scale={[0.8, 0.8, 0.8]}>
                  <RobotArm {...leftArm} color="#00f0ff" />
                </group>
              </group>

              {/* 오른팔 시스템 */}
              <group position={[1, 0.5, 0.3]}>
                <Suspense fallback={null}>
                  {/* 서보모터-상체 연결 - 핑크 */}
                  {/* <STLModel path="servo_torso_right.stl" scale={0.01} color="#ff00fe" /> */}

                  {/* 서보모터-팔 연결 - 핑크 */}
                  {/* <STLModel path="servo_arm_right.stl" scale={0.01} color="#ff00fe" /> */}

                  {/* 팔-로봇팔 연결 - 핑크 */}
                  {/* <STLModel path="arm_connector.stl" scale={0.01} color="#ff00ff" /> */}
                </Suspense>

                {/* RobotArm - 허수아비 포즈 */}
                <group rotation={[0, 0, -Math.PI / 2]} scale={[-0.8, 0.8, 0.8]}>
                  <RobotArm {...adjustedRightArm} color="#00f0ff" />
                </group>
              </group>

              {/* ========== 목 관절 시스템 (STL) ========== */}
              <group position={[0, 1.2, 0]}>
                <Suspense fallback={null}>
                  {/* 목 좌우 회전 그룹 - 옐로우 */}
                  <group rotation={[0, neckRotationY, 0]}>
                    {/* 목 아래쪽 (좌우 회전만 적용) */}
                    <STLModel path="neck_lower.stl" position={[0, -0.9, 2]} scale={0.01} color="#ffff00" />
                    {/* 목 위쪽 (좌우 회전만 적용) */}
                    <STLModel path="neck_upper.stl" position={[0, -0.9, 2]} scale={0.01} color="#ffff00" />

                    {/* 머리 끄덕 회전 그룹 */}
                    <group position={[0, 0.25, 0]} rotation={[neckRotationX, 0, 0]}>
                      {/* 머리만 끄덕 */}
                      <group ref={headRef} position={[0, -1.25, 1.75]}>
                        <STLModel path="head_jaw.stl" position={[0, 0.3, 0]} scale={0.01} />
                        <STLModel path="head_connector.stl" position={[0, 0.15, 0]} scale={0.01} />
                        <STLModel path="head_top.stl" position={[0, 0.3, 0]} scale={0.01} />
                      </group>
                    </group>
                  </group>
                </Suspense>
              </group>
            </group>
          </group>
        </group>
      </group>
    </group>
  )
}
