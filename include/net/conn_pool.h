#ifndef CHATROOM_CONN_POOL_H
#define CHATROOM_CONN_POOL_H

/* 第 6 项 连接池；第 13 项 线程安全设计；第 14 项 互斥避免竞态。
 * 设计要点见 docs/design.md 第 4 节：
 *   - 池锁只保护结构，不在锁内做网络 I/O
 *   - 每个连接自带细粒度锁
 *   - 先摘链后销毁，保证连接不会被两个线程同时持有 */

#include <stddef.h>
#include <stdint.h>
#include <pthread.h>

typedef struct cr_conn {
    int              fd;
    uint64_t         id;
    uint64_t         last_active_ms;  /* 用于空闲回收 */
    pthread_mutex_t  lock;            /* 连接级细粒度锁 */
    struct cr_conn  *next;            /* 空闲链表 */
    void            *user_data;       /* 指向会话对象 */
} cr_conn_t;

typedef struct cr_conn_pool cr_conn_pool_t;

/* TODO: 创建连接池（capacity 个预分配槽位） */
cr_conn_pool_t *cr_pool_create(int capacity);

/* TODO: 取一个空闲连接槽并绑定 fd；无空闲则返回 NULL */
cr_conn_t *cr_pool_acquire(cr_conn_pool_t *pool, int fd);

/* TODO: 归还连接（关闭 fd、重置状态、挂回空闲链表） */
void cr_pool_release(cr_conn_pool_t *pool, cr_conn_t *conn);

/* TODO: 按 fd 查找活跃连接（O(1)，内部哈希表） */
cr_conn_t *cr_pool_find(cr_conn_pool_t *pool, int fd);

/* TODO: 回收超时空闲连接（由独立回收线程或心跳线程周期调用） */
int  cr_pool_reap(cr_conn_pool_t *pool, int idle_timeout_sec);

/* TODO: 统计信息（当前活跃数 / 空闲数），供界面与日志使用 */
void cr_pool_stats(cr_conn_pool_t *pool, int *active, int *idle);

/* TODO: 销毁池，关闭所有连接 */
void cr_pool_destroy(cr_conn_pool_t *pool);

#endif /* CHATROOM_CONN_POOL_H */
