import LoadingPaperPlain from '../../components/Common/LoadingPaperPlain'
import { useEffect } from 'react'
import { useNavigate } from 'react-router-dom'

export default function WiFiFindingPage() {
  const navigate = useNavigate()

  useEffect(() => {
    const timerId = setTimeout(() => {
      navigate('/robot/wifi/list')
    }, 1500)

    return () => clearTimeout(timerId)
  }, [navigate])
  return (
    <div className="min-h-screen flex flex-col space-y-2">
      <header className="flex justify-between items-center pl-4 pr-6 py-4">
        <button type="button" aria-label="뒤로가기" className="text-black active:text-gray-500" onClick={() => window.history.back()}>
          <svg xmlns="http://www.w3.org/2000/svg" className="w-6 h-6" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2" strokeLinecap="round" strokeLinejoin="round">
            <path d="M15 18l-6-6 6-6" />
          </svg>
        </button>
        <h1 className="text-2xl font-bold">Wi-Fi 연결</h1>
      </header>

      <main className="flex-1 flex flex-col justify-center items-center px-4 pb-4">
        <LoadingPaperPlain />
        <h1 className="text-lg">연결 가능한 Wi-Fi를 찾는 중입니다...</h1>
      </main>
    </div>
  )
}