#ifndef CHATROOM_COND_H
#define CHATROOM_COND_H

/* 第 8 项 同步机制：条件变量封装。
 * 典型用途：任务队列空/满时 worker 挂起、连接池回收线程等待。 */

#include <pthread.h>
#include "concurrency/lock.h"

typedef struct {
    pthread_cond_t cv;
} cr_cond_t;

/* TODO: 初始化 / 销毁 */
int cr_cond_init(cr_cond_t *c);
int cr_cond_destroy(cr_cond_t *c);

/* TODO: 等待（必须持有 cr_mutex_t） / 限时等待 / 唤醒一个 / 唤醒全部 */
int cr_cond_wait(cr_cond_t *c, cr_mutex_t *m);
int cr_cond_timedwait(cr_cond_t *c, cr_mutex_t *m, int timeout_ms);
int cr_cond_signal(cr_cond_t *c);
int cr_cond_broadcast(cr_cond_t *c);

#endif /* CHATROOM_COND_H */
