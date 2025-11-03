import PWAInstallButton from './components/PWAInstallButton'
import './App.css'

function App() {
  return (
    <div className="App">
      <header className="App-header">
        <h1 className="text-4xl font-bold text-blue-600 mb-4">React PWA Dashboard</h1>
        <p className="text-lg text-gray-600 mb-8">Progressive Web Application Dashboard</p>
        
        <div className="button-container">
          <PWAInstallButton />
        </div>
        
        {/* Tailwind CSS 테스트 */}
        <div className="mt-8 p-4 bg-green-100 border border-green-400 rounded-lg">
          <p className="text-green-800 font-semibold">✅ Tailwind CSS가 성공적으로 설치되었습니다!</p>
        </div>
        
        {/* Dashboard 전용 Tailwind CSS 컴포넌트 테스트 */}
        <div className="mt-8 max-w-4xl mx-auto">
          <h2 className="text-2xl font-bold text-center mb-6">Dashboard 컴포넌트 테스트</h2>
          <div className="grid grid-cols-1 md:grid-cols-2 lg:grid-cols-3 gap-6">
            <div className="bg-white p-6 rounded-lg shadow-md border border-gray-200">
              <div className="flex items-center justify-between mb-4">
                <h3 className="text-lg font-semibold text-gray-800">사용자 수</h3>
                <span className="text-2xl">👥</span>
              </div>
              <p className="text-3xl font-bold text-blue-600">1,234</p>
              <p className="text-sm text-green-600 mt-2">+12% 이번 주</p>
            </div>
            
            <div className="bg-white p-6 rounded-lg shadow-md border border-gray-200">
              <div className="flex items-center justify-between mb-4">
                <h3 className="text-lg font-semibold text-gray-800">매출</h3>
                <span className="text-2xl">💰</span>
              </div>
              <p className="text-3xl font-bold text-green-600">₩45,678</p>
              <p className="text-sm text-green-600 mt-2">+8% 이번 주</p>
            </div>
            
            <div className="bg-white p-6 rounded-lg shadow-md border border-gray-200">
              <div className="flex items-center justify-between mb-4">
                <h3 className="text-lg font-semibold text-gray-800">주문 수</h3>
                <span className="text-2xl">📦</span>
              </div>
              <p className="text-3xl font-bold text-purple-600">567</p>
              <p className="text-sm text-red-600 mt-2">-3% 이번 주</p>
            </div>
          </div>
        </div>
      </header>
    </div>
  )
}

export default App
