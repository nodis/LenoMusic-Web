# LenoMusic-Web v0.2.8 — 音乐下载与本地音乐库管理 Web 服务（Docker 镜像）
# 基础：debian bookworm-slim（仅 amd64；二进制为 Linux x64 单文件）
FROM debian:bookworm-slim

RUN apt-get update \
    && apt-get install -y --no-install-recommends ca-certificates tini curl \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY dist/lenomusic-web-linux-x64 /app/lenomusic-web
COPY public /app/public
RUN chmod +x /app/lenomusic-web

ENV PORT=8080 \
    HOST=0.0.0.0 \
    LENOMUSIC_PUBLIC=/app/public \
    LENOMUSIC_DATA=/data \
    LENOMUSIC_DOWNLOAD=/downloads \
    XDG_CONFIG_HOME=/data \
    TZ=Asia/Shanghai

VOLUME ["/data", "/downloads"]
EXPOSE 8080
LABEL org.opencontainers.image.title="LenoMusic-Web" org.opencontainers.image.version="0.2.8" org.opencontainers.image.source="https://github.com/nodis/LenoMusic-Web"

HEALTHCHECK --interval=30s --timeout=5s --start-period=10s --retries=3 \
    CMD curl -fsS http://127.0.0.1:8080/api/health || exit 1

ENTRYPOINT ["/usr/bin/tini", "--"]
CMD ["/app/lenomusic-web"]
