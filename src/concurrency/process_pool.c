#include "concurrency/process_pool.h"

/* TODO: 第 3 / 10 项 进程池实现
 * 要点：fork 后子进程循环 accept 并处理；父进程 waitpid 回收；
 *       子进程异常退出时补派；注意避免惊群（可加文件锁或 SO_REUSEPORT）。 */
