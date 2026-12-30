# LenoMusic 飞牛版（Web / Docker / fpk）整体方案与法务研判

日期：2026-12-29
基于：`cheng8214/LenoMusic`（Apache-2.0，LenoLang 原生实现）、`chongya369/music-downloader`（Deen 音乐下载器，Flask Web + Docker + 飞牛 fpk）、`nodis/LenoMusic`（本次 PR #41 分支）

---

## 一、结论摘要

1. **推荐做一个独立新仓库：`nodis/LenoMusic-Web`**（社区版，非官方），定位“LenoMusic 的无登录 Web / NAS 版”，主打 **免登录、免 VIP、公开检索下载、个人音乐库整理**。
2. **技术路线选“Leno 原生 Web 服务”**：用 LenoLang 自带的 `LenoHTTP` 写服务端，直接复用 LenoMusic 的下载引擎（酷我 / 网易云 / 酷狗 / QQ 四音源）、清单解析、匹配打分、模板、历史、查重升级等纯逻辑模块；前端用单页 HTML/CSS/JS（无构建、无外部 CDN）。已实测：`LenoHTTP + dl_engine` 可编译运行，`leno -p --pack-target=linux-x64` 可产出约 4–5 MB 的 Linux 单文件可执行程序。
3. **部署双形态**：
   - Docker / Docker Compose：`debian:bookworm-slim` + 单文件二进制 + `tini`，暴露 8080，`/data` 与 `/downloads` 持久化，带健康检查与日志轮转。
   - 飞牛 fnOS fpk：复用 Deen 已验证的 fpk 目录结构（manifest、9 个生命周期脚本、privilege、wizard/uninstall、桌面图标），用 `fnpack` 打包，数据落在 `TRIM_PKGVAR/data`，卸载时由用户选择“保留数据 / 删除数据”。
4. **不引入**：平台账号登录、Cookie、VIP 会员体系、Apple Music / AMDL（AGPL 组件）、任何付费内容破解、任何平台 Logo 商标。
5. **版权与合规**：新仓库采用 **Apache-2.0**（与 LenoMusic 一致），附 `LICENSE`、`NOTICE`、`README` 来源致谢与免责声明、`docs/LEGAL.md` 法务说明；对 Deen 只借鉴工程结构与交互思路，不复制其代码（其仓库未见明确 LICENSE 文件，若后续要复制其 fpk 脚本需先核实许可）。
6. **法务说辞的核心不是“24 小时免责”**，而是：工具中立、仅个人学习测试、不传播不商用、不绕过付费/DRM、尊重平台风控、接受权利人通知下架。24 小时删除条款只能作为使用约定和主观善意证据，不能替代合规。

---

## 二、产品定位与边界

### 2.1 定位
- 面向 NAS（飞牛 fnOS 优先）用户的**个人音乐检索与下载 Web 应用**。
- 最大特征：**不需要登录 QQ 音乐 / 网易云 / 酷狗 / 酷我账号，也不需要 VIP**；通过各平台公开搜索与公开音质接口获取音频。
- 交互：浏览器访问（手机 / 电脑均可），无需安装客户端；支持批量导入歌单、匹配确认、下载队列、历史去重、音乐库查重与音质升级、目录/文件名模板。

### 2.2 明确不做
- 不做账号体系、不做扫码登录、不保存 Cookie / Token。
- 不做会员内容破解、不做 DRM 绕过、不做付费音质解锁。
- 不做公开分享、不做在线播放平台、不做云盘同步。
- 不做商业运营、不做付费订阅。
- 不内置平台商标 / Logo / 官方 UI 素材。

### 2.3 功能清单（与桌面版对齐）
| 模块 | 功能 |
|---|---|
| 搜索 | 关键词搜索、多音源、格式/大小/时长展示、试听（可选，浏览器直接播放直链） |
| 导入歌单 | 网易云 / QQ / 酷狗公开歌单链接；CSV / M3U / M3U8 / TXT；模板下载；自动识别编码 |
| 匹配 | 打分分档（高置信 / 建议核对 / 低分 / 未匹配）、手动改关键词、手动选候选、换平台、暂停/停止、进度显示 |
| 下载 | 队列、并发与间隔设置、暂停 / 取消 / 重试、断点续传（引擎已有）、歌词 / 封面 / 内嵌 |
| 历史与去重 | 下载历史（5000 条）、导入记录、已下载 / 可能已下载 / 曾导入标注、下载前二次去重 |
| 目录与命名 | 平铺 / 按歌手 / 按歌手+专辑 / 按平台 / 按歌单、文件名模板、冲突策略 |
| 音乐库 | 扫描、查重（移到 `.recycle`）、音质升级（校验后替换）、整理 / 迁移（同步历史） |
| 设置 | 音源开关、并发/间隔/候选数、输出目录、模板、访问口令（可选） |

