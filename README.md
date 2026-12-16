# chatroom

> 基于 Linux 的多线程网络聊天室（课程项目）

## 项目简介

用 C 语言 + POSIX 线程实现的 TCP 聊天室：服务端采用线程池 + 连接池的多线程模型，
客户端为命令行交互，支持多人群聊、心跳保活与在线成员展示。

## 功能一览

| 模块 | 说明 |
| --- | --- |
| 网络层 | 阻塞 socket 封装，处理 EINTR、短读短写；长度前缀协议解决粘包 |
| 连接管理 | 连接池统一管理连接生命周期，支持容量上限与统计 |
| 并发模型 | 线程池 + 任务队列，主线程 accept、worker 线程处理连接 |
| 同步机制 | 互斥锁 / 自旋锁 / 条件变量；日志、用户表、连接池均为线程安全实现 |
| 心跳保活 | 定时向在线用户发送 PING，并支持模拟网络延迟 |
| 客户端 | 命令行交互，poll 同时监听 stdin 与 socket |

## 构建与运行

```bash
# 依赖（Ubuntu / Debian）
sudo apt update
sudo apt install -y build-essential gdb valgrind

# 构建
make                # 产物 build/chatroom
make run-server     # 用 config/server.conf 启动服务端
make run-client     # 启动一个测试客户端
make debug          # AddressSanitizer 调试版
make clean
```

## 使用

```bash
# 终端 1：服务端
./build/chatroom server -c config/server.conf

# 终端 2、终端 3：客户端
./build/chatroom client -H 127.0.0.1 -p 8888 -n alice
./build/chatroom client -H 127.0.0.1 -p 8888 -n bob
```

客户端输入内容回车即发送，`quit` 退出。

## 目录结构

```
chatroom/
├── Makefile              构建脚本
├── config/server.conf    服务端配置
├── docs/design.md        架构与模块设计
├── include/              头文件（接口、数据结构、常量）
│   ├── common.h          全局常量与时间工具
│   ├── config.h          配置加载
│   ├── log.h             日志
│   ├── server.h          服务端
│   ├── client.h          客户端
│   ├── net/              网络层：sync_net（阻塞 socket）、conn_pool（连接池）
│   ├── concurrency/      并发层：lock、cond、thread_pool
│   ├── protocol/         协议层：message、codec
│   └── core/             业务层：user（在线用户与广播）、heartbeat（心跳延时）
├── src/                  实现文件，与 include/ 一一对应
├── scripts/              构建与联调脚本
└── tests/                测试与压测（占位）
```

## 运行环境

Ubuntu 24.04 / WSL2，gcc 13，POSIX 线程（`-pthread`）。
