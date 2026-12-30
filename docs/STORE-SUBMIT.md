# 飞牛应用中心上架 · 步骤与材料清单（LenoMusic-Web v0.2.5）

> 依据飞牛应用开放平台官方文档（2026-12-30 核对）：
> - 上架应用：https://developer.fnnas.com/docs/quick-started/publish-application/
> - 应用签名：https://developer.fnnas.com/docs/quick-started/app-signing/
> - fnpack：https://developer.fnnas.com/docs/cli/fnpack/
> - 上架协议与审核规则：https://developer.fnnas.com/app-publishing/
> - 开发者中心：https://developer.fnnas.com/console

## 进度（2026-12-30 更新）

- ✅ 开发者账号已注册：开发者 ID `dev_6e93ac3f1e`，开发者名称 `白起(nodis)`
- ✅ 应用已在开发者中心创建：`LenoMusic无损音乐下载器`（包名 `lenomusic-web`），已停在「新版本 → 上传 .fpk」
- ✅ manifest 已对齐：`maintainer` / `distributor` = `白起(nodis)`，`checkport = true`
- ✅ 入口权限已设为仅 NAS 管理员可见（`allUsers=false` + `readonly`），服务端校验 `X-Trim-Isadmin`（非管理员 403）
- ✅ 隐私政策 `PRIVACY.md` / 用户协议 `TERMS.md` 已写入仓库并公开
- ⏳ 待你操作：在开发者中心「开发者证书」页上传 `signing/developer.csr`，下载 `developer.crt` 发给我
- ⏳ 我收到证书后：`fnpack` 导入证书 → 签名打包 → 交付签名版 fpk → 你上传「新版本 → 上传 .fpk」

## 一、总体结论

- 应用：`lenomusic-web` / 显示名 `LenoMusic无损音乐下载器` / 版本 `0.2.5` / 平台 `x86` / 最低系统 `1.2.0`。
- 形态：Native 应用（单文件二进制 + 统一网关 Unix Socket，本机 `127.0.0.1:18333` 仅回环监听），`run-as=package`，不用 root，无外部运行时依赖。
- 现状：v0.2.5 功能与测试包已完成（本地模拟飞牛生命周期与页面回归通过），但**还没有签名**。
- 官方流程固定为：注册开发者账号（人工审核 + 邮件激活 + 实名/主体验证）→ 申请开发者证书（上传 CSR，平台签发）→ 用证书 `fnpack build` 签名打包 → 开发者中心创建应用、上传签名 fpk 并等待解析 → 填写商店材料与审核说明 → 提交审核 → 审核通过后手动「发布上线」。
- 真正卡住流程的只有两件必须由账号本人完成的事：**开发者账号注册（邮箱验证码 + 实名）**、**登录开发者中心上传 CSR / 上传安装包**。其余证书生成、签名、打包、截图、隐私政策、文案、审核说明、校验都由我来做。

## 二、分工

| 环节 | 我来做 | 需要你做 |
|---|---|---|
| 开发者账号 | 写好申请说明文案、确定开发者名称 | 注册页填资料、收邮箱验证码、提交；按邮件激活并完成手机号/实名认证 |
| 证书申请 | 本地生成私钥 + CSR（已完成，CSR 见 `signing/developer.csr`） | 登录开发者中心 → 证书管理 → 上传 CSR → 下载证书 `developer.crt` 发给我 |
| 合规材料 | 撰写并公开 PRIVACY.md（隐私政策）、TERMS.md（用户协议/免责声明），更新 README / STORE 文案；重拍干净演示截图 | 确认隐私政策与开发者名称 |
| 签名打包 | `fnpack cert import` → `fnpack build` 签名打包，核对包内 `META-INF/signature.json`、`checksums.json`、`developer.crt`，本地模拟飞牛启停/安装/升级/卸载与页面冒烟 | 可选：在自己飞牛 NAS 手动安装签名包验证 |
| 提交审核 | 给出开发者中心逐字段填写表、商店截图、审核说明 | 登录开发者中心创建应用、上传签名 fpk、复制粘贴文案、提交审核 |
| 发布上线 | 告知操作位置与发布后检查项 | 审核通过后点「发布上线」 |

