# LenoMusic-Web

> **社区版 · 非官方项目**。LenoMusic 的无登录 Web / NAS 版：浏览器访问，支持 Docker Compose 与飞牛 fnOS fpk 部署。

LenoMusic-Web 复用 [LenoMusic](https://github.com/cheng8214/LenoMusic)（Apache-2.0）的 Leno 原生下载与整理核心，参考 [Deen 音乐下载器](https://github.com/chongya369/music-downloader) 的 Web / Docker / 飞牛打包工程思路，做一个适合放在 NAS 上长期运行的 Web 版。

## 特点

- **免登录**：不需要 QQ 音乐 / 网易云 / 酷狗 / 酷我账号，不保存 Cookie / Token。
- **免 VIP**：不破解会员、不绕过 DRM，只使用公开搜索与公开音质。
- **Web 界面**：手机、电脑浏览器直接用，适配 NAS 内网访问。
- **批量导入歌单**：网易云 / QQ 音乐 / 酷狗公开歌单链接；CSV / M3U / M3U8 / TXT 清单；提供模板下载。
- **匹配确认**：匹配度分档（高置信 / 建议核对 / 低分 / 未匹配），支持手动改关键词、手动选候选、换平台、暂停 / 停止。
- **下载管理**：队列、进度、暂停 / 取消 / 重试、断点续传、歌词 / 封面 / 内嵌。
- **去重与记录**：下载历史、导入记录、已下载 / 可能已下载 / 曾导入标注、下载前二次去重。
- **目录与命名**：平铺 / 按歌手 / 按歌手+专辑 / 按平台 / 按歌单；文件名模板；冲突策略。
- **音乐库**：扫描、查重（移到 `.recycle`）、音质升级、按模板整理 / 迁移并同步历史。
- **双部署**：Docker / Docker Compose、飞牛 fnOS `.fpk`。

## 状态

方案与仓库骨架已建立，功能开发中（详见 [docs/PLAN.md](docs/PLAN.md)）。

## 部署（规划）

### Docker Compose

```bash
git clone https://github.com/nodis/LenoMusic-Web.git
cd LenoMusic-Web
docker compose up -d
# 浏览器打开 http://<NAS-IP>:8080
```

### 飞牛 fnOS

从 Releases 下载 `.fpk`，在「应用中心 → 手动安装」上传安装；数据保存在 fnOS 应用数据目录，卸载时可选择保留或删除数据。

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
