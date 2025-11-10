// import { useEffect } from 'react'
// import { useNavigate } from 'react-router-dom'

export default function CallbackPage() {
  // const navigate = useNavigate()

  // useEffect(() => {
  //   const params = new URLSearchParams(window.location.search)
  //   const accessToken = params.get('accessToken')

  //   if (accessToken) {
  //     localStorage.setItem('accessToken', accessToken)
  //     console.log('✅ AccessToken 저장 완료:', accessToken)
  //     navigate('/home', { replace: true })
  //   } else {
  //     console.warn('⚠️ accessToken이 쿼리에 없습니다.')
  //     navigate('/signin', { replace: true })
  //   }
  // }, [navigate])

  return (
    <div className="flex items-center justify-center h-screen text-lg font-semibold">
      로그인 완료! 잠시만 기다려주세요...
    </div>
  )
}