---

## 三、技术路线对比与选型

| 方案 | 说明 | 优点 | 缺点 | 结论 |
|---|---|---|---|---|
| A. Leno 原生 Web 服务（推荐） | `LenoHTTP` 写服务端，复用 LenoMusic 核心模块，编译为 Linux 单文件二进制，放进 Docker / fpk | 代码复用最高；体积小（~5MB）；不引入 Python；与 LenoMusic 同源同语言；作者已有 `LenoAriaServer` 同款先例 | 需要写 Web UI 与 HTTP 接口；LenoHTTP 多线程与全局状态需注意隔离 | **采用** |
| B. Python Flask 重写（Deen 路线） | 复用 Deen 的 Web 框架与 fpk 工程，重写无登录下载引擎 | Web 生态成熟、UI 组件多 | 需要把 LenoMusic 的四音源引擎在 Python 重写一遍；维护两套实现；与 LenoMusic 脱节 | 不采用 |
| C. GUI + Xvfb + noVNC | 把现有桌面版塞进容器，浏览器远程桌面 | 改动最小 | 体验差、资源占用高、手机难用、NAS 不友好 | 不采用 |
| D. 混合：Leno CLI + Python Web | Leno 编译命令行下载器，Python 做界面 | 实现简单 | 任务状态/暂停/进度/历史跨进程同步复杂 | 备选，不优先 |

### 3.1 已做的可行性验证
- `LenoHTTP` 与 `dl_engine.leno` 同时 import 可通过 `leno --check`。
- 运行 `LenoHTTP` 服务，`curl /` 返回 `{"ok":true,"name":"酷我"}`，说明下载引擎可在无 GUI 环境加载。
- `leno -p --onefile --pack-target=linux-x64` 产出 4.2 MB 单文件，运行后 HTTP 服务正常响应。
- 结论：方案 A 技术可行。

---

## 四、架构设计

### 4.1 目录结构（新仓库）
```
LenoMusic-Web/
├── LICENSE                 # Apache-2.0（与 LenoMusic 一致）
├── NOTICE                  # 来源与修改声明
├── README.md               # 介绍、部署、免责声明、致谢
├── docker-compose.yml      # 飞牛 / 群晖 / 通用 NAS 一键部署
├── Dockerfile              # debian-slim + 单文件二进制 + tini
├── .dockerignore
├── docs/
│   ├── PLAN.md             # 本方案
│   ├── LEGAL.md            # 法务研判与对外说辞
│   └── DEPLOY-fnOS.md      # 飞牛安装与排障
├── core/                   # 复用 LenoMusic 纯逻辑模块（保留原版权头）
│   ├── dl_engine.leno      # 搜索 / 直链 / 下载（四音源）
│   ├── songrow.leno
│   ├── import_list.leno
│   ├── import_row.leno
│   ├── import_match.leno
│   ├── match_score.leno
│   ├── playlist_link.leno
│   ├── name_template.leno
│   ├── dedupe.leno
│   ├── dl_history.leno
│   ├── import_history.leno
│   ├── library.leno
│   └── history_organize.leno
├── server/
│   ├── server.leno         # 入口：参数、配置、线程池
│   ├── routes.leno         # 路由表
│   ├── api_search.leno
│   ├── api_import.leno
│   ├── api_download.leno
│   ├── api_history.leno
│   ├── api_library.leno
│   ├── api_settings.leno
│   ├── tasks.leno          # 任务队列 / 状态机
│   └── cfg.leno            # 路径、端口、默认值
├── web/                    # 静态前端（无构建）
│   ├── index.html
│   ├── app.js
│   ├── style.css
│   └── icons/              # 自绘图标
├── fnos/                   # 飞牛 fpk 源目录
│   ├── manifest
│   ├── cmd/                # 9 个生命周期脚本
│   ├── config/privilege
│   ├── config/resource
│   ├── wizard/uninstall
│   └── app/ui/             # 图标与桌面入口
└── .github/workflows/
    ├── build-linux.yml     # 编译 linux-x64 二进制
    ├── docker.yml          # 构建镜像（可选推 ghcr.io）
    └── build-fpk.yml       # fnpack 打包 .fpk
```

