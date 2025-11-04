import { useNavigate } from 'react-router-dom'
import MyRobotButton from '../components/HomePage/MyRobotButton'
import DiaryButton from '../components/HomePage/DiaryButton'
import VideoButton from '../components/HomePage/VideoButton'
import MyPageButton from '../components/HomePage/MyPageButton'

export default function HomePage() {
  const navigate = useNavigate()
  // const handleRobotClick = () => {
  //   navigate('/robot')
  // }
  // const handleDiaryClick = () => {
  //   navigate('/diary')
  // }
  // const handleVideoClick = () => {
  //   navigate('/video')
  // }
  const handleMyPageClick = () => {
    navigate('/my-page')
  }
  const handleMyRobotListClick = () => {
    navigate('/robot/list')
  }
  return (
    <section className="relative min-h-screen w-full bg-cover bg-center bg-no-repeat">
      {/* 나의 휴머노이드 로봇 */}
      <div className="bg-lime-500 pt-4 pb-2 px-4 space-y-1">
      <h1 className="flex items-start justify-center text-4xl font-bold text-white select-none [-webkit-touch-callout:none]">
        NAMUH
        <span className="border border-white rounded-full text-sm px-1">S</span>
      </h1>
        {/* 나의 휴머노이드 목록 버튼 */}
        <MyRobotButton />
        <button
          className="text-white text-right w-full text-sm select-none [-webkit-touch-callout:none]"
          onClick={handleMyRobotListClick}>로봇 목록 <span>&gt;</span></button>
      </div>
      {/* 일기/영상/마이페이지 Button */}
      <div className="flex flex-col px-4">
        <h1 className="text-xl py-4 px-1 text-left select-none [-webkit-touch-callout:none]">
          <strong>usernickname</strong>님, 안녕하세요!</h1>
        <div className="flex flex-col space-y-4">
          {/* 일기 버튼 */}
          <DiaryButton />
          {/* 영상 버튼 */}
          <VideoButton />
          {/* 마이페이지 버튼 */}
          <MyPageButton />
        </div>
      </div>
    </section>
  )
}

