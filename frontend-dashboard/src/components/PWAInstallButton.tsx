import React, { useState, useEffect } from 'react'

interface BeforeInstallPromptEvent extends Event {
  readonly platforms: string[]
  readonly userChoice: Promise<{
    outcome: 'accepted' | 'dismissed'
    platform: string
  }>
  prompt(): Promise<void>
}

const PWAInstallButton: React.FC = () => {
  const [deferredPrompt, setDeferredPrompt] = useState<BeforeInstallPromptEvent | null>(null)
  const [showInstallButton, setShowInstallButton] = useState(false)
  const [debugInfo, setDebugInfo] = useState<string>('')

  useEffect(() => {
    const handleBeforeInstallPrompt = (e: Event) => {
      console.log('beforeinstallprompt 이벤트 발생!')
      e.preventDefault()
      setDeferredPrompt(e as BeforeInstallPromptEvent)
      setShowInstallButton(true)
      setDebugInfo('설치 가능 상태')
    }

    const handleAppInstalled = () => {
      setShowInstallButton(false)
      setDeferredPrompt(null)
      setDebugInfo('앱이 설치됨')
      console.log('PWA가 설치되었습니다!')
    }

    // 디버깅 정보 수집
    const checkPWAStatus = async () => {
      const isStandalone = window.matchMedia('(display-mode: standalone)').matches
      const hasServiceWorker = 'serviceWorker' in navigator
      const isLocalhost = window.location.hostname === 'localhost'
      const hasManifest = document.querySelector('link[rel="manifest"]') !== null
      
      // Service Worker 등록 상태 확인
      let swRegistered = false
      if (hasServiceWorker) {
        try {
          const registrations = await navigator.serviceWorker.getRegistrations()
          swRegistered = registrations.length > 0
        } catch (error) {
          console.log('SW 등록 상태 확인 실패:', error)
        }
      }
      
      console.log('PWA 상태 체크:', {
        isStandalone,
        hasServiceWorker,
        isLocalhost,
        hasManifest,
        swRegistered,
        userAgent: navigator.userAgent
      })
      
      setDebugInfo(`Standalone: ${isStandalone}, SW: ${swRegistered}, Localhost: ${isLocalhost}, Manifest: ${hasManifest}`)
    }

    window.addEventListener('beforeinstallprompt', handleBeforeInstallPrompt)
    window.addEventListener('appinstalled', handleAppInstalled)

    // 초기 상태 체크
    checkPWAStatus()

    // 1초 후에도 설치 프롬프트가 없으면 강제로 버튼 표시 (개발용)
    const timeout = setTimeout(() => {
      if (!showInstallButton) {
        console.log('beforeinstallprompt 이벤트가 발생하지 않음. 강제로 버튼 표시')
        setShowInstallButton(true)
        setDebugInfo('강제 표시 (개발용)')
      }
    }, 1000)

    return () => {
      window.removeEventListener('beforeinstallprompt', handleBeforeInstallPrompt)
      window.removeEventListener('appinstalled', handleAppInstalled)
      clearTimeout(timeout)
    }
  }, [showInstallButton])

  const handleInstallClick = async () => {
    if (!deferredPrompt) return

    deferredPrompt.prompt()
    const { outcome } = await deferredPrompt.userChoice
    
    if (outcome === 'accepted') {
      console.log('사용자가 PWA 설치를 수락했습니다.')
    } else {
      console.log('사용자가 PWA 설치를 거부했습니다.')
    }
    
    setDeferredPrompt(null)
    setShowInstallButton(false)
  }

  return (
    <div>
      {showInstallButton && (
        <button 
          onClick={handleInstallClick}
          className="px-6 py-3 border-none rounded-lg text-base font-semibold cursor-pointer transition-all duration-300 ease-in-out shadow-lg hover:shadow-xl hover:-translate-y-0.5 bg-blue-500 hover:bg-blue-600 text-white dark:bg-blue-700 dark:hover:bg-blue-800"
          aria-label="앱 설치"
        >
          📱 App 설치
        </button>
      )}
      <div className="text-xs text-gray-500 mt-2">
        {debugInfo}
      </div>
    </div>
  )
}

export default PWAInstallButton
