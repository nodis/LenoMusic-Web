#!/bin/sh
# 构建飞牛 fpk：把 Linux x64 二进制与前端复制进 fnos 项目，再调用 fnpack
# 用法：
#   scripts/build-fpk.sh --nosign          # 本地调试包（不能上架）
#   scripts/build-fpk.sh                   # 使用 fnpack 已导入的开发者证书签名
set -e
cd "$(dirname "$0")/.."

if [ ! -f dist/lenomusic-web-linux-x64 ]; then
  echo "缺少 dist/lenomusic-web-linux-x64，请先编译打包二进制" >&2
  exit 1
fi
if [ ! -x fnos/app/server/fnos-bridge ]; then
  echo "缺少 fnos/app/server/fnos-bridge（网关桥接，见 fnos/helper/fnos-bridge.c）" >&2
  exit 1
fi
command -v fnpack >/dev/null 2>&1 || { echo "未找到 fnpack（https://developer.fnnas.com/docs/cli/fnpack/）" >&2; exit 1; }

mkdir -p fnos/app/server
cp dist/lenomusic-web-linux-x64 fnos/app/server/lenomusic-web
chmod +x fnos/app/server/lenomusic-web
if [ -d fnos/app/server/public ]; then rm -rf fnos/app/server/public; fi
cp -r public fnos/app/server/public

fnpack build --directory fnos "$@"