### 4.2 复用与隔离
- `core/` 直接拷贝 LenoMusic 对应文件，保留原文件头与 Apache-2.0 声明，并在 `NOTICE` 写明“取自 cheng8214/LenoMusic，commit xxxx，修改内容”。
- 服务端通过 `import "../core/dl_engine.leno"` 使用；不 import 任何 `SDL3` / GUI 模块。
- `dl_engine` 的模块级变量（`PATH_TPL` / `NAME_TPL` / `CONFLICT`）是全局状态：Web 端下载队列采用**单一下载执行器**（一次只跑一批，串行或受控并发），避免并发任务互相覆盖模板；或改为把模板参数显式传入（后续小改）。
- 任务状态保存在内存 + `data/tasks.json`（定期落盘），重启后可恢复未完成任务或标记中断。

### 4.3 API 设计（JSON）
| 方法 | 路径 | 说明 |
|---|---|---|
| GET | `/api/health` | 健康检查（Docker / fpk 用） |
| GET/PUT | `/api/settings` | 读取 / 保存设置 |
| POST | `/api/search` | 关键词搜索（`keyword`, `sources`, `limit`） |
| POST | `/api/import/parse` | 解析链接 / 文本清单 / 上传文件 |
| POST | `/api/import/match` | 批量匹配（可暂停 / 停止） |
| POST | `/api/import/manual` | 手动匹配搜索 |
| POST | `/api/download` | 加入下载队列 |
| GET | `/api/tasks` | 任务列表与进度 |
| POST | `/api/tasks/{id}/pause` / `cancel` / `retry` | 任务控制 |
| GET | `/api/history` | 下载历史 / 导入记录 |
| POST | `/api/library/scan` | 扫描音乐库 |
| POST | `/api/library/upgrade` | 检查 / 升级音质 |
| POST | `/api/library/organize` | 整理 / 迁移（预览 + 执行） |
| GET | `/api/templates/{fmt}` | 下载 CSV / M3U8 / M3U / TXT 模板 |

### 4.4 前端
- 单页应用，原生 JS + CSS，无 npm / 无 CDN（NAS 内网可用）。
- 页面：搜索、导入歌单、下载队列、历史、音乐库、设置。
- 移动端自适应；表格在小屏可横向滚动。
- 轮询 `/api/tasks` 获取进度（2 秒一次）；大列表分页或虚拟滚动。
- 可选访问口令：设置环境变量 `LENOMUSIC_TOKEN` 后，首次访问输入口令，Cookie 保存；默认不启用（局域网）。

### 4.5 数据目录
```
/data/
├── settings.json
├── history.json
├── imports.json
├── tasks.json
├── logs/
└── downloads/        # 可在设置中改成 /downloads 挂载目录
```

---

## 五、Docker / Docker Compose 方案

### 5.1 镜像
- 基础镜像：`debian:bookworm-slim`（glibc，与 Linux 二进制一致）。
- 只装 `tini`、`ca-certificates`；不装 Python / 编译器。
- 拷贝 `LenoMusic-Web` 单文件二进制 + `web/` 静态资源。
- 非 root 用户运行（UID 1000，支持 `PUID` / `PGID` 环境变量，入口脚本按需调整）。
- `EXPOSE 8080`，`HEALTHCHECK` 访问 `/api/health`。
- 体积预计 80–120 MB（可进一步用 `scratch` / `distroless` 压缩，但保留 shell 便于排障）。

### 5.2 docker-compose.yml 要点
```yaml
services:
  lenomusic-web:
    image: ghcr.io/nodis/lenomusic-web:latest   # 或 build: .
    container_name: lenomusic-web
    restart: unless-stopped
    ports:
      - "8080:8080"
    volumes:
      - ./data:/data
      - ./downloads:/downloads
    environment:
      - TZ=Asia/Shanghai
      - LENOMUSIC_PORT=8080
      - LENOMUSIC_DATA=/data
      # - LENOMUSIC_TOKEN=可选访问口令
    healthcheck:
      test: ["CMD", "wget", "-qO-", "http://127.0.0.1:8080/api/health"]
      interval: 30s
      timeout: 5s
      retries: 3
    logging:
      driver: json-file
      options:
        max-size: "10m"
        max-file: "3"
```
- 中文注释说明端口、目录、权限（NAS 上 UID/GID 对齐）、升级方式（`docker compose pull && up -d`）。
- 提供 `README.Docker.md`，参照 Deen 的写法但自行撰写。

