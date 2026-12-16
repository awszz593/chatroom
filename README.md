# chatroom

> 基于 Linux 的多线程 / 多进程网络聊天室（课程项目）

## 项目目标

按课程《自查表》要求实现，**目标评分等级：良**。

- 及格：UNIX 系统下可编译运行
- 中：多线程、多进程、同步网络、异步网络、连接池、互斥锁、条件变量
- 良：线程池、进程池、图形界面、延时代码（心跳）、连接池的同步与互斥设计
- 优（本阶段不实现）：sendfile 零拷贝、epoll 多路复用、prefork、多模块综合

逐项对照见 [`docs/checklist.md`](docs/checklist.md)，架构说明见 [`docs/design.md`](docs/design.md)。

## 构建与运行

```bash
# 依赖（Ubuntu / Debian）
sudo apt update
sudo apt install -y build-essential libncurses-dev gdb valgrind

# 构建
make            # -> build/chatroom
make run        # 构建并运行
make tui        # 启用 ncurses 图形界面
make debug      # AddressSanitizer 调试版
make clean
```

## 目录结构

```
chatroom/
├── Makefile              构建脚本（支持 TUI / debug 变体）
├── config/server.conf    服务端配置样例
├── docs/
│   ├── design.md         架构与模块设计
│   └── checklist.md      自查表 14 项 → 代码模块对照
├── include/              头文件（接口与数据结构定义）
│   ├── common.h          全局常量与基础类型
│   ├── config.h          配置加载
│   ├── log.h             日志
│   ├── server.h          服务端主流程
│   ├── client.h          客户端主流程
│   ├── net/              网络层
│   │   ├── sync_net.h    同步（阻塞）socket 封装      第 4 项
│   │   ├── async_net.h   异步事件循环（select/poll）   第 5 项
│   │   └── conn_pool.h   连接池                       第 6 / 13 / 14 项
│   ├── concurrency/      并发层
│   │   ├── lock.h        互斥锁 / 自旋锁               第 7 项
│   │   ├── cond.h        条件变量                     第 8 项
│   │   ├── thread_pool.h 线程池                       第 9 项
│   │   └── process_pool.h 进程池                      第 10 项
│   ├── protocol/         协议层
│   │   ├── message.h     消息结构与类型
│   │   └── codec.h       长度前缀编解码
│   ├── core/             业务层
│   │   ├── user.h        用户会话
│   │   ├── room.h        房间与广播
│   │   └── heartbeat.h   心跳 / 延时模拟               第 12 项
│   └── ui/
│       └── tui.h         ncurses 界面                  第 11 项
├── src/                  与 include/ 一一对应的实现文件
├── scripts/              构建与本地联调脚本
└── tests/                测试与压测脚本（占位）
```

## 当前进度

**阶段一：项目框架（已完成）** —— 目录结构、模块接口、构建脚本、设计文档。
**阶段二：功能实现（待开始）** —— 逐项填充 `src/` 下的实现。