## 三、你要做的 4 件事（按顺序）

### 第 1 件事：申请开发者账号（必须本人）

1. 打开 https://developer.fnnas.com/console/register （或从 https://developer.fnnas.com/console 点「申请账号」）。
2. 填写字段：
   - **开发者名称**：用于应用商店署名，**创建后不可修改**。建议填 `nodis`（与 manifest 的 `maintainer/distributor`、GitHub 账号一致）。如果填别的名字（个人实名或团队名），告诉我，我把 manifest 的 `maintainer`、`distributor` 改成一致再签名。
   - **开发者邮箱**：你自己的邮箱。
   - **验证码**：点「发送验证码」后到邮箱查 6 位验证码。
   - **申请说明**：把下面这段复制进去（可按需微调）。

```text
应用名称：LenoMusic无损音乐下载器（包名 lenomusic-web）
应用形态：Native 应用，x86，最低 fnOS 1.2.0，接入统一网关，不依赖 Docker 或外部运行时。

应用功能：
面向飞牛 NAS 个人用户的本地音乐库管理与公开音乐检索工具。主要功能包括：多音源公开搜索与试听、下载队列与历史、公开歌单/清单导入匹配、多根目录音乐库扫描与体检、歌词/封面补全、音质升级候选、歌曲信息补全、目录模板整理、重复歌曲检测、回收站。

合规说明：
1. 不登录任何音乐平台账号，不保存 Cookie/Token，不破解 VIP/DRM，不提供会员绕过；
2. 不内置音乐平台商标/Logo；
3. 无开发者后台、无统计埋点、无广告或崩溃上报 SDK，配置/历史/音乐文件全部保存在用户本机；
4. 以普通包用户（run-as=package）运行，不使用 root；通过飞牛统一网关提供 Web 入口，并自带访问口令鉴权（首次登录后可修改默认口令）；
5. 仅访问用户在应用内授权/添加的音乐库目录与下载目录，所有路径接口做根目录内校验；
6. 本应用为 Apache-2.0 开源项目（https://github.com/nodis/LenoMusic-Web），基于 cheng8214/LenoMusic 开源核心的社区非官方 Web/NAS 版，定位为个人学习与测试用途，不传播、不商用；
7. 首个提交版本 v0.2.5（x86）。审核无需专用测试账号，默认账号 admin / 123admin456，登录后可在「设置 → 安全与访问」修改口令。
```

3. 勾选同意《飞牛开发者中心服务协议》和《飞牛应用上架协议》，提交申请。
4. 审核通过后按邮件中的激活链接设置密码，按页面要求完成手机号、身份证件/主体资质验证。
5. 激活后把开发者名称告诉我（确认与 manifest 一致）。

### 第 2 件事：上传 CSR、下载开发者证书

1. 登录 https://developer.fnnas.com/console，进入开发者证书管理页面。
2. 上传文件：`signing/developer.csr`（本清单同目录；**只上传 CSR，绝不上传私钥**）。
3. 平台签发后下载证书，通常命名 `developer.crt`。
4. 把 `developer.crt` 上传到对话里发给我（或放入工作区），我来导入、校验并签名打包。

> 私钥已在本机生成并保存在 `/home/lingxi/workspace/signing/lenomusic-web-20261230/developer.key`（权限 600，不在 Git 仓库，不会打进 fpk）。证书是一套私钥配套签发的，请勿删除私钥。

### 第 3 件事：在自己的飞牛 NAS 上验证签名包（可选但建议）

我签好包后会把 `lenomusic-web_0.2.5_x86.fpk` 发你，在飞牛「应用中心 → 手动安装」上传安装，重点确认：

