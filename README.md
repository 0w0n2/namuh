<div align="center">
  <div style="width: 800px">
    <div align="center">
      <hr />
      <h1 align="center">NAMUH (with Tori)</h1>
      <h4 align="center">단절된 삶에 희망을 연결하는 소아암 환아 맞춤형 휴머노이드 로봇</h4><br>
      <a href="https://buriburi.monster" target="_blank">
        <img src="./assets/project-banner.png" width="90%" />
      </a>
      <br /><br />
      <div style="width: 550px">
        <p>
          <strong>Vision AI</strong>와 <strong>실시간 원격 제어 기술</strong>을 결합하여<br>
          감염 위험으로 고립된 <strong>소아암 환아</strong>를 세상과 다시 연결하는 <strong>휴머노이드 케어 로봇</strong>입니다.
          <br><br>
          <strong>프리 버퍼링(Pre-buffering)</strong> 기술로 아이의 놓치기 쉬운 <strong>웃음의 맥락까지 포착</strong>하여 소중한 순간을 기록하고,
          <strong>양방향 체조 인터랙션</strong>을 통해 아이들의 신체 및 정서적 건강을 지원합니다.
          불안정한 네트워크 환경에서도 <strong>지연 없는(Low-latency) 소통</strong>을 보장하여,
          물리적 거리를 넘어 마음까지 이어주는 진정한 친구가 되어줍니다.
        </p>
      </div>
      <br>
      <div align="center" style="width: 300px">
        <div align="left">
          <ul style="text-align: left; display: inline-block;">
            <li><strong>📅 개발 기간</strong> : 2025.10.14 ~ 2025.11.23 (6주)</li>
            <li><strong>💻 플랫폼</strong> : Web / Mobile / Robotics</li>
            <li><strong>👨‍👩‍👦‍👦 개발 인원</strong> : 6명</li>
            <li><strong>🏢 주관</strong> : 삼성 청년 SW·AI 아카데미 13기</li>
          </ul>
        </div>
      </div>
      <hr />
      <h3><img src="./assets/youtube-icon.png" width="30px" /> 영상 포트폴리오 🔗</h3>
      <a href="https://youtu.be/FPSlSqnQyQE" target="_blank">
        <img src="./assets/video-portfoilo-thumbnail.png" width="80%" />
      </a>
    </div>
    <br><br><br><hr/>
    <h2 align="left">🔎 목차</h2>
    <div align="left">
      <h4><a href="#developers">✨ 팀 구성</a></h4>
      <h4><a href="#techStack">🛠️ 기술 스택</a></h4>
      <h4><a href="#ciCd">🖧 CI/CD</a></h4>
      <h4><a href="#keyFeatures">🌠 주요 기능</a></h4>
      <h4><a href="#directories">📂 디렉터리 구조</a></h4>
      <h4><a href="#projectDeliverables">📦 프로젝트 산출물</a></h4>
    </div>
    <br><br><hr/>
    <h2 align="left"><a name="developers">✨ 팀 구성</a></h2>
    <div align="center">
      <table>
        <tr>
          <td width="20%" align="center">
            <a href="https://github.com/0w0n2" target="_blank">
              <img src="./assets/profiles/hyewon_lee.jpg" width="140px" /> <br>
              <p valign="top">
                <strong>이혜원 (팀장)</strong><br>
                《DevOps & EMB》
            </a></p>
          </td>
          <td width="20%" align="center">
            <a href="https://github.com/Me-in-U" target="_blank">
              <img src="./assets/profiles/mingyu_kim.jpg" width="140px" /> <br>
              <p valign="top">
                <strong>김민규</strong><br>
                《EMB & RL》
            </a></p>
          </td>
          <td width="20%" align="center">
            <a href="https://github.com/ryongseong" target="_blank">
              <img src="./assets/profiles/seongryong_lim.png" width="140px" /> <br>
              <p valign="top">
                <strong>임성룡</strong><br>
                《BE & AI》
            </a></p>
          </td>
        </tr>
        <tr>
          <td width="168px" valign="top">
            <sub>
              - 역할<br>
            </sub>
          </td>
          <td width="168px" valign="top">
            <sub>
              - ROS, MoveIT, Rviz, Isaac Sim, Issac Lab (트라이)<br>
              - 로봇 MQTT 제어<br>
              - 3D 모델 출력
            </sub>
          </td>
          <td width="168px" valign="top">
            <sub>
              - 라즈베리파이 카메라 OpenVidu 서버 송출<br>
              - 미소 탐지, 체조 탐지 모델 개발<br>
              - STT, TTS 모델 개발<br>
              - s3 영상 저장, 썸네일 저장 로직 개발
            </sub>
          </td>
        </tr>
      </table>
      <table>
        <tr>
          <td width="20%" align="center">
            <a href="https://github.com/Jodndud" target="_blank">
              <img src="./assets/profiles/wooyeon_jo.jpg" width="140px" /> <br>
              <p valign="top">
                <strong>조우영</strong><br>
                《BE》
            </a></p>
          </td>
          <td width="20%" align="center">
            <a href="https://github.com/dahyunsouth" target="_blank">
              <img src="./assets/profiles/dahyeon_nam.jpg" width="140px" /> <br>
              <p valign="top">
                <strong>남다현</strong><br>
                《FE》
            </a></p>
          </td>
          <td width="20%" align="center">
            <a href="https://github.com/Phangmin" target="_blank">
              <img src="./assets/profiles/gwangmin_cheon.jpg" width="140px" /> <br>
              <p valign="top">
                <strong>천광민</strong><br>
                《FE》
            </a></p>
          </td>
        </tr>
        <tr>
          <td width="168px" valign="top">
            <sub>
              - 기획<br>
              - Oauth2 기반 소셜로그인 구현<br>
              - ERD설계 및 REST API 구현(s3 썸네일, 영상 조회, 닉네임 변경 등)<br>
              - 실시간 로봇 데이터 통신 관리
            </sub>
          </td>
          <td width="168px" valign="top">
            <sub>
              - Three.js 기반 실시간 3D Monitoring Dashboard 개발<br>
              - MQTT/WebSocket 프로토콜을 활용한 로봇-대시보드 간 실시간 상태 동기화 구현<br>
              - OpenVidu 기반 라즈베리파이 카메라 실시간 스트리밍 연동<br>
              - 프로젝트 대표 발표
            </sub>
          </td>
          <td width="168px" valign="top">
            <sub>
              - 모바일 UI/UX 설계<br>
              - OpenVidu 기반 라즈베리파이 카메라 실시간 스트리밍 연동<br>
              - 발표자료 제작
            </sub>
          </td>
        </tr>
      </table>
    </div>
    <br><br><hr/>
    <h2 align="left"><a name="techStack">🛠️ 기술 스택</a></h2>
    <div>
      <div>
        <h3 align="left">📟 Embedded & IoT</h3>
        <p align="center">
        </p>
        <table style="width:100%; table-layout: fixed;">
          <thead>
            <tr>
              <th width="20%">구분</th>
              <th>사용 기술</th>
            </tr>
          </thead>
          <tbody>
            <tr>
              <td><strong>Language</strong></td>
              <td>C/C++, Python</td>
            </tr>
            <tr>
              <td><strong>Development Tools</strong></td>
              <td>Visual Studio Code, Arduino IDE, Isaac Sim, Isaac Lab</td>
            </tr>
            <tr>
              <td><strong>Microcontroller</strong></td>
              <td>STM32 (Cortex-M), ESP32 (Dual-core Xtensa LX6, WiFi 802.11 b/g/n)</td>
            </tr>
            <tr>
              <td><strong>SBC</strong></td>
              <td>Raspberry Pi (Python 3.11, Python 3.13, Picamera2, libcamera)</td>
            </tr>
            <tr>
              <td><strong>Hardware & Robotics</strong></td>
              <td>DOFBOT 6-DOF Robot Arm x2, Servo Motors (ESP32Servo, PWM Control)</td>
            </tr>
            <tr>
              <td><strong>Arduino Libs</strong></td>
              <td>FastLED, PubSubClient, ArduinoJson, ESP32Servo</td>
            </tr>
            <tr>
              <td><strong>Python Libs</strong></td>
              <td>OpenCV, Arm_Lib, PySerial</td>
            </tr>
            <tr>
              <td><strong>Communication</strong></td>
              <td>MQTT over WiFi (JSON payload), Serial (UART/USB)</td>
            </tr>
            <tr>
              <td><strong>Features</strong></td>
              <td>Servo Control, LED Facial Expression, Dual Robot Arm Control, Face Tracking</td>
            </tr>
          </tbody>
        </table>
      </div>
      <br>
      <div>
        <h3 align="left">🕹️ Control Systems</h3>
        <p align="center">
        </p>
        <table style="width:100%; table-layout: fixed;">
          <thead>
            <tr>
              <th style="width:25%;">구분</th>
              <th>사용 기술</th>
            </tr>
          </thead>
          <tbody>
            <tr>
              <td><strong>PID Controller</strong></td>
              <td>Face Tracking Servo Control, Stable Position Control</td>
            </tr>
            <tr>
              <td><strong>Easing Functions</strong></td>
              <td>Smooth Motion Animation, Natural Movement</td>
            </tr>
            <tr>
              <td><strong>State Machine</strong></td>
              <td>JRobot Action Flow Control, Command Preemption</td>
            </tr>
            <tr>
              <td><strong>Async Processing</strong></td>
              <td>Python asyncio, aiomqtt, Threading, Subprocess</td>
            </tr>
          </tbody>
        </table>
      </div>
      <br>
      <div>
        <h3 align="left">🧠 AI & CV</h3>
        <p align="center">
        </p>
        <table style="width:100%; table-layout: fixed;">
          <thead>
            <tr>
              <th style="width:25%;">구분</th>
              <th>사용 기술</th>
            </tr>
          </thead>
          <tbody>
            <tr>
              <td><strong>Language</strong></td>
              <td>Python 3.12</td>
            </tr>
            <tr>
              <td><strong>Vision</strong></td>
              <td>OpenCV (cv2), MediaPipe</td>
            </tr>
            <tr>
              <td><strong>AI API</strong></td>
              <td>OpenAI Whisper (STT), OpenAI TTS, Porcupine (Wake Word Detection)</td>
            </tr>
            <tr>
              <td><strong>Video Processing</strong></td>
              <td>aiortc (WebRTC), PyAV (FFmpeg Binding)</td>
            </tr>
            <tr>
              <td><strong>Detection</strong></td>
              <td>Haar Cascade Face Detection, MediaPipe Face Landmarker, Gesture Recognition</td>
            </tr>
            <tr>
              <td><strong>Features</strong></td>
              <td>Real-time Face Tracking, Gesture Recognition, Speech-to-Text, Text-to-Speech, Wake Word Detection</td>
            </tr>
            <tr>
              <td><strong>Runpod</strong></td>
              <td>
                <ul>
                  <li><strong>GPU:</strong> RTX 4500 (20GB VRAM)</li>
                  <li><strong>RAM:</strong> 54GB</li>
                  <li><strong>CPU:</strong> 12 vCPU</li>
                  <li><strong>SSD:</strong> 80GB</li>
                </ul>
              </td>
            </tr>
          </tbody>
        </table>
      </div>
      <br>
      <div>
        <h3 align="left">📡 Communication Protocols</h3>
        <p align="center">
        </p>
        <table style="width:100%; table-layout: fixed;">
          <thead>
            <tr>
              <th style="width:25%;">구분</th>
              <th>사용 기술</th>
            </tr>
          </thead>
          <tbody>
            <tr>
              <td><strong>Protocols</strong></td>
              <td>HTTP/HTTPS, WebSocket, MQTT (QoS 0), WebRTC</td>
            </tr>
            <tr>
              <td><strong>Data Formats</strong></td>
              <td>JSON, Base64, JPEG, MP4/WebM</td>
            </tr>
            <tr>
              <td><strong>Security</strong></td>
              <td>JWT, OAuth 2.0, CORS, TLS/HTTPS</td>
            </tr>
          </tbody>
        </table>
      </div>
      <br>
      <div>
        <h3 align="left">⚡ Backend - FastAPI</h3>
        <p align="center">
        </p>
        <table style="width:100%; table-layout: fixed;">
          <thead>
            <tr>
              <th style="width:25%;">구분</th>
              <th>사용 기술</th>
            </tr>
          </thead>
          <tbody>
            <tr>
              <td><strong>Language</strong></td>
              <td>Python 3.12</td>
            </tr>
            <tr>
              <td><strong>IDE</strong></td>
              <td>Visual Studio Code 1.106.2</td>
            </tr>
            <tr>
              <td><strong>Framework</strong></td>
              <td>FastAPI 0.120.3</td>
            </tr>
            <tr>
              <td><strong>Library</strong></td>
              <td>Pydantic, SQLAlchemy, PyJWT, dependency-injector, aiomqtt, boto3, OpenAI</td>
            </tr>
            <tr>
              <td><strong>Runtime</strong></td>
              <td>Uvicorn (ASGI Server)</td>
            </tr>
            <tr>
              <td><strong>Features</strong></td>
              <td>STT/TTS (OpenAI Whisper), MQTT Messaging, S3 File Management, JWT Auth</td>
            </tr>
          </tbody>
        </table>
      </div>
      <br>
      <div>
        <h3 align="left">🍃 Backend - Spring Boot</h3>
        <p align="center">
        </p>
        <table style="width:100%; table-layout: fixed;">
          <thead>
            <tr>
              <th style="width:25%;">구분</th>
              <th>사용 기술</th>
            </tr>
          </thead>
          <tbody>
            <tr>
              <td><strong>Language</strong></td>
              <td>Java 17</td>
            </tr>
            <tr>
              <td><strong>IDE</strong></td>
              <td>IntelliJ IDEA 2025.2.4 (Ultimate Edition)</td>
            </tr>
            <tr>
              <td><strong>Framework</strong></td>
              <td>Spring Boot 3.5.6</td>
            </tr>
            <tr>
              <td><strong>Library</strong></td>
              <td>Spring Security, Spring Data JPA, OAuth2, JWT</td>
            </tr>
            <tr>
              <td><strong>Build Tool</strong></td>
              <td>Gradle</td>
            </tr>
            <tr>
              <td><strong>Build Tool</strong></td>
              <td>Member Management, OAuth2 Social Login, Channel & Media Management, JWT Auth</td>
            </tr>
          </tbody>
        </table>
      </div>
      <br>
      <div>
        <h3 align="left">💾 Database & Storage</h3>
        <p align="center">
        </p>
        <table style="width:100%; table-layout: fixed;">
          <thead>
            <tr>
              <th style="width:25%;">구분</th>
              <th>사용 기술</th>
            </tr>
          </thead>
          <tbody>
            <tr>
              <td><strong>RDBMS</strong></td>
              <td>MySQL 8.4.6</td>
            </tr>
            <tr>
              <td><strong>Cache</strong></td>
              <td>Redis 7.4.5 (jemalloc-5.3.0)</td>
            </tr>
            <tr>
              <td><strong>Storage</strong></td>
              <td>AWS S3</td>
            </tr>
          </tbody>
        </table>
      </div>
      <br>
      <div>
        <h3 align="left">🖥️ Frontend</h3>
        <p align="center">
        </p>
        <table style="width:100%; table-layout: fixed;">
          <thead>
            <tr>
              <th style="width:25%;">구분</th>
              <th>사용 기술</th>
            </tr>
          </thead>
          <tbody>
            <tr>
              <td><strong>Language</strong></td>
              <td>TypeScript v5</td>
            </tr>
            <tr>
              <td><strong>Runtime Environment</strong></td>
              <td>Node.js v22</td>
            </tr>
            <tr>
              <td><strong>IDE</strong></td>
              <td>Visual Studio Code 1.106.2, WebStorm 2025.2.4</td>
            </tr>
            <tr>
              <td><strong>Framework</strong></td>
              <td>React v18/19</td>
            </tr>
            <tr>
              <td><strong>Library</strong></td>
              <td>React Router DOM, React Three Fiber, @react-three/drei, MQTT.js, @stomp/stompjs, Axios, JWT-decode, @lottiefiles/dotlottie-react</td>
            </tr>
            <tr>
              <td><strong>Build Tool</strong></td>
              <td>Vite v5</td>
            </tr>
            <tr>
              <td><strong>Styling</strong></td>
              <td>TailwindCSS v4</td>
            </tr>
            <tr>
              <td><strong>3D Graphics</strong></td>
              <td>Three.js, React Three Fiber, Postprocessing</td>
            </tr>
            <tr>
              <td><strong>PWA</strong></td>
              <td>vite-plugin-pwa, Workbox</td>
            </tr>
            <tr>
              <td><strong>Features</strong></td>
              <td>Mobile PWA App, 3D Robot Visualization Dashboard, Real-time MQTT/WebSocket Communication</td>
            </tr>
          </tbody>
        </table>
      </div>
      <br>
      <div>
        <h3 align="left">♾️ DevOps & Infra</h3>
        <p align="center">
        </p>
        <table style="width:100%; table-layout: fixed;">
          <thead>
            <tr>
              <th style="width:25%;">구분</th>
              <th>사용 기술</th>
            </tr>
          </thead>
          <tbody>
            <tr>
              <td><strong>Intance Type</strong></td>
              <td>T2.XLARGE</td>
            </tr>
            <tr>
              <td><strong>CPU</strong></td>
              <td>4 vCPUs</td>
            </tr>
            <tr>
              <td><strong>RAM</strong></td>
              <td>16GB</td>
            </tr>
            <tr>
              <td><strong>Storage (Disk)</strong></td>
              <td>SSD: 310 GB</td>
            </tr>
            <tr>
              <td><strong>OS</strong></td>
              <td>Ubuntu 22.04.5 LTS</td>
            </tr>
            <tr>
              <td><strong>Kernel</strong></td>
              <td>Linux 6.8.0-1040-aws x86_64</td>
            </tr>
            <tr>
              <td><strong>Docker</strong></td>
              <td>v28.5.1</td>
            </tr>
            <tr>
              <td><strong>Docker Compose</strong></td>
              <td>v2.40.2</td>
            </tr>
            <tr>
              <td><strong>Jenkins</strong></td>
              <td>2.528.1</td>
            </tr>
            <tr>
              <td><strong>nginx</strong></td>
              <td>nginx/1.27</td>
            </tr>
          </tbody>
        </table>
      </div>
    </div> <br><br>

  </div>

  <h2 align="left"><a name="ciCd">🚀 CI/CD</a></h2>
  <div>
    <h3 align="left">🏗️ System Architecture</h3>
    <img src="./readme-assets/system-architecture.png" width="90%" align="center" />
  </div>
  <br>
  <div>
    <h3 align="left">🔔 Automated Workflow Notifications</h3>
    <div align="center">
      <table align="center">
        <tbody>
          <tr>
            <td align="center" width="50%"><b>✅ Jenkins Pipeline Success</b></td>
            <td align="center" width="50%"><b>❌ Jenkins Pipeline Failure</b></td>
          </tr>
          <tr>
            <td align="center"><img src="./assets/alerts/release-success.gif" height="250" /></td>
            <td align="center"><img src="./assets/alerts/release-failed.gif" height="250" /></td>
          </tr>
          <tr>
            <td align="center" width="50%"><b>🔀 Merge Request Notification</b></td>
            <td align="center" width="50%"><b>✍️ AI Code Analysis</b></td>
          </tr>
          <tr>
            <td align="center"><img src="./assets/alerts/mr-notification.png" height="300" /></td>
            <td align="center"><img src="./assets/alerts/llm-based-mr-review.png" height="300" /></td>
          </tr>
        </tbody>
      </table>
    </div>
  </div>
  <br><br>

  <h2 align="left"><a name="keyFeatures">🌠 주요 기능</a></h2>
  <div align="center">
    <table>
      <tbody align="center">
        <tr>
          <th style="text-align: center"> 메인화면 </th>
          <th style="text-align: center"> 회원가입/로그인 </th>
        </tr>
        <tr>
          <td width="50%"><img width="100%" src="./readme-assets/feature/1_main.gif" /></td>
          <td width="50%"><img width="100%" src="./readme-assets/feature/2_signup.gif" /></td>
        </tr>
      </tbody>
      <tbody align="center">
        <tr>
          <th style="text-align: center"> 메타마스크 지갑 연동 </th>
          <th style="text-align: center"> 경매 정보 조회 </th>
        </tr>
        <tr>
          <td width="50%"><img width="100%" src="./readme-assets/feature/3_wallet.gif" /></td>
          <td width="50%"><img width="100%" src="./readme-assets/feature/4_auction.gif" /></td>
        </tr>
      </tbody>
      <tbody align="center">
        <tr>
          <th style="text-align: center"> 카드 별 경매 정보 조회 </th>
          <th style="text-align: center"> 판매자 경매 등록 </th>
        </tr>
        <tr>
          <td width="50%"><img width="100%" src="./readme-assets/feature/5_card.gif" /></td>
          <td width="50%"><img width="100%" src="./readme-assets/feature/6_create_auction.gif" /></td>
        </tr>
      </tbody>
      <tbody align="center">
        <tr>
          <th style="text-align: center"> 경매 상세 정보 조회 </th>
          <th style="text-align: center"> NFT 거래 이력 조회 </th>
        </tr>
        <tr>
          <td width="50%"><img width="100%" src="./readme-assets/feature/7_auction_detail.gif" /></td>
          <td width="50%"><img width="100%" src="./readme-assets/feature/8_nft_history.gif" /></td>
        </tr>
      </tbody>
      <tbody align="center">
        <tr>
          <th style="text-align: center"> 문의 등록 </th>
          <th style="text-align: center"> 입찰 </th>
        </tr>
        <tr>
          <td width="50%"><img width="100%" src="./readme-assets/feature/9_inquiry.gif" /></td>
          <td width="50%"><img width="100%" src="./readme-assets/feature/10_bid.gif" /></td>
        </tr>
      </tbody>
      <tbody align="center">
        <tr>
          <th style="text-align: center"> 입찰 내역 조회 </th>
          <th style="text-align: center"> 판매 내역 조회 </th>
        </tr>
        <tr>
          <td width="50%"><img width="100%" src="./readme-assets/feature/11_bid_list.gif" /></td>
          <td width="50%"><img width="100%" src="./readme-assets/feature/12_sell_list.gif" /></td>
        </tr>
      </tbody>
      <tbody align="center">
        <tr>
          <th style="text-align: center"> 관심 카드/경매 조회 </th>
          <th style="text-align: center"> 판매자 배송 정보 등록 </th>
        </tr>
        <tr>
          <td width="50%"><img width="100%" src="./readme-assets/feature/13_interest_card.gif" /></td>
          <td width="50%"><img width="100%" src="./readme-assets/feature/14_seller_delivery.gif" /></td>
        </tr>
      </tbody>
      <tbody align="center">
        <tr>
          <th style="text-align: center"> 판매자 대금 인출 </th>
          <th style="text-align: center"> 판매자 상점 </th>
        </tr>
        <tr>
          <td width="50%"><img width="100%" src="./readme-assets/feature/15_seller_withdraw.gif" /></td>
          <td width="50%"><img width="100%" src="./readme-assets/feature/16_seller_store.gif" /></td>
        </tr>
      </tbody>
      <tbody align="center">
        <tr>
          <th style="text-align: center"> 알림함/실시간 FCM 알림 </th>
          <th style="text-align: center"> </th>
        </tr>
        <tr>
          <td width="50%"><img width="100%" src="./readme-assets/feature/17_notification.gif" /></td>
          <td width="50%">
      </tbody>
    </table>
  </div>
  <br><br>

