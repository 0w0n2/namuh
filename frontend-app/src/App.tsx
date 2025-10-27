import PWAInstallButton from './components/PWAInstallButton'
import './App.css'

function App() {
  return (
    <div className="App">
      <header className="App-header">
        <h1>React PWA App</h1>
        <p>Progressive Web Application</p>
        
        <div className="button-container">
          <PWAInstallButton />
        </div>
      </header>
    </div>
  )
}

export default App
