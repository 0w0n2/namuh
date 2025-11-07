import { useNavigate } from 'react-router-dom'
import MyRobotAddButton from '../../components/robot/MyRobotAddButton'
import MyRobotButton from '../../components/HomePage/MyRobotButton'
import FootNavbar from '../../components/footernavbar/FootNavbar'

export default function MyRobotListPage() {
  const navigate = useNavigate()
  return (
    <div className="min-h-screen flex flex-col space-y-2">
      <header className="flex justify-between items-center pl-4 pr-6 py-4">
        <button type="button" aria-label="뒤로가기" className="text-black active:text-gray-500" onClick={() => navigate(-1)}>
          <svg xmlns="http://www.w3.org/2000/svg" className="w-6 h-6" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2" strokeLinecap="round" strokeLinejoin="round">
            <path d="M15 18l-6-6 6-6" />
          </svg>
        </button>
        <h1 className="text-2xl font-bold">나의 휴머노이드 로봇</h1>
      </header>
      <main className="flex-1 flex flex-col space-y-4 px-4 pb-4">
        <MyRobotAddButton />
        <MyRobotButton />
      </main>
      <FootNavbar />
    </div>
  )
}