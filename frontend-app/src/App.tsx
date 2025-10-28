import PWAInstallButton from './components/PWAInstallButton'
import TailwindTest from './components/TailwindTest'
import './App.css'

function App() {
  return (
    <div className="App">
      <header className="App-header">
        <h1 className="text-4xl font-bold text-blue-600 mb-4">React PWA App</h1>
        <p className="text-lg text-gray-600 mb-8">Progressive Web Application</p>
        
        <div className="button-container">
          <PWAInstallButton />
        </div>
        
        {/* Tailwind CSS 테스트 */}
        <div className="mt-8 p-4 bg-green-100 border border-green-400 rounded-lg">
          <p className="text-green-800 font-semibold">✅ Tailwind CSS가 성공적으로 설치되었습니다!</p>
        </div>
        
        {/* 고급 Tailwind CSS 컴포넌트 테스트 */}
        <div className="mt-8">
          <h2 className="text-2xl font-bold text-center mb-4">Tailwind CSS 컴포넌트 테스트</h2>
          <TailwindTest />
        </div>
      </header>
    </div>
  )
}

export default App
