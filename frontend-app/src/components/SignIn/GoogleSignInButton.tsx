import { useCallback } from 'react'

export default function GoogleSignInButton() {
  const handleGoogleLogin = useCallback(() => {
  const apiBase = 'http://localhost:8080';
  window.location.href = `${apiBase}/v1/auth/redirect`;
  }, [])

  return (
    <button onClick={() => handleGoogleLogin()}
     className="px-6 py-3 bg-white text-black rounded-lg
     flex items-center gap-2 active:bg-gray-200 transition-colors 
     select-none [-webkit-touch-callout:none]">
      <img src="/icons/GoogleIcon.png" alt="Google" className="w-5 h-5" />
      Google Sign In
    </button>
    )
  }
  