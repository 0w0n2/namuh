import { useEffect, useState } from 'react'
import { useNavigate } from 'react-router-dom'
import UserDeleteButton from '../../components/user/UserDeleteButton'
import UserDeleteModal from '../../components/user/UserDeleteModal'
import FootNavbar from '../../components/footernavbar/FootNavbar'

function parseNicknameFromAccessToken(token: string | null): string | null {
  if (!token) return null
  try {
    const parts = token.split('.')
    if (parts.length < 2) return null
    const base64Url = parts[1]
    const base64 = base64Url.replace(/-/g, '+').replace(/_/g, '/')
    const padded = base64.padEnd(base64.length + (4 - (base64.length % 4 || 4)) % 4, '=')
    const jsonString = decodeURIComponent(
      atob(padded)
        .split('')
        .map((c) => '%' + ('00' + c.charCodeAt(0).toString(16)).slice(-2))
        .join('')
    )
    const payload = JSON.parse(jsonString)
    return payload?.member?.nickname ?? null
  } catch {
    return null
  }
}

export default function MyPage() {
  const [isDeleteOpen, setIsDeleteOpen] = useState(false)
  const [nickname, setNickname] = useState('')
  const navigate = useNavigate()
  useEffect(() => {
    const token = localStorage.getItem('accessToken')
    const parsed = parseNicknameFromAccessToken(token)
    if (parsed) setNickname(parsed)
  }, [])
  const handleSaveClick = () => {
    navigate('/home')
  }
  return (
    <div className="min-h-screen flex flex-col space-y-2">
      <header className="flex justify-between items-center pl-4 pr-6 py-4">
        <button type="button" aria-label="뒤로가기" className="text-black active:text-gray-500" onClick={() => navigate(-1)}>
          <svg xmlns="http://www.w3.org/2000/svg" className="w-6 h-6" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2" strokeLinecap="round" strokeLinejoin="round">
            <path d="M15 18l-6-6 6-6" />
          </svg>
        </button>
        <h1 className="text-2xl font-bold">마이페이지</h1>
      </header>
      <main className="flex flex-col justify-between px-4 pb-4 gap-3">
        {/* 구글 연동 완료 박스 */}
        <div className="flex w-full space-x-2 justify-center items-center bg-white rounded-2xl p-4 border border-gray-300">
          <img src="/icons/GoogleIcon.png" alt="GoogleIcon" className="w-5 h-5" />
          <p>구글 연동 완료</p>
        </div>

        {/* 닉네임 */}
        <div className="flex flex-col space-y-2 py-4">
          <p className="pl-2 text-left text-md font-bold">닉네임</p>
          <input
            type="text"
            className="w-full p-4 border border-gray-300 rounded-2xl bg-white"
            value={nickname}
            onChange={(e) => setNickname(e.target.value)}
          />
        </div>
        <UserDeleteButton onClick={() => setIsDeleteOpen(true)} />

        {/* 저장하기 버튼 */}
        <button
          className="w-full bg-gray-300 rounded-2xl p-4 active:bg-lime-500 active:font-bold active:text-white select-none"
          onClick={handleSaveClick}>
          저장하기
        </button>
      </main>
      <UserDeleteModal isOpen={isDeleteOpen} onClose={() => setIsDeleteOpen(false)} />
      <FootNavbar />
    </div>
  )
}