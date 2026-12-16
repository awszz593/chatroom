#ifndef CHATROOM_LOCK_H
#define CHATROOM_LOCK_H

/* 第 7 项 同步机制：互斥锁 / 自旋锁的薄封装，
 * 统一加解锁语义，便于替换实现与统计。 */

#include <pthread.h>

typedef struct {
    pthread_mutex_t mtx;
} cr_mutex_t;

typedef struct {
    pthread_spinlock_t sl;
} cr_spin_t;

/* TODO: 互斥锁 —— 初始化（attr 可为 NULL）/ 加锁 / 尝试加锁 / 解锁 / 销毁 */
int cr_mutex_init(cr_mutex_t *m);
int cr_mutex_lock(cr_mutex_t *m);
int cr_mutex_trylock(cr_mutex_t *m);
int cr_mutex_unlock(cr_mutex_t *m);
int cr_mutex_destroy(cr_mutex_t *m);

/* TODO: 自旋锁 —— 同上，用于极短临界区（如计数自增） */
int cr_spin_init(cr_spin_t *s);
int cr_spin_lock(cr_spin_t *s);
int cr_spin_unlock(cr_spin_t *s);
int cr_spin_destroy(cr_spin_t *s);

/* TODO: RAII 风格辅助宏（可先留空，实现时按需补） */

#endif /* CHATROOM_LOCK_H */
