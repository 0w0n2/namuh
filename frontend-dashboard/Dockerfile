# syntax=docker/dockerfile:1.6

# ---- Build stage --------------------------------------------------------
FROM node:20-bookworm-slim AS builder
WORKDIR /app

# 필요한 빌드 도구 설치
RUN apt-get update && apt-get install -y --no-install-recommends \
    git build-essential python3 \
    && rm -rf /var/lib/apt/lists/*

# 의존성 설치 (캐시 최대화)
COPY package.json package-lock.json ./
RUN npm ci --no-audit --no-fund --include=dev

# 소스 복사 & 빌드
COPY . .

COPY .env.build .env.production

RUN npm run build
 
# ---- Runtime stage ------------------------------------------------------
FROM node:20-alpine
WORKDIR /app

ENV NODE_ENV=production
ENV NEXT_TELEMETRY_DISABLED=1

# 실행에 필요한 산출물만
COPY --from=builder /app/package.json .
COPY --from=builder /app/package-lock.json .
COPY --from=builder /app/.next ./.next
COPY --from=builder /app/public ./public

# prod 의존성만 설치
RUN npm ci --omit=dev --no-audit --no-fund

# 웹 대시보드 포트 3001
EXPOSE 3001
CMD ["npm", "start"]
