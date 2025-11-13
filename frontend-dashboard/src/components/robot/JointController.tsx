import { useState } from 'react'

interface JointControllerProps {
  waistRotationY: number
  waistRotationX: number
  neckRotationY: number
  neckRotationX: number
  onWaistRotationYChange: (value: number) => void
  onWaistRotationXChange: (value: number) => void
  onNeckRotationYChange: (value: number) => void
  onNeckRotationXChange: (value: number) => void
}

export default function JointController({
  waistRotationY,
  waistRotationX,
  neckRotationY,
  neckRotationX,
  onWaistRotationYChange,
  onWaistRotationXChange,
  onNeckRotationYChange,
  onNeckRotationXChange,
}: JointControllerProps) {
  const [isOpen, setIsOpen] = useState(true)
  const [waistOpen, setWaistOpen] = useState(true)
  const [neckOpen, setNeckOpen] = useState(true)

  const radToDeg = (rad: number) => Math.round((rad * 180) / Math.PI)
  const degToRad = (deg: number) => (deg * Math.PI) / 180

  return (
    <div style={{
      position: 'fixed',
      top: '10px',
      right: '10px',
      width: '280px',
      backgroundColor: '#1a1a1a',
      color: '#ffffff',
      fontFamily: 'monospace',
      fontSize: '11px',
      zIndex: 1000,
      border: '1px solid #00f0ff',
      boxShadow: '0 0 10px rgba(0, 240, 255, 0.3)',
    }}>
      {/* Header */}
      <div
        onClick={() => setIsOpen(!isOpen)}
        style={{
          padding: '8px 10px',
          backgroundColor: '#2a2a2a',
          cursor: 'pointer',
          borderBottom: isOpen ? '1px solid #00f0ff' : 'none',
          userSelect: 'none',
        }}
      >
        <span style={{ color: '#00f0ff' }}>{isOpen ? '▼' : '▶'}</span>
        {' '}Joint Controller
      </div>

      {/* Content */}
      {isOpen && (
        <div style={{ padding: '5px' }}>
          {/* Waist Joints */}
          <div style={{ marginBottom: '10px' }}>
            <div
              onClick={() => setWaistOpen(!waistOpen)}
              style={{
                padding: '6px 8px',
                backgroundColor: '#252525',
                cursor: 'pointer',
                marginBottom: '5px',
                userSelect: 'none',
              }}
            >
              <span style={{ color: '#ffff00' }}>{waistOpen ? '▼' : '▶'}</span>
              {' '}Waist Joints
            </div>
            {waistOpen && (
              <div style={{ paddingLeft: '10px' }}>
                {/* Waist Rotation Y */}
                <div style={{ marginBottom: '8px' }}>
                  <div style={{ marginBottom: '3px', color: '#aaa' }}>
                    Rotation Y (좌우): {radToDeg(waistRotationY)}°
                  </div>
                  <input
                    type="range"
                    min="-90"
                    max="90"
                    value={radToDeg(waistRotationY)}
                    onChange={(e) => onWaistRotationYChange(degToRad(Number(e.target.value)))}
                    style={{
                      width: '100%',
                      accentColor: '#ffff00',
                    }}
                  />
                </div>

                {/* Waist Rotation X */}
                <div style={{ marginBottom: '8px' }}>
                  <div style={{ marginBottom: '3px', color: '#aaa' }}>
                    Rotation X (끄덕): {radToDeg(waistRotationX)}°
                  </div>
                  <input
                    type="range"
                    min="-90"
                    max="90"
                    value={radToDeg(waistRotationX)}
                    onChange={(e) => onWaistRotationXChange(degToRad(Number(e.target.value)))}
                    style={{
                      width: '100%',
                      accentColor: '#ffff00',
                    }}
                  />
                </div>
              </div>
            )}
          </div>

          {/* Neck Joints */}
          <div style={{ marginBottom: '10px' }}>
            <div
              onClick={() => setNeckOpen(!neckOpen)}
              style={{
                padding: '6px 8px',
                backgroundColor: '#252525',
                cursor: 'pointer',
                marginBottom: '5px',
                userSelect: 'none',
              }}
            >
              <span style={{ color: '#ffff00' }}>{neckOpen ? '▼' : '▶'}</span>
              {' '}Neck Joints
            </div>
            {neckOpen && (
              <div style={{ paddingLeft: '10px' }}>
                {/* Neck Rotation Y */}
                <div style={{ marginBottom: '8px' }}>
                  <div style={{ marginBottom: '3px', color: '#aaa' }}>
                    Rotation Y (좌우): {radToDeg(neckRotationY)}°
                  </div>
                  <input
                    type="range"
                    min="-90"
                    max="90"
                    value={radToDeg(neckRotationY)}
                    onChange={(e) => onNeckRotationYChange(degToRad(Number(e.target.value)))}
                    style={{
                      width: '100%',
                      accentColor: '#ffff00',
                    }}
                  />
                </div>

                {/* Neck Rotation X */}
                <div style={{ marginBottom: '8px' }}>
                  <div style={{ marginBottom: '3px', color: '#aaa' }}>
                    Rotation X (끄덕): {radToDeg(neckRotationX)}°
                  </div>
                  <input
                    type="range"
                    min="-90"
                    max="90"
                    value={radToDeg(neckRotationX)}
                    onChange={(e) => onNeckRotationXChange(degToRad(Number(e.target.value)))}
                    style={{
                      width: '100%',
                      accentColor: '#ffff00',
                    }}
                  />
                </div>
              </div>
            )}
          </div>

          {/* Reset Button */}
          <button
            onClick={() => {
              onWaistRotationYChange(0)
              onWaistRotationXChange(0)
              onNeckRotationYChange(0)
              onNeckRotationXChange(0)
            }}
            style={{
              width: '100%',
              padding: '8px',
              backgroundColor: '#333',
              color: '#00f0ff',
              border: '1px solid #00f0ff',
              cursor: 'pointer',
              fontFamily: 'monospace',
              fontSize: '11px',
            }}
          >
            Reset All Joints
          </button>
        </div>
      )}
    </div>
  )
}
