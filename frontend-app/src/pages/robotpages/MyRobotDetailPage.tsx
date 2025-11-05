import { useNavigate } from 'react-router-dom'
import MyRobotButton from '../../components/HomePage/MyRobotButton'
import FootNavbar from '../../components/footernavbar/FootNavbar'

export default function MyRobotDetailPage() {
  const navigate = useNavigate()

  const handleMyRobotUpdateClick = () => {
    navigate('/robot/update')
  }
  return (
    <div className="min-h-screen flex flex-col space-y-2">
      <header className="flex justify-between items-center pl-4 pr-6 py-4">
        <button type="button" aria-label="뒤로가기" className="text-black active:text-gray-500" onClick={() => window.history.back()}>
          <svg xmlns="http://www.w3.org/2000/svg" className="w-6 h-6" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2" strokeLinecap="round" strokeLinejoin="round">
            <path d="M15 18l-6-6 6-6" />
          </svg>
        </button>
        <h1 className="text-2xl font-bold select-none">나의 휴머노이드 로봇</h1>
      </header>

      <main className="flex-1 flex flex-col justify-between px-4 pb-4">
        
        <div className="flex flex-col space-y-4">
          <MyRobotButton disabled={true} />
          <div className="p-6 py-24 w-full bg-black text-white text-center rounded-2xl select-none">
            영상 출력 자리
          </div>
          <button className="w-full bg-white p-4 rounded-2xl border border-gray-200
          active:bg-gray-200 active:font-bold select-none"
          onClick={handleMyRobotUpdateClick}>
            로봇 정보 수정
          </button>
        </div>
      </main>
      <FootNavbar />
    </div>
  )
}