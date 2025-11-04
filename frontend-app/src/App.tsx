import { Routes, Route, Navigate } from 'react-router-dom'
import WelcomePage from './pages/WelcomePage'
import SignInPage from './pages/user/SignInPage'
import VideoListPage from './pages/video/VideoListPage'
import DiaryListPage from './pages/diary/DiaryListPage'
import DiaryDetailPage from './pages/diary/DiaryDetailPage'
import MyRobotListPage from './pages/robotpages/MyRobotListPage'
import MyRobotDetailPage from './pages/robotpages/MyRobotDetailPage'
import WiFiListPage from './pages/robotpages/WiFiListPage'
import HomePage from './pages/HomePage'
import MyPage from './pages/user/MyPage'

function App() {
  return (
    <div className="App">
      <Routes>
        <Route path="/" element={<WelcomePage />} />
        <Route path="/signin" element={<SignInPage />} />
        <Route path="/home" element={<HomePage />} />
        <Route path="/video" element={<VideoListPage />} />
        <Route path="/diary" element={<DiaryListPage />} />
        <Route path="/diary/detail" element={<DiaryDetailPage />} />
        <Route path="/robot/list" element={<MyRobotListPage />} />
        <Route path="/robot/detail" element={<MyRobotDetailPage />} />
        <Route path="/robot/wifi" element={<WiFiListPage />} />
        <Route path="/my-page" element={<MyPage />} />
        <Route path="*" element={<Navigate to="/" replace />} />
      </Routes>
    </div>
  )
}

export default App