---

## 六、飞牛 fnOS fpk 方案

### 6.1 目录（参考 Deen 的 fpk 结构，自行重写脚本）
- `fnos/manifest`：`appname=lenomusic-web`、`display_name=LenoMusic Web`、`version`、`platform=x86`、`os_min_version`、`desktop_applaunchname`、`maintainer`、`source=thirdparty` 等。
- `fnos/cmd/`：
  - `main start|stop|status`：读取 `TRIM_APPDEST`、`TRIM_PKGVAR` 等环境变量；启动二进制；PID 文件、日志轮转；等待端口/健康检查通过再返回；停止时先 TERM 再 KILL。
  - `install_init` / `install_callback` / `upgrade_init` / `upgrade_callback` / `uninstall_init` / `uninstall_callback`：按 fnpack 要求提供；卸载向导支持“保留数据 / 删除数据”。
  - 卸载清理必须严格白名单校验路径（只删 `@appdata/@appconf/.../<appname>`），不碰用户自定义下载目录。
- `fnos/config/privilege`：`run-as: package`，独立用户/组。
- `fnos/config/resource`：`{}` 或按需声明。
- `fnos/wizard/uninstall`：数据保留/删除选项。
- `fnos/app/ui`：图标（自绘，不用平台 Logo）、桌面入口配置。
- 端口：默认 8080；如走 fnOS 统一网关，按 Deen 的 `GATEWAY_PREFIX` 方式适配（需真机验证）。
- 打包：`fnpack build` 产出 `.fpk`；可在 GitHub Actions 的 Debian 容器中构建。

### 6.2 与 Docker 的关系
- 两者共用同一个 Linux 单文件二进制和 `web/` 资源；Docker 镜像与 fpk 只是两种打包外壳。
- 优先完成 Docker（验证快、跨 NAS 通用），再做 fpk（需要真机验证网关与权限）。

---

## 七、与 Deen / LenoMusic 的借鉴边界与归属

### 7.1 从 LenoMusic 复用
- 直接复用 `dl_engine`、`import_list`、`import_match`、`match_score`、`playlist_link`、`name_template`、`dedupe`、`dl_history`、`import_history`、`library`、`history_organize` 等模块（Apache-2.0）。
- 保留每个文件的版权头；在 `NOTICE` 中写明来源仓库、commit、修改说明。
- 新仓库同样采用 Apache-2.0，满足许可证的“保留声明 + 说明修改”要求。

### 7.2 从 Deen 借鉴（不复制代码）
- 借鉴点：Docker / Compose 的工程化组织、飞牛 fpk 的目录结构与生命周期脚本思路、Web UI 的信息架构（搜索 / 导入 / 任务 / 历史 / 音乐库 / 设置）、卸载数据保留/删除向导、健康检查与日志轮转。
- 边界：Deen 仓库未见到明确的 LICENSE 文件（其 Dockerfile 标签写 MIT）；在核实之前，**不复制其源码、脚本、文档原文**，只参考公开的工程模式并自行实现。若后续要复用其 fpk 脚本，先确认许可证并在 NOTICE 中注明。
- 不引入 Deen 的账号 / Cookie / VIP / 定时同步 / Apple Music(AMDL, AGPL-3.0) 等模块，避免许可证与合规复杂度。

### 7.3 致谢
- README 与 NOTICE 明确致谢：
  - LenoMusic / LenoLang 作者 cheng8214；
  - Deen 音乐下载器作者 chongya369 及贡献者；
  - 所有提出 issue / PR / 测试反馈的社区成员。

---

## 八、法务研判与对外说辞

> 以下为工程与合规建议，不构成正式法律意见；正式商用或大规模分发前建议咨询执业律师。

### 8.1 风险点
1. **音乐著作权**：下载音频涉及复制权；若再分发、公开传播、商用，风险显著上升。个人学习研究使用在《著作权法》下有合理使用空间，但边界有限。
2. **平台服务条款**：各音乐平台的用户协议通常禁止自动化抓取、批量下载；本工具不登录、不携带 Cookie、不绕过登录与付费墙，但仍可能触及平台条款。
3. **不正当竞争 / 技术措施**：若绕过 DRM、破解 VIP 音质，风险高；本项目明确不做。
4. **商标与装潢**：使用平台名称做兼容性说明属于指称性使用，但不得使用平台 Logo、官方图标、界面素材，不得暗示官方合作。
5. **许可证合规**：复用 Apache-2.0 代码需保留 LICENSE、NOTICE、版权声明并说明修改；不得引入 AGPL 组件而不开源。
6. **GitHub / 托管平台政策**：可能收到 DMCA 或平台投诉；需有联系渠道与快速下架机制。

