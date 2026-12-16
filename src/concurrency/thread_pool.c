#include "concurrency/thread_pool.h"

/* TODO: 第 2 / 9 项 线程池实现
 * 要点：worker 循环 = 加锁 -> 队列空则 cond_wait -> 取任务 -> 解锁 -> 执行；
 *       shutdown 时置 stopping 标志并 broadcast 唤醒全部 worker。 */
