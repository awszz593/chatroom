#ifndef CHATROOM_THREAD_POOL_H
#define CHATROOM_THREAD_POOL_H

/* 第 2 项 多线程 + 第 9 项 线程池。
 * 结构：任务队列 + N 个 worker + 互斥锁/条件变量。
 * 服务端把"新连接"或"待处理消息"作为任务投递。 */

typedef struct cr_task {
    void (*fn)(void *arg);
    void *arg;
    struct cr_task *next;
} cr_task_t;

typedef struct cr_thread_pool cr_thread_pool_t;

/* TODO: 创建 nthreads 个 worker */
cr_thread_pool_t *cr_tpool_create(int nthreads, int queue_cap);

/* TODO: 投递任务（队列满时的策略：阻塞 / 返回失败，实现时定） */
int  cr_tpool_submit(cr_thread_pool_t *pool, void (*fn)(void *), void *arg);

/* TODO: 优雅停机：停止接单，等待队列清空后回收 worker */
void cr_tpool_shutdown(cr_thread_pool_t *pool, int wait_pending);

/* TODO: 销毁（保证线程已回收） */
void cr_tpool_destroy(cr_thread_pool_t *pool);

/* TODO: 统计（工作线程数 / 队列长度），用于界面展示 */
void cr_tpool_stats(cr_thread_pool_t *pool, int *threads, int *queued);

#endif /* CHATROOM_THREAD_POOL_H */