### 8.2 风险控制措施（产品层面）
- 不登录、不保存任何平台账号 / Cookie / Token。
- 不破解 VIP / 付费音质 / DRM；只使用公开可访问的搜索结果与公开音质。
- 默认低并发、请求间隔（已有 1.5 秒默认间隔，可调高）；不做高频抓取。
- 不内置平台 Logo / 商标；图标自绘。
- 不提供公开分享、在线播放站点、批量分发功能。
- 默认仅局域网使用；可选访问口令。
- 日志不记录敏感信息。

### 8.3 仓库与文档层面的声明（建议原文）
- README 顶部显著位置：
  > 本项目为个人学习与技术研究用途的开源工具，非官方项目，与任何音乐平台无关。请勿用于商业用途、公开传播或任何侵犯著作权的行为。下载内容请于 24 小时内删除。使用者应自行遵守所在地法律法规及平台服务条款。
- `docs/LEGAL.md`：详细说明工具中立性、不绕过付费/DRM、个人使用边界、权利人通知渠道（GitHub Issue / 邮箱）、下架承诺。
- `NOTICE`：来源与许可证声明。
- `CONTRIBUTING.md`：贡献者需保证代码原创或兼容 Apache-2.0，不提交破解/绕过付费的代码。
- 每个 release 附带 `LICENSE`、`NOTICE`、`DISCLAIMER.md`。

### 8.4 对外说辞（建议）
- 对社区：
  > LenoMusic-Web 是 LenoMusic 的社区 Web/NAS 版，复用其 Apache-2.0 开源的下载与整理核心，参考了 Deen 音乐下载器的 Docker/飞牛打包思路。它不登录账号、不破解会员，只做公开检索与个人音乐库整理；请用于个人学习测试，下载内容 24 小时内删除，不要商用或传播。
- 对权利人 / 平台：
  > 本项目不提供任何破解、绕过付费墙或 DRM 的功能，不存储、不分发音乐内容；仅作为个人使用的检索辅助工具。如您认为本项目不当，请通过 Issue 联系，我们会在核实后及时调整或下架相关功能。
- 对“24 小时条款”的准确表述：
  > “24 小时内删除”是使用约定与善意提示，不能当然免除法律责任；真正降低风险的是个人使用、不传播、不商用、不绕过付费。请在 README 中如实表述，不夸大为“免责金牌”。

### 8.5 许可证选择
- 新仓库：**Apache-2.0**（与 LenoMusic 一致，便于合并与再分发，含专利授权条款）。
- 保留 LenoMusic 原 `LICENSE` 与版权声明；`NOTICE` 写明修改。
- 不引入 AGPL / 闭源二进制。

---

## 九、里程碑与工作量

| 阶段 | 内容 | 预计 |
|---|---|---|
| M0 | 新仓库骨架：LICENSE / NOTICE / README / docs / 目录结构 | 0.5 天 |
| M1 | LenoHTTP 服务骨架 + 设置/健康检查 + 搜索 API + 最小前端 + Docker/Compose | 2–3 天 |
| M2 | 导入歌单（链接/文件/模板/匹配/手动匹配/暂停停止）+ 下载队列/历史/去重 | 3–5 天 |
| M3 | 音乐库（扫描/查重/升级/整理）+ 设置页（模板/音源/并发） | 2–3 天 |
| M4 | 飞牛 fpk（manifest/生命周期/卸载向导/图标）+ CI 构建 | 1–2 天 |
| M5 | 法务文档、使用文档、真机测试、v0.1.0 发布 | 1–2 天 |
| 合计 | | 约 10–15 个工作日 |

---

## 十、风险与验证清单

1. **LenoHTTP 多线程与全局状态**：`dl_engine` 的模板/冲突变量是模块级全局；Web 端需单下载执行器或参数化改造。
2. **任务持久化**：服务重启后任务恢复策略（未完成标记为中断，可重试）。
3. **大歌单性能**：匹配任务后台执行，前端轮询；分页显示；限制同时匹配数。
4. **平台接口变化**：搜索/直链失败要有清晰提示，不无限重试。
5. **文件权限**：Docker / fpk 运行用户对挂载目录的读写权限；文档给出 `chown` / PUID 指引。
6. **飞牛网关**：是否需要 Unix Socket / 前缀路径；需真机验证。
7. **合规复核**：发布前检查 README 免责声明、NOTICE、LICENSE、无平台 Logo、无破解功能。
8. **安全**：可选访问口令；文件路径参数防目录穿越（只允许在配置的输出目录内操作）。

