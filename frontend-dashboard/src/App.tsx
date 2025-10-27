import PWAInstallButton from './components/PWAInstallButton'
import './App.css'

function App() {
  return (
    <div className="App">
      <header className="App-header">
        <h1>React PWA Dashboard</h1>
        <p>Progressive Web Application Dashboard</p>
        
        <div className="button-container">
          <PWAInstallButton />
        </div>
      </header>
    </div>
  )
}

export default App
