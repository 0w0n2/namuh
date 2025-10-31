# backend-fastapi

로컬 Docker 실행 방법

```bash
docker build -f Dockerfile.local -t backend-fastapi:local .

docker run --env-file ./.env --env-file ./.env.local -p 8081:8081 backend-fastapi:local
```
로컬 FastAPI 실행 방법

```bash
# 가상환경 설정
python -m venv .venv

# Linux / MacOS
source .venv/bin/activate

# Windows
source .venv/Scripts/activate

# 의존성 패키지 설치
pip install --upgrade pip
pip install -r requirements/base.txt -r requirements/local.txt

# 실행
python main.py
```