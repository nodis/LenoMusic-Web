# 飞牛 fnOS 部署说明（v0.2.8）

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
         - "${LENOMUSIC_PORT:-18333}:8080"   # 宿主机端口默认 18333；想用 8080 就设 LENOMUSIC_PORT=8080
       volumes:
         - ./data:/data
         - ./downloads:/downloads
         - /vol1/1000/Music:/music:ro   # 可选：把自己的音乐目录只读挂进来
       environment:
         - TZ=Asia/Shanghai
   ```

3. 启动：`docker compose up -d`。
4. 浏览器打开 `http://<NAS-IP>:18333`，默认账号 `admin`，默认口令 `123admin456`。

数据说明：

- `/data`：口令与会话（auth.json）、设置、下载历史、音乐库根目录配置（roots.json）、整理日志。
- `/downloads`：下载的音乐文件（默认根目录）；`.recycle/` 回收站在根目录内。
- 要扫描更多目录：先挂载进容器，再到应用「设置 → 音乐库与补全 → 添加目录」选择；只读挂载可勾「只读」。

## 方式二：飞牛 fpk（x86）

### 直接下载已签名安装包（普通用户推荐）

- **应用中心**：在飞牛应用中心搜索「LenoMusic无损音乐下载器」安装，后续在应用中心更新。
- **手动安装**：到 <https://github.com/nodis/LenoMusic-Web/releases> 下载最新版的已签名包 `lenomusic-web_<版本>_x86.fpk`，在 NAS「应用中心 → 手动安装」里选择该文件即可（不想等应用中心推送更新时用这个）。安装时按向导填写服务端口（默认 18333，之后可在应用中心「设置 → 配置」修改）；安装、升级、修改端口都会自动检测端口占用，应用内「设置 → 关于 → 端口检测」也可预先测试候选端口是否被 NAS 上其他服务占用。
- Release 附件里同时提供 `docker-compose.yml`，方便直接下载使用。

### 测试包（未签名）

`fnos/` 是完整的 fpk 项目目录。在仓库根目录执行：

```bash
fnpack build --directory fnos --nosign
# 产出 lenomusic-web.fpk（仅本地测试，不能提交上架）
```

在 NAS 上：

- 应用中心 → 手动安装 → 选择 `lenomusic-web.fpk`；或
- SSH：`appcenter-cli install-fpk lenomusic-web.fpk`

### 正式签名包（提交上架必须）

1. 在安全目录生成私钥与 CSR（只上传 CSR）：

   ```bash
   openssl req -new -newkey rsa:2048 -nodes -keyout developer.key -out developer.csr \
     -subj "/CN=fnOS Development/O=fnOS/OU=P1"
   ```

2. 开发者中心 →「开发者证书管理」上传 `developer.csr`，下载签发后的 `developer.crt`。
3. 导入并检查：

   ```bash
   fnpack cert import -key ./developer.key -crt ./developer.crt
   fnpack cert status
   ```

4. 在仓库根目录签名打包：

   ```bash
   fnpack build --directory fnos
   ```

### 统一网关（手机 App / 远程访问）

fpk 通过飞牛**统一网关**接入：`app/ui/config` 声明 `gatewayPrefix=/app/lenomusic-web` 与 `gatewaySocket=lenomusic-web.sock`，`cmd/main` 启动 `fnos-bridge`（静态编译小工具）把 Unix Socket 转发到本机 `127.0.0.1:${PORT}`（默认 18333）。访问地址为 `http://<NAS>/app/lenomusic-web`（或飞牛桌面/手机 App 内打开），远程访问由飞牛网关转发，不再依赖单独暴露 18333 端口。

### 服务端口可配置（fnOS 1.2.1200 及以上）

- 安装向导「服务端口」默认填 `18333`，可改成 1024–65535 之间的其他端口；安装向导提交的值写入 `etc/lenomusic-web.conf`，`cmd/main` 启动时读取。
- 安装后可在应用中心「LenoMusic → 设置 → 配置」里修改端口：保存后旧端口 → 新端口，服务自动重启；留空则不改。新端口被占用时拒绝修改并保持原端口。
- `manifest` 写 `service_port = ${wizard_port}` 且 `checkport = true`，应用中心启动前按向导端口做占用检查；因此 `os_min_version` 抬到 `1.2.1200`，低于该版本的 fnOS 无法安装本版。
- 端口来源优先级：`etc/lenomusic-web.conf` → 环境变量 `wizard_port` → `LENOMUSIC_PORT` → `TRIM_SERVICE_PORT` → 默认 18333。
- `cmd/main` 的 `status` 只看「自家进程在 + 端口在监听」（读 `/proc/net/tcp`），不再请求 `/api/health`，避免单线程服务繁忙时被误判为未运行而反复重启；`start` 会先清理自家残留进程，端口被其他进程占用时把明确提示写入 `$TRIM_TEMP_LOGFILE` 并记到日志。

