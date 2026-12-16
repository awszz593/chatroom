#ifndef CHATROOM_HEARTBEAT_H
#define CHATROOM_HEARTBEAT_H

/* 第 12 项 延时代码：心跳机制 + 人为延时模拟。
 * - 心跳：定时向空闲连接发 PING，超时无 PONG 则断开
 * - 延时：simulate_latency_ms 用于演示弱网下的表现 */

#include <pthread.h>
#include "net/conn_pool.h"

typedef struct cr_heartbeat cr_heartbeat_t;

/* TODO: 创建心跳线程（interval_sec 秒一轮，扫描连接池） */
cr_heartbeat_t *cr_hb_create(cr_conn_pool_t *pool, int interval_sec, int timeout_sec);

/* TODO: 启动 / 停止 / 销毁 */
int  cr_hb_start(cr_heartbeat_t *hb);
void cr_hb_stop(cr_heartbeat_t *hb);
void cr_hb_destroy(cr_heartbeat_t *hb);

/* TODO: 人为延时（毫秒），供测试与演示 */
void cr_delay_ms(int ms);

#endif /* CHATROOM_HEARTBEAT_H */
