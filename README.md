# LenoMusic-Web

> **社区版 · 非官方项目**。LenoMusic 的无登录 Web / NAS 版：浏览器访问，支持 Docker / Docker Compose 与飞牛 fnOS 部署（fpk 打包在后续版本提供）。

LenoMusic-Web 复用 [LenoMusic](https://github.com/cheng8214/LenoMusic)（Apache-2.0）的 Leno 原生下载与整理核心，参考 [Deen 音乐下载器](https://github.com/chongya369/music-downloader) 的 Web / Docker 工程思路，做一个适合放在 NAS 上长期运行的 Web 版。

## 特点

- **免登录**：不需要 QQ 音乐 / 网易云 / 酷狗 / 酷我账号，不保存 Cookie / Token。
- **免 VIP**：不破解会员、不绕过 DRM，只使用公开搜索与公开音质。
- **Web 界面**：手机、电脑浏览器直接用，适配 NAS 内网访问。
- **搜索下载**：多音源关键词搜索（酷我 / 网易云 / 酷狗 / QQ 音乐 / 音乐库聚合），勾选后加入下载队列，后台下载、实时进度、可取消。
- **去重**：下载前对照下载历史，同平台同 id / 同歌名核心+版本+歌手匹配（含名称略有差别的相似度判定）自动跳过。
- **下载历史**：记录完成 / 失败 / 已取消，支持筛选、重下失败项、删除、清空。
- **导入歌单**：网易云 / QQ 音乐 / 酷狗公开歌单链接；CSV / M3U / M3U8 / TXT 清单；自动解析 + 匹配打分（≥85 自动勾选，可下拉改选候选），批量加入下载。
- **目录与命名**：平铺 / 按歌手 / 按歌手+专辑 / 按平台 / 按歌单，文件名模板，重名冲突策略（跳过 / 加序号 / 覆盖）。
- **音乐库**：扫描下载目录、重复组识别（保留建议）、只读体检（文件过小 / 时长异常 / 标签缺失 / 音质偏低 / 重复文件 / 不在下载记录）、重复项移到 `.recycle` 回收目录。
- **文件管理**：列出下载目录文件（含子目录），浏览器播放 / 下载 / 删除。
- **设置**：搜索音源、每源条数、歌词 / 封面 / 内嵌开关、文件名顺序、目录与文件名模板、冲突策略。

## 快速开始

### Docker Compose（推荐，使用 ghcr.io 镜像）

```bash
git clone https://github.com/nodis/LenoMusic-Web.git
cd LenoMusic-Web
docker compose up -d
# 浏览器打开 http://<NAS-IP>:8080
```

默认挂载：`./data`（配置、下载历史）与 `./downloads`（音乐文件）。

### docker run

```bash
docker run -d --name lenomusic-web \
  -p 8080:8080 \
  -v /path/to/data:/data \
  -v /path/to/downloads:/downloads \
  -e TZ=Asia/Shanghai \
  ghcr.io/nodis/lenomusic-web:latest
```

### 本地构建镜像

```bash
docker build -t lenomusic-web:local .
docker run -d --name lenomusic-web -p 8080:8080 \
  -v $PWD/data:/data -v $PWD/downloads:/downloads lenomusic-web:local
```

镜像仅支持 **linux/amd64**（预编译的单文件二进制为 Linux x64）。

## 环境变量

| 变量 | 默认值 | 说明 |
|---|---|---|
| `PORT` | `8080` | 监听端口 |
| `HOST` | `0.0.0.0` | 监听地址 |
| `LENOMUSIC_DATA` | `$XDG_CONFIG_HOME/LenoMusicWeb` | 服务数据目录 |
| `LENOMUSIC_DOWNLOAD` | `$LENOMUSIC_DATA/downloads` | 音乐下载目录（文件 / 音乐库接口只访问此目录之下） |
| `LENOMUSIC_PUBLIC` | `public`（相对工作目录） | 前端静态文件目录 |
| `XDG_CONFIG_HOME` | — | 下载历史 / 设置目录（`LenoMusicDl/`）；Docker 中设为 `/data` |

## 目录结构

```
LenoMusic-Web/
├── server/
│   ├── app.leno        # HTTP 入口与全部 JSON 接口（LenoHTTP）
│   └── state.leno      # 配置 / 搜索 / 下载队列 / 历史 / 音乐库
├── public/
│   └── index.html      # 单页前端（无构建、无外部 CDN）
├── core/               # 复用 LenoMusic 的纯逻辑模块（Apache-2.0，保留原版权头）
├── dist/
│   └── lenomusic-web-linux-x64   # 预编译 Linux x64 单文件二进制
├── Dockerfile
├── docker-compose.yml
├── .github/workflows/  # 构建并推送 ghcr.io 镜像 / tag 发布 Release
├── docs/PLAN.md        # 整体方案
├── docs/LEGAL.md       # 法务研判与对外说辞
├── docs/DEPLOY-fnOS.md # 飞牛 fnOS 部署说明
└── test/test_core.leno # 核心逻辑离线回归测试
```

## HTTP API

全部返回 JSON（`/api/file` 返回文件内容，`/` 为前端页面）。

| 方法 | 路径 | 说明 |
|---|---|---|
| GET | `/api/health` | 健康检查 |
| GET | `/api/config` | 版本、音源列表、设置 |
| GET | `/api/search?q=&limit=&srcs=` | 关键词搜索（`srcs` 逗号分隔） |
| POST | `/api/download` | `{items:[...], force:false}` 加入下载队列（默认去重） |
| GET | `/api/tasks` | 任务列表、进度、是否运行中 |
| POST | `/api/tasks/cancel` | 取消当前下载 |
| POST | `/api/tasks/clear` | 清除已完成任务 |
| GET | `/api/history?filter=all\|ok\|fail\|cancel` | 下载历史 |
| POST | `/api/history/retry` | `{index?}` 重下失败项（不传 index 为全部失败项） |
| POST | `/api/history/delete` | `{index}` 删除一条历史 |
| POST | `/api/history/clear` | 清空历史（不动文件） |
| GET/POST | `/api/settings` | 读取 / 保存设置 |
| GET | `/api/files` | 列出下载目录文件 |
| POST | `/api/files/delete` | `{rel}` 删除文件（含同名 .lrc） |
| GET | `/api/file?rel=` | 读取 / 下载文件 |
| GET | `/api/library?dir=` | 扫描音乐库（`dir` 相对下载目录） |
| POST | `/api/library/health` | `{dir}` 只读体检 |
| POST | `/api/library/dedupe` | `{dir, paths:[...]}` 重复项移到 `.recycle/日期/` |
| POST | `/api/import/parse` | `{text, name, fmt?}` 解析 CSV / M3U / M3U8 / TXT |
| POST | `/api/import/link` | `{url}` 解析网易云 / QQ / 酷狗公开歌单 |
| POST | `/api/import/match` | `{items:[...], srcs?, limit?}` 批量匹配打分（单次 ≤ 80 行） |
| GET | `/api/template?kind=csv\|m3u\|m3u8\|txt` | 下载歌单模板 |

## 从源码构建

需要 [LenoLang](https://github.com/cheng8214/LenoLang) 编译器与模块目录（`leno` + `leno_module`，需包含 LenoHTTP / LenoWeb / LenoCSV / LenoSys / LenoMusic 等内置模块）：

```bash
# 开发运行（需在仓库根目录，前端相对路径 public）
PORT=8080 leno server/app.leno

# 打包 Linux x64 单文件二进制
leno -p --onefile --pack-target=linux-x64 -o dist server/app.leno
mv dist/app dist/lenomusic-web-linux-x64
```

## 第一版（v0.1.0）范围与限制

- 下载队列为**单线程顺序下载**（每首内部分片续传）；搜索请求同步处理，多音源搜索可能耗时数秒。
- 文件播放接口暂不支持 HTTP Range（浏览器可播放 / 下载，拖动进度条可能不可用）。
- 音乐库的**音质升级**、**按模板整理 / 迁移**、歌单链接之外的高级匹配操作尚未进入 Web 第一版（桌面版已有，后续版本补齐）。
- 飞牛 fpk 安装包在后续版本提供；当前可用 Docker Compose 在飞牛上部署（见 `docs/DEPLOY-fnOS.md`）。
- 一次导入匹配最多 80 行，建议分批。

## 来源与致谢

- [LenoMusic](https://github.com/cheng8214/LenoMusic)（Apache-2.0）及其作者 cheng8214：下载引擎、清单解析、匹配打分、目录 / 文件名模板、下载历史、音乐库查重与升级等核心逻辑。
- [LenoLang](https://github.com/cheng8214/LenoLang)（Apache-2.0）：语言、运行时、LenoHTTP 与 SDL3 GUI 框架。
- [Deen 音乐下载器](https://github.com/chongya369/music-downloader)：Docker / 飞牛 fpk 工程化与 Web 交互思路参考（未复制其源码）。
- 所有提交 issue、PR、测试与反馈的社区朋友。

详细来源与修改声明见 [NOTICE](NOTICE)。

## 免责声明

本项目为个人学习与技术研究用途的开源工具，**非官方项目**，与任何音乐平台无关。

- 请勿用于商业用途、公开传播或任何侵犯著作权的行为。
- 请勿用于下载未获授权的内容；下载内容请于 24 小时内删除。
- 本项目不提供会员破解、付费墙绕过或 DRM 规避功能。
- 使用者应自行遵守所在地法律法规及平台服务条款；因使用本项目产生的一切后果由使用者自行承担。

如权利人认为本项目不当，请通过 Issue 联系，我们会在核实后及时调整或下架相关内容。

## 许可证

[Apache-2.0](LICENSE)
