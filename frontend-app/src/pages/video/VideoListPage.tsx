import { useState } from 'react'
import { useNavigate } from 'react-router-dom'
import FootNavbar from '../../components/footernavbar/FootNavbar'
import VideoDetailModal from '../../components/video/VideoDetailModal'

export default function VideoListPage() {
  const [isModalOpen, setIsModalOpen] = useState(false)
  const navigate = useNavigate()
  const handleVideoDetailClick = () => {
    setIsModalOpen(true)
  }
  return (
    <div className="min-h-screen flex flex-col space-y-2">
      <header className="flex justify-between items-center pl-4 pr-6 py-4">
        <button type="button" aria-label="뒤로가기" className="text-black active:text-gray-500" onClick={() => navigate(-1)}>
          <svg xmlns="http://www.w3.org/2000/svg" className="w-6 h-6" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2" strokeLinecap="round" strokeLinejoin="round">
            <path d="M15 18l-6-6 6-6" />
          </svg>
        </button>
        <h1 className="text-2xl font-bold select-none">영상 목록</h1>
      </header>
      <main className="grid grid-cols-2 grid-rows-4 gap-3 px-3 pb-3 select-none">
        <button onClick={handleVideoDetailClick} className="flex flex-col gap-2 bg-white rounded-2xl p-4 w-full h-full
        active:bg-gray-200">
          <p className="text-gray-500 text-sm text-left">2025-00-00</p>
          <div className="bg-gray-700 text-white rounded-xl p-8">영상</div>
        </button>
        <button onClick={handleVideoDetailClick} className="flex flex-col gap-2 bg-white rounded-2xl p-4 w-full h-full
        active:bg-gray-200">
          <p className="text-gray-500 text-sm text-left">2025-00-00</p>
          <div className="bg-gray-700 text-white rounded-xl p-8">영상</div>
        </button>
        <button onClick={handleVideoDetailClick} className="flex flex-col gap-2 bg-white rounded-2xl p-4 w-full h-full
        active:bg-gray-200">
          <p className="text-gray-500 text-sm text-left">2025-00-00</p>
          <div className="bg-gray-700 text-white rounded-xl p-8">영상</div>
        </button>
        <button onClick={handleVideoDetailClick} className="flex flex-col gap-2 bg-white rounded-2xl p-4 w-full h-full
        active:bg-gray-200">
          <p className="text-gray-500 text-sm text-left">2025-00-00</p>
          <div className="bg-gray-700 text-white rounded-xl p-8">영상</div>
        </button>
        <button onClick={handleVideoDetailClick} className="flex flex-col gap-2 bg-white rounded-2xl p-4 w-full h-full
        active:bg-gray-200">
          <p className="text-gray-500 text-sm text-left">2025-00-00</p>
          <div className="bg-gray-700 text-white rounded-xl p-8">영상</div>
        </button>
        <button onClick={handleVideoDetailClick} className="flex flex-col gap-2 bg-white rounded-2xl p-4 w-full h-full
        active:bg-gray-200">
          <p className="text-gray-500 text-sm text-left">2025-00-00</p>
          <div className="bg-gray-700 text-white rounded-xl p-8">영상</div>
        </button>
        <button onClick={handleVideoDetailClick} className="flex flex-col gap-2 bg-white rounded-2xl p-4 w-full h-full
        active:bg-gray-200">
          <p className="text-gray-500 text-sm text-left">2025-00-00</p>
          <div className="bg-gray-700 text-white rounded-xl p-8">영상</div>
        </button>
        <button onClick={handleVideoDetailClick} className="flex flex-col gap-2 bg-white rounded-2xl p-4 w-full h-full
        active:bg-gray-200">
          <p className="text-gray-500 text-sm text-left">2025-00-00</p>
          <div className="bg-gray-700 text-white rounded-xl p-8">영상</div>
        </button>
      </main>
      {isModalOpen && (
        <VideoDetailModal onClose={() => setIsModalOpen(false)} />
      )}
      <FootNavbar />
    </div>
  )
}