---

## 十一、需要你确认的 3 件事

1. **仓库名**：建议 `nodis/LenoMusic-Web`（社区版，非官方）；如想叫 `lenomusic-fnos` / `lenomusic-nas` 也可以。
2. **是否公开仓库**：建议先 Public + Apache-2.0，方便社区与作者看到来源；也可以先 Private 开发，稳定后再公开。
3. **是否接受“Leno 原生 Web”路线**（而不是 Python 重写）：这样能最大化复用你已提交的 LenoMusic 代码，体积小、维护一套逻辑。

---

## 十二、下一步（我可以直接做）

1. 在 `nodis` 下创建 `LenoMusic-Web` 仓库，提交 LICENSE / NOTICE / README / docs（含本方案与法务说明）。
2. 搭建 `server.leno` + `web/` 最小可运行版本（搜索 + 下载 + Docker Compose）。
3. 逐步补齐导入歌单、音乐库、fpk。
4. 所有 GitHub 操作我来做；遇到需要你确认的（仓库公开/私有、名称）再问你。

---

## v0.2.0 实施记录（2026-12-29）

已落地：

- 访问口令（admin / 123admin456，PBKDF2-HMAC-SHA256 哈希，Cookie 会话 30 天，连续 5 次失败锁定 5 分钟，可改密 / 退出所有登录）。
- 音乐库多根目录（roots.json，每个根目录可设只读 / 含子目录）、目录选择器（只列应用可见目录 + 手动输入入口）。
- 体检：音频质量 / 歌词 / 封面 / 标签 / 重复五类；区分旁车与内嵌（仅内嵌不报缺失），可筛选、按类型批量、全局补全。
- 补全：LRCLIB 歌词 + iTunes 封面；默认只写旁车 `.lrc` / `.jpg`；可选「旁车 + 内嵌」「仅内嵌」，内嵌前自动备份到 `.recycle/embed-backup/`；后台任务进度 + 自动复检。
- 整理：目录模板（平铺 / 歌手 / 歌手+专辑 / 平台 / 歌单 / 年月 / 年份）、文件名模板、变量扩展、预览、冲突提示、执行、撤销（organize-log.json）。
- 回收站：`.recycle/日期/`，写入 `.nomedia` 与 `.plexignore`，支持列表 / 还原 / 清空。
- 界面：C+ 黑白极简、四个一级入口（发现 / 下载 / 音乐库 / 设置）、响应式（≥1180 侧栏 / 900–1179 图标栏 / <900 底部 Tab）、iframe 适配、登录页、下载进度胶囊。
- 飞牛 fpk：`fnos/` 项目（manifest / config / cmd / wizard / app/ui / 图标），`scripts/build-fpk.sh`，`docs/STORE.md` 商店文案。
- Docker：`Dockerfile`、`docker-compose.yml`、ghcr 工作流沿用；新增 `XDG_CONFIG_HOME=/data` 已配置。

未做（按约定）：ReplayGain、播放列表 / 收藏 / 订阅歌单 / 定时同步、桌面快捷键；统一网关（Unix Socket）留待后续评估。


## v0.2.1 修复记录（2026-12-29）

- 改用飞牛统一网关（gatewaySocket + gatewayPrefix），新增静态编译的 `fnos-bridge` 把 Unix Socket 转发到本地 TCP；前端 API 使用网关前缀相对路径，解决手机 App / 远程打不开的问题。
- 目录选择器不再列出系统目录：飞牛下通过开放 API 查询共享 / 用户授权目录，Docker 下只列挂载卷；手动输入可读路径仍允许。添加目录后不再自动扫描，由用户点击「扫描」。
- 登录页在默认口令状态下预填 admin / 123admin456；登录按钮显示「登录中…」与错误提示；新口令哈希迭代次数调整为 120000（NAS 上更快，兼容旧哈希）。
- 音乐库曲目页新增关键词与音质筛选；新增「音质升级」页（检查可升级曲目 → 下载更高音质 → 校验时长 → 原文件备份到 `.recycle` → 替换）。
- 重新设计应用图标（圆角深色底 + 白色音符 + 青绿点缀），同时提供 `icon_64/256.png` 与 `icon-64/256.png` 两种命名。
- 文档与商店文案统一标注「社区非官方飞牛 NAS 版，基于 cheng8214/LenoMusic」，保留 Apache-2.0 与致谢。

