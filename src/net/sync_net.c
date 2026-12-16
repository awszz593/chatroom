#include "net/sync_net.h"

/* TODO: 第 4 项 同步网络实现
 * 要点：所有系统调用包 EINTR 重试；send/recv 用循环保证全量收发；
 *       发送前可用 MSG_NOSIGNAL 或忽略 SIGPIPE 防止进程被信号杀死。 */
