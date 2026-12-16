#include "net/conn_pool.h"

/* TODO: 第 6 / 13 / 14 项 连接池实现
 * 要点：
 *   - acquire/release/reap/find 全部持池锁；锁内不做网络 I/O
 *   - 每个 conn 自带 pthread_mutex_t，写缓冲只在其自身锁内修改
 *   - 计数更新统一走池锁或原子操作，二者不混用
 *   - 先摘链后销毁，杜绝两个线程同时持有同一 conn */