<h2 align="left"><a name="projectDeliverables">📦 프로젝트 산출물</a></h2>

<div align="center">
  <blockquote>
    💡 각 산출물의 <strong>이미지를 클릭</strong>하면 상세 <strong>노션 페이지</strong> 및 <strong>연계 사이트</strong>로 이동합니다.
  </blockquote>
</div>
<br>

<div>
  <a href="https://www.notion.so/295ebf9497e0805e9796d238fe9a5412?v=29debf9497e080ce9065000cb328563e&source=copy_link" target="_blank">
    <h3 align="left">📝 요구사항 정의서</h3>
  </a>
  <details align="left" open> <summary><strong>Details</strong></summary>
    <div align="center">
      <a href="https://www.notion.so/295ebf9497e0805e9796d238fe9a5412?v=29debf9497e080ce9065000cb328563e&source=copy_link" target="_blank">
        <img src="./assets/outputs/software-requirements-specification.png" width="90%" align="center" />
      </a>
    </div>
  </details>
  <br>

  <a href="https://www.notion.so/299ebf9497e080669f08cce0c57758da?source=copy_link" target="_blank">
    <h3 align="left">⚙️ 기능 명세서</h3>
  </a>
  <details align="left" open>
    <summary><strong>Details</strong></summary>
    <div align="center">
      <a href="https://www.notion.so/299ebf9497e080669f08cce0c57758da?source=copy_link" target="_blank">
        <img src="./assets/outputs/functional-specification.png" width="90%" align="center" />
      </a>
    </div>
  </details>
  <br>

  <a href="https://www.figma.com/design/cnUzNjpukAkBbhEm59EzdT/S13P31E108?m=auto&t=8v6RuldB1313YJBh-1" target="_blank">
    <h3 align="left">🖼️ 화면 정의서</h3>
  </a>
  <details align="left" open>
    <summary><strong>Details</strong></summary>
    <div align="center">
      <a href="https://www.figma.com/design/cnUzNjpukAkBbhEm59EzdT/S13P31E108?m=auto&t=8v6RuldB1313YJBh-1" target="_blank">
        <img src="./assets/outputs/wireframe.png" width="90%" align="center" />
      </a>
    </div>
  </details>
  <br>

  <a href="https://www.erdcloud.com/d/axf8pj6haeyduHitx" target="_blank">
    <h3 align="left">🗄️ ERD</h3>
  </a>
  <details align="left" open>
    <summary><strong>Details</strong></summary>
    <div align="center">
      <a href="https://www.erdcloud.com/d/axf8pj6haeyduHitx" target="_blank">
        <img src="./assets/outputs/erd.png" width="90%" align="center" />
      </a>
    </div>
  </details>
  <br>

  <a href="https://notion.so/API-299ebf9497e0806dac17de90259219c9?pvs=73" target="_blank">
    <h3 align="left">📡 API 명세서</h3>
  </a>
  <details align="left" open>
    <summary><strong>Details</strong></summary>
    <div align="center">
      <a href="https://notion.so/API-299ebf9497e0806dac17de90259219c9?pvs=73" target="_blank">
        <img src="./assets/outputs/api-specification.png" width="90%" align="center" />
      </a>
    </div>
  </details>
  <br>

  <h3 align="left">✅ Swagger API Docs</h3>
  <details align="left" open>
    <summary><strong>🌆 Backend Spring</strong></summary>
    <div align="center">
      <a href="https://api.buriburi.monster/spring/swagger-ui/index.html" target="_blank">
        <img src="./assets/outputs/swagger-spring.png" width="90%" align="center" />
      </a><br>
    </div>
  </details>
  <br>
  <details align="left" open>
    <summary><strong>🤖 Backend FastAPI</strong></summary>
    <div align="center">
      <a href="https://api.buriburi.monster/fastapi/swagger-ui/index.html" target="_blank">
        <img src="./assets/outputs/swagger-fastapi.png" width="90%" align="center" />
      </a><br>
    </div>
  </details>
  <br><br>
  <a href="https://docs.google.com/spreadsheets/d/1uLT2qhdrGdgwB4zzW05Mutp8083yTrJc/edit?gid=1614946763#gid=1614946763" target="_blank">
  <h3 align="left">📅 Schedule List</h3>
  </a>
  <details align="left" open>
    <summary><strong>Details</strong></summary>
    <div align="center">
      <a href="https://docs.google.com/spreadsheets/d/1uLT2qhdrGdgwB4zzW05Mutp8083yTrJc/edit?gid=1614946763#gid=1614946763" target="_blank">
        <img src="./assets/outputs/schedule.webp" width="90%" align="center" />
      </a>
    </div>
  </details>
  <br>
  <h3 align="left">🏃 Jira Issues</h3>
  <details align="left" open>
    <summary><strong>Details</strong></summary>
    <div align="center">
      <img src="./assets/outputs/jira.webp" width="90%" align="center" />
    </div>
  </details>
  <br>
</div>
  <br><br>
</div>
</div>
