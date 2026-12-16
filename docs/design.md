# 架构设计

## 1. 总体分层

```
应用层    server.c / client.c / ui/tui.c
业务层    core/user.c  core/room.c  core/heartbeat.c
协议层    protocol/message.c  protocol/codec.c
并发层    concurrency/thread_pool.c  process_pool.c  lock.c  cond.c
网络层    net/sync_net.c  net/async_net.c  net/conn_pool.c
基础层    common.h  config.c  log.c
```

分层原则：上层只依赖下层接口，网络层不认识"消息语义"，业务层不直接碰 socket。

## 2. 并发模型（第 2、3、9、10 项）

| 模型 | 入口 | 说明 |
| --- | --- | --- |
| 线程池 + 阻塞 socket | `model = thread` | 主线程 accept，把新连接投递到任务队列，worker 线程逐个处理。最直观，也同时满足"多线程"与"线程池"两项。 |
| 进程池 + 阻塞 socket | `model = process` | 主进程预先 fork 出 N 个子进程，共享监听 socket，accept 后各自处理，父进程负责回收与重启。满足"多进程"与"进程池"。 |
| 异步事件循环 | `net/async_net.c` | 单线程 select/poll 管理全部连接，非阻塞读写 + 事件分发。用来满足"异步网络"这一项，可与上面两种模型并列演示。 |

三个入口共用 `protocol/` 与 `core/`，差异只体现在连接如何被分发。

## 3. 网络与协议（第 4、5 项）

- `net/sync_net`: socket / bind / listen / accept / connect / send_all / recv_all 的阻塞封装，处理 EINTR 与短读写。
- `net/async_net`: `ae_create / ae_add / ae_del / ae_poll` 风格的事件循环，底层 select 或 poll。
- `protocol/codec`: **长度前缀 + 类型字节** 的定界方案，解决 TCP 粘包：
  ```
  +--------+--------+--------+---------+
  | len(4B 网络序) | type(1B) | payload |
  +--------+--------+--------+---------+
  ```
  `len` 只统计 payload 长度，单条消息上限 `CR_MSG_MAX`。

## 4. 连接池（第 6、13、14 项）

三层结构：

```
conn_pool
 ├── 空闲链表（idle list）      复用已关闭/可复用的连接槽位
 ├── 活跃表（hash: fd -> conn）  O(1) 查找
 └── pthread_mutex_t + cond     保护上述结构
```

**同步设计（第 13 项）**：池内所有操作（acquire / release / reap）都必须持锁，且锁内只做指针操作与计数，不做任何网络 I/O，避免持锁阻塞。

**互斥机制（第 14 项）**：

- 每个 `conn` 自带一把细粒度锁，写缓冲只在其自身锁内修改，避免大锁串行化。
- 统计计数用 `__atomic` 原子操作或统一由池锁保护，二者不混用，防止读写撕裂。
- 回收线程与 worker 线程通过条件变量通信，不用忙等，避免竞态。
- 关键顺序约束：**先摘链再销毁**，保证任何时刻一个 conn 只被一个线程持有。

## 5. 心跳与延时（第 12 项）

`core/heartbeat`: 定时器线程周期性向空闲连接发送 ping，超时未回 pong 则关闭；`simulate_latency_ms` 配置项用于人为插入延时，模拟弱网环境，方便录制演示视频。

## 6. 图形界面（第 11 项）

`ui/tui`: ncurses 实现三区布局——顶部状态栏（连接数 / 房间数）、中部消息滚动区、底部输入行。通过 `make TUI=1` 启用，未启用时降级为纯命令行模式，保证无 ncurses 环境也能编译。

## 7. 实施顺序建议

1. `net/sync_net` + `protocol/codec` + 单线程回声服务器（跑通及格项）
2. `concurrency/lock` + `cond` → `thread_pool` → 多线程聊天室（多线程、锁、条件变量、线程池）
3. `net/conn_pool` + 线程安全改造（连接池、第 13/14 项）
4. `concurrency/process_pool`（多进程、进程池）
5. `net/async_net`（异步网络）
6. `ui/tui` + `core/heartbeat`（图形界面、延时代码）
7. 压测与演示录制，回填自查表 E/F 两列
