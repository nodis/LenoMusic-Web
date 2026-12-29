# 飞牛 fnOS 部署说明

## 方式一：Docker Compose（当前推荐）

1. 在飞牛「Docker」应用里新建项目，或 SSH 登录后创建目录：

   ```bash
   mkdir -p /vol1/1000/docker/lenomusic-web/{data,downloads}
   cd /vol1/1000/docker/lenomusic-web
   ```

2. 新建 `docker-compose.yml`：

   ```yaml
   services:
     lenomusic-web:
       image: ghcr.io/nodis/lenomusic-web:latest
       container_name: lenomusic-web
       restart: unless-stopped
       ports:
         - "8080:8080"
       volumes:
         - ./data:/data
         - ./downloads:/downloads
       environment:
         - TZ=Asia/Shanghai
   ```

3. 启动：`docker compose up -d`。
4. 浏览器打开 `http://<NAS-IP>:8080`。

数据说明：

- `/data`：配置（`LenoMusicDl/settings.json`）、下载历史（`LenoMusicDl/history.json`）、导入记录（`LenoMusicDl/imports.json`）。
- `/downloads`：下载的音乐文件，按设置的目录模板存放；音乐库的 `.recycle/` 回收目录也在这里。

## 方式二：飞牛 fpk（后续版本）

fpk 安装包（manifest、生命周期脚本、桌面图标）计划在后续版本提供，将复用同一份 Linux x64 二进制与 `public/` 前端。
打包前请先确认飞牛 fnOS 的 fpk 规范版本与 `fnpack` 工具；卸载时由用户选择是否保留 `/data` 与下载目录。

## 升级

- Compose 方式：`docker compose pull && docker compose up -d`。
- 数据（`/data`、`/downloads`）与镜像分离，升级不会清空下载文件与历史。

## 排障

- 打不开页面：检查端口是否被占用、飞牛防火墙是否放行 8080。
- 搜索无结果：部分平台接口可能临时限流，稍后重试或减少音源。
- 权限问题：确保挂载目录对容器内运行用户可写（默认 root 运行）。
- 日志：`docker logs -f lenomusic-web`。