- 手动安装不出现「未经验证应用安全」提示，能正常通过签名校验；
- 桌面点击图标能从 `/app/lenomusic-web` 打开，能登录；
- 启动 / 停止 / 重启正常，应用中心显示运行状态；
- 设置→音乐库与补全添加授权目录、扫描、体检、清理补全、整理、重复歌曲、回收站各走一遍；
- 修改口令并重新登录；
- 卸载后数据按预期保留/删除（应用数据在 TRIM_PKGVAR）。

### 第 4 件事：开发者中心创建应用、上传与提交审核

我会把下面「五、开发者中心字段文案」里每一项都写成可直接复制的文本。你登录后在开发者中心：

1. 创建应用，应用 ID / 包名填 `lenomusic-web`。
2. 上传我给你的**签名版** `lenomusic-web_0.2.5_x86.fpk`，等待解析完成，核对解析出的包名、版本 0.2.5、平台 x86、最低系统版本 1.2.0。
3. 填写商店名称、简介、介绍、更新说明、分类、图标、截图、隐私政策 URL、用户协议 URL、支持地址、源代码 URL。
4. 填写审核说明，提交审核。
5. 审核通过后，在开发者中心点「发布上线」。

## 四、开发者中心字段文案（可直接复制，随最终版同步）

> 正式文案以仓库 `docs/STORE.md` 为准；提交前我会再核对一次是否与 v0.2.5 代码一致。

- **应用名称**：LenoMusic无损音乐下载器
- **一句话简介**：本地音乐下载与音乐库管理工具：多音源公开搜索、歌单导入、音频体检、歌词封面补全、整理与重复歌曲检测，数据全部保存在你自己的 NAS 上。
- **分类建议**：影音 / 工具类（以页面实际分类为准）
- **详细描述**：见 `docs/STORE.md` 与《飞牛商店文案与审核说明.md》的「应用介绍（商店页面）」
- **更新说明（v0.2.5）**：见 `docs/STORE.md` 的「更新说明（v0.2.5）」
- **隐私政策 URL**：https://github.com/nodis/LenoMusic-Web/blob/main/PRIVACY.md （待我补充文件并推送）
- **用户协议 / 免责声明 URL**：https://github.com/nodis/LenoMusic-Web/blob/main/TERMS.md （待我补充文件并推送）
- **支持地址 / 联系方式**：https://github.com/nodis/LenoMusic-Web/issues
- **源代码地址**：https://github.com/nodis/LenoMusic-Web
- **图标**：使用 `fnpack` 包内 `ICON_256.PNG`（256×256，圆角深色底 + 白色音符 + 青色圆点；如需 512×512，我可放大输出）
- **截图**：我重拍干净的演示环境截图（不出现测试路径），见 `screenshots/`
- **审核说明**：见《飞牛商店文案与审核说明.md》「审核说明」，并在提交前按下面「六、可能被问到的问题」补充声明

## 五、提交前合规检查（我来核对）

- [ ] 提交包是证书签名包（不是 `--nosign`），包内 `META-INF/signature.json`、`META-INF/checksums.json`、`META-INF/developer.crt` 存在
- [ ] 包名 `lenomusic-web`、版本 `0.2.5`、平台 `x86`、最低系统 `1.2.0` 与开发者中心解析一致
- [ ] 图标 `ICON.PNG` 64×64、`ICON_256.PNG` 256×256，≤1024KB，视觉一致
- [ ] 截图均为真实界面，无测试路径/占位页
- [ ] 隐私政策与用户协议已公开可访问
- [ ] `run-as=package`（非 root）
- [ ] 仅统一网关入口，本机回环端口；无公网端口暴露
- [ ] 所有文件接口仅允许已配置根目录内路径，做规范化校验
- [ ] 默认口令登录后提示修改
- [ ] 不含音乐平台 Logo / 商标，文案强调个人学习与测试、不破解 VIP/DRM