## v0.2.2 实施记录（2026-12-30）

- **目录选择器**：修复飞牛授权接口响应解析（`data.paths` 对象与 `data` 数组两种格式都兼容），`/api/roots` 返回诊断信息（uid / 共享与用户接口 code）；目录选择器只列授权目录 + 应用数据/下载目录；Docker 模式只列挂载卷；手动输入允许可读路径；添加后不自动扫描。
- **曲目页**：新增状态筛选（全部 / 重复 / 可回收重复 / 缺歌词 / 缺封面 / 缺标签 / 有问题 / 干净）、全选 / 清空、批量栏（补全 / 检查音质升级 / 补歌曲信息 / 回收所选重复项）。
- **体检与补全**：体检按歌曲聚合（每首一行，多问题标签 + 详情），支持关键词 / 类型 / 只看可补全筛选与全选；新增忽略（`data/ignores.json`）；补全改为后台分队列（可暂停 / 继续 / 取消，`data/comp-job.json` 断点续跑，无 200 上限，worker 每 20 首停顿 300ms）。
- **模板空值**：新增 `clean_rendered`：渲染后清空括号、压缩重复分隔符、去掉首尾分隔符；目录空段丢弃；文件名为空回退原文件名。
- **音质升级**：单一入口「检查音质升级」，后台异步任务（`gPrev` + 轮询状态），每首跨平台检索并探测候选体积（限时预算），按歌曲列出多平台候选（可改选 / 试听）；应用升级前备份到 `.recycle/upgrade-backup` 再替换。
- **歌曲信息补全**：`/api/meta/preview` 多平台对比、`/api/meta/apply` 只记录到 `data/musicmeta.json`（不改音频），整理命名模板补空使用。
- **导入歌单**：批次持久化（`data/imports.json`）、历史批次列表 / 打开 / 删除；默认复用历史匹配（同歌名+歌手），可强制重新匹配全部；后台低速匹配（默认 2 秒/请求，可设 0.5–3 秒）支持暂停 / 继续 / 停止，关闭页面不中断；匹配结果逐行落盘。
- **单曲搜索**：前端按歌名+歌手分组，标注推荐版本、本地已有（音质）、历史下载、比本地音质好；支持试听；搜索阶段对 QQ / 酷狗缺体积的候选取前 2 条补体积（限时 1500ms）。
- **试听**：复用 `eng.directurl` 直链，HTTP Range 只取前 1.5MB（约 30 秒）缓存到 `data/preview-cache/`，按文件头识别真实格式。
- **应用名称**：飞牛 `display_name` 改为「LenoMusic无损音乐下载器」（应用中心搜索只检索名称）；桌面图标（`app/ui/config` title）仍为 `LenoMusic`。
- 修复：体检 `fixable` 字段类型；补全队列 pending 裁剪错位；强制匹配清空旧结果未落盘；试听整曲下载阻塞。

## v0.2.3 修复记录（2026-12-30）

- 现象：v0.2.2 在飞牛点「音乐库 → 扫描」时应用闪退。
- 根因：扫描为同步请求，590 个文件实测 67 秒（每首 readTag + 解码器 ≈ 0.12s），超过飞牛统一网关等待阈值即被判定超时/异常退出；体检、歌曲信息补全、整理预览也有同类长时间同步请求。
- 修复：
  - 扫描改为后台分片任务（`/api/library/scan/start` + `/api/library/scan/status`，每轮约 1.5s 预算），前端显示「扫描中 done/total」，可离开页面。
  - 体检改为后台分片任务（`/api/library/health` + `/api/library/health/status`），页面显示进度。
  - 新增扫描缓存 `data/scan-cache.json`（按 路径+mtime+size 命中），二次扫描秒开；`local_index` / `organize_preview` / `dedupe` 改用缓存扫描。
  - 曲目与体检列表分页渲染（每页 150 条 + 「显示更多」）。
  - 歌曲信息补全（`/api/meta/preview` + `/status`）改为后台分片检索并显示进度。
  - 修复写缓存时行数组被 `mark_keeps` 就地改写的问题（缓存存副本）；体检重复统计恢复正确。
  - 启动时主线程预热音频库（`lib2.warmup_audio`）。

