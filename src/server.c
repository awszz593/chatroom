#include "server.h"

/* TODO: 实现 cr_server_create / run / stop / destroy
 * 要点：
 *   1. cr_net_listen 建监听 socket
 *   2. 按 cfg->model 选择：线程池投递 / 进程池 fork / 异步事件循环
 *   3. 注册信号处理（SIGINT/SIGTERM -> cr_server_stop）
 *   4. destroy 顺序：停心跳 -> 停并发组件 -> 清房间与用户 -> 关连接池 -> 关监听 */
