# LenoMusic-Web

> **社区版 · 非官方项目**。LenoMusic 的 Web / NAS 版：浏览器访问，支持 Docker / Docker Compose 与飞牛 fnOS（fpk）。当前版本 **v0.2.8**。

LenoMusic-Web 是基于 [cheng8214/LenoMusic](https://github.com/cheng8214/LenoMusic)（Apache-2.0）的**社区非官方飞牛 NAS 版**，复用其 Leno 原生下载与整理核心，并参考 [Deen 音乐下载器](https://github.com/chongya369/music-downloader) 的 Web / Docker / fnOS 工程思路，做一个适合放在 NAS 上长期运行的 Web 版。本仓库保留原 LICENSE 与版权声明，不代表上游官方发布。

## 版权与归属

- 本项目是 **社区非官方项目**，基于 [cheng8214/LenoMusic](https://github.com/cheng8214/LenoMusic)（Apache-2.0）的开源核心构建，**不是 LenoMusic 官方发布**，与上游作者无隶属或背书关系。
- 严格遵循 Apache License 2.0：保留上游 `LICENSE`、`NOTICE` 与版权声明；复用的 `core/` 模块保留原版权头；本项目新增代码同样以 Apache-2.0 发布。
- 上游 LenoMusic：https://github.com/cheng8214/LenoMusic

## 特点

- **免平台账号**：不需要 QQ 音乐 / 网易云 / 酷狗 / 酷我账号，不保存 Cookie / Token；不破解 VIP 与 DRM。
- **访问口令**：默认 `admin / 123admin456`（首次登录后可在「设置 → 安全与访问」修改）；HttpOnly Cookie 会话 30 天；连续 5 次失败锁定 5 分钟。
- **发现**：多音源搜索（酷我 / 网易云 / 酷狗 / QQ 音乐 / 音乐库），搜索在后台执行、各音源并行请求并边搜边展示（先返回的结果先显示），可随时取消；结果表列宽固定、过长文字自动省略，音质列前置并显示具体格式与码率（如 FLAC / FLAC Hi-Res / MP3 320K），时长显示为分:秒；按歌曲分组展示各平台版本（音质 / 大小 / 时长），标注「本地已有 / 历史下载 / 比本地音质好」，可试听（最多 30 秒）后下载；导入公开歌单链接或 CSV / M3U / M3U8 / TXT 清单，自动保存为历史批次并后台低速匹配（可暂停 / 继续 / 停止，默认优先复用历史匹配结果，可强制重新匹配，匹配间隔可设）。
- **下载**：下载队列与下载历史（完成 / 失败 / 已取消筛选，失败一键重下，自动去重）；**保存位置可选**（设置 → 下载与音源，可选默认下载目录、可写音乐库根目录或「自定义目录…」选择任意已授权目录；未手动选过时默认跟随第一个可写的音乐库根目录），任务页与历史记录显示实际保存路径，完成后自动刷新音乐库；同名文件记为「已存在（跳过）」不报失败。
- **音乐库**：支持多个根目录（每个目录可单独设置可写 / 只读、是否含子目录）；目录选择器只列出应用可见 / 已授权目录；扫描与体检在后台分片执行并显示进度（带扫描缓存，再次扫描秒开），曲目页支持关键词 / 音质 / 状态筛选、全选与分页，批量补全、升级、补信息、移至回收站；问题徽标悬停或点击可看具体问题。
- **体检与补全**：按歌曲聚合体检结果（音频质量 / 歌词 / 封面 / 标签 / 重复），支持按类型 / 关键词筛选与全选，可忽略某首歌某类问题不再提示；缺失歌词查询 LRCLIB、缺失封面匹配 iTunes；补全为后台分批队列（可暂停 / 继续 / 取消，重启可续），默认只写 `.lrc` + `.jpg` 旁车，可选内嵌（MP3 / FLAC，修改前备份）。
- **音质升级**：单一入口「检查音质升级」，后台多平台检索更高音质候选并按歌曲列出（可改选、试听后再升级），可设**目标音质**（默认无损及以上，可选 320K / 160K），已达目标的歌曲不再列出候选；原文件自动备份到 `.recycle/upgrade-backup` 后替换。
- **歌曲信息补全**：多平台对比歌名 / 歌手 / 专辑，由你选择采用哪个平台的信息，默认只记录到本地库（`data/musicmeta.json`，不改音频文件），整理命名模板会优先使用。
- **整理与迁移**：可保存 / 切换「整理标准」（目录模板 + 文件名模板 + 范围），目录模板（平铺 / 按歌手 / 按歌手+专辑 / 按平台 / 按歌单 / 按年 / 按年月）与文件名模板，空值自动省略；预览与执行都在后台分片运行并显示进度，**默认只列待整理项**（已整理不重复列出，同曲副本提示去「重复歌曲」，模板冲突只提示不改动、不再自动加序号），可勾选 / 全选 / 忽略后仅执行勾选，逐条显示成功/失败原因，执行中实时保存撤销记录，可一键撤销。
- **重复歌曲**：独立「重复歌曲」子页，纯本地检测——**完全重复**（文件大小一致 + 头尾 512KB 指纹一致）、**疑似重复**（歌名核心词 / 版本标签一致、歌手匹配、时长差 ≤ 5 秒；排除已归入完全重复的文件）；每组给出建议保留项（音质 → 大小 → 时长 → 目录层级 → 下载历史 → 文件名规范，可改选），标明各文件音质 / 大小 / 时长 / 路径差异，可勾选回收、先合并缺失的歌词 / 封面到保留项再回收其余、忽略本组，操作进入回收站可还原。
- **回收站**：删除 / 清理统一进入 `.recycle/日期/`，写入 `.nomedia` 与 `.plexignore`；按来源分组（手动回收 / 重复歌曲清理 / 音质升级备份 / 内嵌备份），可单文件还原 / 永久删除、清空本组；曲目页「移至回收站」提供 5 秒撤销提示。
- **界面**：黑白极简风格，桌面 / 飞牛子窗口 / 手机 App 响应式适配，无外部 CDN 依赖。
- **排障**：诊断日志按 5MB 自动轮转（`<数据目录>/logs/app.log`），记录启动环境、资源占用、慢请求、搜索与下载统计；「设置 → 关于」可导出诊断包（已脱敏，不含口令与 Cookie），并提供**端口占用检测**（安装/升级/修改端口时也会自动检测并提示占用）。
- **部署**：Docker Compose（镜像 `ghcr.io/nodis/lenomusic-web:latest`，[镜像页面](https://github.com/nodis/LenoMusic-Web/pkgs/container/lenomusic-web)）、docker run、飞牛 fpk（x86，统一网关接入，手机 App / 远程可访问，见 `docs/DEPLOY-fnOS.md`；已签名 fpk 与 `docker-compose.yml` 均可在 [Releases](https://github.com/nodis/LenoMusic-Web/releases) 附件下载）。

## 快速开始

### Docker Compose（推荐）

**Docker 镜像**：`ghcr.io/nodis/lenomusic-web:latest`　→　镜像页面：<https://github.com/nodis/LenoMusic-Web/pkgs/container/lenomusic-web>
（也可以在 GitHub Release 的附件里直接下载 `docker-compose.yml`：<https://github.com/nodis/LenoMusic-Web/releases>）

**方式一：直接复制下面的 `docker-compose.yml`**，保存为 `docker-compose.yml` 后在该目录执行 `docker compose up -d`：

```yaml
services:
  lenomusic-web:
    image: ghcr.io/nodis/lenomusic-web:latest
    # 想本地构建可改用：
    # build: .
    container_name: lenomusic-web
    restart: unless-stopped
    ports:
      # 宿主机端口默认 18333（与飞牛 fpk 一致）；想用别的端口：LENOMUSIC_PORT=8080 docker compose up -d
      # 容器内固定监听 8080，下面的 PORT 一般不用改
      - "${LENOMUSIC_PORT:-18333}:8080"
    volumes:
      - ./data:/data            # 口令 / 设置 / 下载历史 / 根目录配置
      - ./downloads:/downloads  # 下载的音乐文件（默认音乐库根目录）
      # - /vol1/1000/Music:/music:ro   # 可选：挂载自己的音乐目录（只读），再到应用「设置 → 音乐库与补全」添加
    environment:
      - TZ=Asia/Shanghai
      # - PORT=8080
```

**方式二：命令行拉取仓库后启动**：

```bash
git clone https://github.com/nodis/LenoMusic-Web.git
cd LenoMusic-Web
docker compose up -d
# 浏览器打开 http://<NAS-IP>:18333 ，默认账号 admin / 123admin456
# 想改用其他宿主机端口：LENOMUSIC_PORT=8080 docker compose up -d
```

默认挂载：`./data`（配置、历史、口令）与 `./downloads`（音乐文件）。需要音乐库扫描其他目录时，把目录加到 `docker-compose.yml` 的 `volumes` 里（例如 `./music:/music:ro`），再在应用「设置 → 音乐库与补全 → 添加目录」里选择。

### docker run

```bash
docker run -d --name lenomusic-web \
  -p 18333:8080 \
  -v /path/to/data:/data \
  -v /path/to/downloads:/downloads \
  -v /path/to/music:/music:ro \
  -e TZ=Asia/Shanghai \
  ghcr.io/nodis/lenomusic-web:latest
```

### 飞牛 fnOS（fpk）

两种安装方式：

- **应用中心安装**：在飞牛应用中心搜索「LenoMusic无损音乐下载器」安装，后续在应用中心更新。
- **手动安装（不想等应用中心更新时）**：到 [Releases](https://github.com/nodis/LenoMusic-Web/releases) 下载最新版的 **已签名安装包** `lenomusic-web_<版本>_x86.fpk`，在飞牛「应用中心 → 手动安装」里选择该文件即可（签名包可直接安装，无需开发者模式）。

详细说明（端口、权限、目录）见 `docs/DEPLOY-fnOS.md`。

## 环境变量

| 变量 | 默认值 | 说明 |
|---|---|---|
| `PORT` | `8080` | 服务监听端口（容器内默认 8080，宿主机映射端口由 compose 的 `LENOMUSIC_PORT` 决定） |
| `HOST` | `0.0.0.0` | 监听地址 |
| `LENOMUSIC_DATA` | `$XDG_CONFIG_HOME/LenoMusicWeb` | 服务数据目录（口令、设置、历史、根目录配置） |
| `LENOMUSIC_DOWNLOAD` | `$LENOMUSIC_DATA/downloads` | 音乐下载目录（默认根目录） |
| `LENOMUSIC_PUBLIC` | `public`（相对工作目录） | 前端静态文件目录 |
| `XDG_CONFIG_HOME` | — | 下载历史 / 设置目录（`LenoMusicDl/`）；Docker 中设为 `/data` |

## 目录结构

```
LenoMusic-Web/
├── server/
│   ├── app.leno        # HTTP 入口与全部 JSON 接口（LenoHTTP）
│   ├── state.leno      # 配置 / 搜索 / 下载队列 / 历史
│   ├── auth.leno       # 访问口令 / 会话 / 登录锁定
│   ├── roots.leno      # 音乐库多根目录 / 目录选择器
│   ├── diag_log.leno   # 诊断日志（轮转 / 环境与资源摘要 / 诊断包）
│   └── lib2.leno       # 体检 / 补全 / 回收站 / 整理 / 模板预览
├── public/index.html   # 单页前端（无构建、无外部 CDN）
├── core/               # 复用 LenoMusic 的纯逻辑模块（Apache-2.0，保留原版权头）
├── dist/lenomusic-web-linux-x64   # 预编译 Linux x64 单文件二进制
├── fnos/               # 飞牛 fpk 项目（manifest / cmd / config / wizard / app / 图标）
├── Dockerfile, docker-compose.yml
├── PRIVACY.md / TERMS.md  # 隐私政策 / 用户协议与免责声明
├── docs/               # 部署说明（DEPLOY-fnOS.md）与截图
└── .github/workflows/  # ghcr 镜像 / Release
```

## 接口一览（v0.2）

- 鉴权：`GET /api/auth/status`、`POST /api/login`、`POST /api/auth/logout|password|logout-all`
- 发现：`GET /api/search`、`POST /api/search/start`、`GET /api/search/status`、`POST /api/search/cancel`、`POST /api/download`、`POST /api/import/parse|link|match`、`GET /api/template`
- 下载：`GET /api/tasks`、`POST /api/tasks/cancel|clear`、`GET /api/history`、`POST /api/history/retry|delete|clear`
- 音乐库：`GET /api/library`、`POST /api/library/health|complete|dedupe`、`GET /api/library/complete/status`、`GET /api/roots`、`POST /api/roots/add|update|remove`、`GET /api/dirs`
- 整理 / 回收：`POST /api/organize/preview|apply|undo`、`GET /api/recycle`、`POST /api/recycle/restore|empty`
- 文件：`GET /api/files`、`POST /api/files/delete`、`GET /api/file`
- 设置：`GET /api/settings`、`POST /api/settings`、`GET /api/template/preview`
- 诊断：`GET /api/log/tail`、`GET /api/log/download`（`?diag=1` 返回诊断包）

## 问题反馈

- **反馈表单（推荐，匿名免登录，金山文档智能表单）**：<https://f.wps.cn/g/XibGe01a/>
- **GitHub Issues**：<https://github.com/nodis/LenoMusic-Web/issues>

应用内入口：**设置 → 关于 → 问题反馈**（新窗口打开表单）与 **复制诊断信息**（复制版本、运行环境与最近日志，已脱敏，不含歌名/关键词/口令）。反馈内容提交至金山文档表单，仅在您主动提交时发送，应用不会自动上报任何数据；请勿在反馈中填写音乐平台账号或口令。

## 许可与合规

Apache-2.0（见 `LICENSE` 与 `NOTICE`）。本项目仅供个人学习与测试使用。

- [隐私政策](./PRIVACY.md)
- [用户协议与免责声明](./TERMS.md)

使用边界：不提供 VIP 破解、付费墙绕过或 DRM 规避；不登录或保存任何音乐平台的账号、Cookie、Token；不内置平台商标与 Logo；不存储、不分发音乐内容，仅做公开检索与个人音乐库整理。下载内容版权归权利人所有，请于 24 小时内自行删除，不得传播或商用。若权利人认为本项目处理不妥，可通过 [Issue](https://github.com/nodis/LenoMusic-Web/issues) 联系，核实后我们会及时调整或下线相关功能。
