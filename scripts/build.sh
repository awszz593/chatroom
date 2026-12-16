#!/usr/bin/env bash
# 构建包装脚本：按参数选择普通 / TUI / debug 构建
set -euo pipefail
cd "$(dirname "$0")/.."

case "${1:-all}" in
    tui)   make tui ;;
    debug) make debug ;;
    clean) make clean ;;
    *)     make all ;;
esac