## 六、可能被问到或被拒的点与应对

1. **音乐下载类的版权合规**：飞牛应用中心已有「柠檬音乐」「Deen音乐下载器」等同类应用上架，说明品类可提交；文案要突出「本地音乐库管理 + 公开检索、个人学习与测试、不破解 VIP/DRM、不登录账号、不传播不商用」。若审核仍质疑，可选：弱化「下载」表述/改名、或先下架部分下载相关入口再提交。
2. **默认口令**：当前默认 `admin / 123admin456`，首次登录页面有提示、设置内可改；审核说明中明确写「审核可使用默认账号，登录后请修改」。若审核要求随机口令，我再改为首次启动生成随机口令后重提。
3. **入口权限范围**：建议把桌面入口改为仅 NAS 管理员可见（`allUsers=false` + `control.accessPerm=readonly`），同时在服务端校验网关转发的 `X-Trim-Isadmin`，非管理员返回 403——满足「管理功能仅对管理员开放」的审核要求。代价：普通 NAS 用户看不到入口（你以管理员使用不受影响）。
4. **端口**：`service_port=18333` 是仅回环监听，外部唯一入口是统一网关 Unix Socket；当前 `checkport=false`（由 `cmd/main` 自己检测并写 `TRIM_TEMP_LOGFILE`）。如审核有疑问，可改 `checkport=true`。
5. **依赖**：无 `install_dep_apps`，单文件自包含；仅 `x86` 架构，未声明 `all`，审核会按 x86 设备验证。
6. **测试账号**：应用用自有访问口令，不依赖 NAS 用户体系；审核说明里已写明默认账号与修改方式。

## 七、后续版本更新（一次固化）

1. 改代码 → 升 `APP_VERSION` / `manifest version` / `changelog` → 编译。
2. 用同一套私钥/证书签名：`fnpack build --directory fnos --key <developer.key> --cert <developer.crt>`（或用 `fnpack cert import` 后 `fnpack build`）。
3. 本地模拟启停 + 真机验证 → 开发者中心新建版本上传 → 审核 → 发布上线。
4. 私钥/证书失效或泄露时：在开发者中心注销证书，重新生成新私钥+CSR，再走一次签发流程。

## 八、当前签名材料位置

- 开发者 ID：`dev_6e93ac3f1e`　开发者名称：`白起(nodis)`
- 私钥：`/home/lingxi/workspace/signing/lenomusic-web-20261230/developer.key`（chmod 600，仅本机工作区）
- CSR：`/home/lingxi/workspace/signing/lenomusic-web-20261230/developer.csr`
- 交付用副本：`/home/lingxi/workspace/output/LenoMusic-Web-v0.2.5/signing/developer.csr`

---

## 九、签名包记录（2026-12-30）

- 证书：开发者证书 ID `7228430243`，主体 `CN=fnOS Development: dev_6e93ac3f1e (7228430243)`，签发者 `fnOS App Center CA`，有效期 2026-12-30 ~ 2027-12-30，SHA256 `08:79:7F:24:80:BC:47:82:5B:7C:1F:E8:B5:B8:EB:12:18:E4:C2:3F:5D:B4:3B:C1:AD:3C:AD:87:CB:BE:30:52`
- 私钥与证书已导入本机 fnpack（`fnpack cert status` 正常）
- 签名包：`lenomusic-web_0.2.5_x86.fpk`（含 `META-INF/signature.json`、`META-INF/checksums.json`、`META-INF/developer.crt`）
- 本地模拟飞牛环境验证：`cmd/main start/status/stop` 正常；网关 Socket `/` 管理员 200、非管理员 403；登录与 `/api/config` 正常
- 包内核对：appname `lenomusic-web`、version `0.2.5`、platform `x86`、os_min_version `1.2.0`、maintainer/distributor `白起(nodis)`、checkport `true`
