#!/usr/bin/env bash
# 本地快速联调：启动服务端并打开两个客户端（功能实现后可用）
set -euo pipefail
cd "$(dirname "$0")/.."

if [ ! -x build/chatroom ]; then
    echo "尚未构建，先执行 make" >&2
    exit 1
fi

./build/chatroom server -c config/server.conf &
SRV=$!
trap 'kill $SRV 2>/dev/null || true' EXIT

sleep 1
echo "服务端已启动 (pid $SRV)，可另开终端运行："
echo "  ./build/chatroom client -H 127.0.0.1 -p 8888 -n alice"
