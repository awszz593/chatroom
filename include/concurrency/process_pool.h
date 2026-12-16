#ifndef CHATROOM_PROCESS_POOL_H
#define CHATROOM_PROCESS_POOL_H

/* 第 3 项 多进程 + 第 10 项 进程池。
 * 结构：父进程 fork N 个子进程，共享监听 socket，
 *       父进程通过 SIGCHLD 回收，子进程异常退出时补派新进程。 */

typedef struct cr_process_pool cr_process_pool_t;

/* TODO: 创建 nworkers 个子进程（共享 listen_fd） */
cr_process_pool_t *cr_ppool_create(int nworkers, int listen_fd);

/* TODO: 父进程主循环：waitpid + 补派子进程，阻塞运行 */
int  cr_ppool_run(cr_process_pool_t *pool);

/* TODO: 停止所有子进程（发送 TERM 后 wait） */
void cr_ppool_stop(cr_process_pool_t *pool);

/* TODO: 销毁 */
void cr_ppool_destroy(cr_process_pool_t *pool);

#endif /* CHATROOM_PROCESS_POOL_H */