- 应用仍保留自己的访问口令（默认 `admin / 123admin456`）。
- `config/resource` 声明 `trim.file.sharedAccess` 与 `trim.file.userAccess`，用于在目录选择器里读取飞牛已授权给本应用的目录；目录选择器只显示这些授权目录与应用自己的数据/下载目录。

### fpk 结构

```
fnos/
├── manifest                 应用标识 lenomusic-web / 版本 / 平台 x86 / 端口 ${wizard_port}（默认 18333）
├── ICON.PNG, ICON_256.PNG   应用图标（64 / 256）
├── config/privilege         run-as: package（普通应用用户，非 root）
├── config/resource          {}（用户目录由用户在应用设置里授权）
├── app/ui/config            桌面入口：iframe + 网关 Socket + 手机容器样式
├── app/ui/images/icon_*.png
├── app/server/lenomusic-web Linux x64 单文件二进制
├── app/server/fnos-bridge   网关桥接（Unix Socket → 127.0.0.1:${PORT}）静态二进制
├── app/server/public/       前端单页
├── cmd/main                 start / stop / status 生命周期脚本
├── cmd/install_callback     记录安装向导端口到 etc/lenomusic-web.conf
├── cmd/config_callback      应用设置改端口：写配置并重启服务
├── cmd/*_init|*_callback    其余生命周期钩子
├── wizard/install           安装时填写服务端口（wizard_port，默认 18333）
├── wizard/config            应用中心「设置 → 配置」修改端口
└── wizard/uninstall         卸载时选择保留数据（默认）/ 删除数据
```

说明：

- 数据目录：`${TRIM_PKGVAR}/data`（配置、口令、历史、下载目录 `${TRIM_PKGVAR}/data/downloads`）。
- 访问入口：端口服务 `http://<NAS-IP>:18333`（内置访问口令），端口可在安装向导或应用设置中修改。
- 用户在应用设置中授权目录后，可在应用内「设置 → 音乐库与补全 → 添加目录」添加为音乐库根目录。
- 升级或修改内容后必须重新 `fnpack build` 签名打包，并重新安装测试。

## 升级

- Compose：`docker compose pull && docker compose up -d`。
- fpk：在开发者中心提交新版本，或在 NAS 应用中心更新。

## 排障

- 打不开页面：检查端口是否被占用（默认 18333；Docker 宿主机端口由 `LENOMUSIC_PORT` 决定）、飞牛防火墙是否放行；fpk 被占用时到应用中心「LenoMusic → 设置 → 配置」改端口，或查看 `${TRIM_PKGVAR}/lenomusic-web.log` 中的 `start failed` 记录。
- 登录被锁定：连续输错 5 次锁定 5 分钟；忘记口令可删除 `data/auth.json` 后重启恢复默认 `admin / 123admin456`。
- 搜索无结果：部分平台接口可能临时限流，稍后重试或减少音源。
- 权限问题：确保挂载目录对运行用户可写（Docker 默认 root；fpk 为应用用户）。
- 日志：Docker `docker logs -f lenomusic-web`；fpk `${TRIM_PKGVAR}/lenomusic-web.log`；应用内「设置 → 关于 → 导出诊断包」可导出含诊断日志（`${TRIM_PKGVAR}/data/logs/app.log`）与资源摘要的排障包。

## 问题反馈

- 应用内：**设置 → 关于 → 问题反馈**（新窗口打开金山文档表单 <https://f.wps.cn/g/XibGe01a/>，匿名免登录）；旁边的 **复制诊断信息** 可把版本、运行环境与最近日志复制到剪贴板，粘贴进表单「诊断信息」栏。
- 也可用 GitHub Issues：<https://github.com/nodis/LenoMusic-Web/issues>。
- 反馈内容仅在您主动提交时发送到金山文档表单，应用不自动上报任何数据；请勿填写音乐平台账号或口令。
