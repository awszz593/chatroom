#ifndef CHATROOM_SERVER_H
#define CHATROOM_SERVER_H

#include "config.h"

/* 服务端主流程：按 cfg->model 选择并发模型 */

typedef struct cr_server cr_server_t;   /* 不透明句柄，内部结构在 server.c */

/* TODO: 创建服务端对象（绑定监听 socket、初始化连接池与并发组件） */
cr_server_t *cr_server_create(const cr_config_t *cfg);

/* TODO: 进入事件循环，阻塞直到 cr_server_stop() */
int  cr_server_run(cr_server_t *srv);

/* TODO: 请求停止（线程安全，可从信号处理或另一线程调用） */
void cr_server_stop(cr_server_t *srv);

/* TODO: 释放全部资源（连接、线程/进程、房间、锁） */
void cr_server_destroy(cr_server_t *srv);

#endif /* CHATROOM_SERVER_H */