## v0.2.4 修复记录（2026-12-30）

- 现象：在「整理与迁移」执行整理后部分失败，随后应用闪退；体检页缺少明显的全选 / 筛选。
- 根因：
  1. 整理预览/执行仍是**同步请求**，`organize_apply` 内部又调用一次 `organize_preview`（对 928 首库需读全库标签，可达数分钟），超过网关等待上限即闪退。
  2. 同名目标（同歌多份、不同歌同模板）在预览里只计数不区分批次内冲突，执行时第二个起直接失败，且失败原因只在接口返回、界面不显示。
- 修复：
  - 整理预览 / 执行改为后台分片任务（`/api/organize/preview`、`/api/organize/apply` 仅启动，`/api/organize/status` 轮询；每轮约 1.2 秒预算），前端显示进度条与「整理中 x / y · 成功 a 失败 b」。
  - 执行结果逐条返回并渲染：成功「已移动」，失败显示具体原因。
  - 同名目标在批次内/磁盘上冲突时自动生成 `名称 (2).mp3`、`(3)`…，不再静默失败。
  - 撤销日志改为执行开始即建条目、每轮追加保存，执行中途中断也能撤销已移动的文件。
  - 体检页：表头新增全选复选框（三态），工具栏新增「问题类型」下拉（全部 / 音频 / 歌词 / 封面 / 标签 / 重复）并与顶部统计卡片联动，新增「已选 N 首」计数。

## v0.2.5 记录（2026-12-30）

- 整理改为幂等：
  - 新增整理标准 `data/organize-standards.json`（保存 / 同名更新 / 删除 / 当前项）与接口 `/api/organize/standards`、`/standards/save`、`/standards/delete`。
  - 分类为 5 类：`done` 已符合模板 / `todo` 待整理 / `copy` 同曲已有整理后文件（重复副本）/ `conflict` 模板冲突（目标已有另一首歌）/ `ignored` 已忽略（`data/organize-ignores.json`，接口 `/api/organize/ignore`）。
  - 去掉「目标已存在自动加序号 (2)(3)」：冲突只提示，绝不自动改名/覆盖；执行只移动「待整理」且只处理勾选项（`paths`）。
  - 前端默认只显示待整理；可勾选「显示已整理/副本/冲突/已忽略」全量查看（换新模板时），支持状态下拉、勾选全部待整理、清空勾选、忽略/取消忽略。
- 重复歌曲子页：
  - `DupJob` 后台分片（scan → fp → group），接口 `/api/dup/start`、`/api/dup/status`、`/api/dup/ignore`、`/api/dup/ignores`、`/api/dup/recycle`、`/api/dup/merge`。
  - 完全重复：按大小分组，大小相同才计算头 512KB + 尾 512KB 的 MD5 指纹（`crypto.md5`），指纹相同成组。
  - 疑似重复：歌名核心词 + 版本标签分桶，歌手匹配且时长差 ≤ 5 秒聚类，排除已归入完全重复的文件。
  - 建议保留排序：音质档位 → 大小 → 时长 → 目录层级 → 有下载历史 → 文件名规范 → 非「(n)」副本 → 路径字典序；组内可改选保留。
  - 合并：保留项缺歌词/封面时从其他副本复制旁车，再回收其余；回收来源标记 `dup`。忽略分组 `data/dup-ignores.json` 可恢复。
- 回收站来源：`data/recycle-sources.json`（rel → manual/dup/upgrade/embed）；升级替换备份在 `poll_upgrade` 成功后标记 `upgrade`；`recycle_list` 返回 source/sourceLabel；`recycle_empty(root, source)` 按来源清空；新增 `recycle_purge` 永久删除单个文件（`/api/recycle/purge`）；还原时清掉来源标记。
- 前端体验：曲目页问题徽标 `title` + 点击浮层（`#issueModal`）；「回收」→「移至回收站」+ 5 秒撤销条（`/api/recycle/restore`）；回收站按来源分组显示，支持还原 / 永久删除 / 清空本组；设置→音乐库与补全新增「已忽略的体检问题」恢复列表；设置→关于新增「运行日志」查看最近 200 行 / 下载（`/api/log/tail`、`/api/log/download`，日志路径取 `TRIM_PKGVAR/lenomusic-web.log`）。
- 版本 0.2.5（state / manifest / Dockerfile / README / 部署与商店文档）。
