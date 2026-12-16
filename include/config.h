#ifndef CHATROOM_CONFIG_H
#define CHATROOM_CONFIG_H

/* 配置文件加载（config/server.conf，key = value 格式） */

typedef enum {
    CR_MODEL_THREAD = 0,   /* 线程池 + 阻塞 socket */
    CR_MODEL_PROCESS,      /* 进程池 + 阻塞 socket */
    CR_MODEL_ASYNC         /* 异步事件循环（select/poll） */
} cr_model_t;

typedef struct {
    char        listen_addr[64];
    int         listen_port;
    cr_model_t  model;
    int         worker_num;          /* 线程池/进程池大小 */

    int         conn_pool_size;      /* 连接池容量 */
    int         conn_idle_timeout;   /* 空闲连接回收秒数 */

    int         heartbeat_interval;  /* 心跳间隔秒 */
    int         simulate_latency_ms; /* 人为延时，模拟弱网 */
} cr_config_t;

/* TODO: 读取配置文件到 cfg，缺省值取 config_defaults() */
int  cr_config_load(const char *path, cr_config_t *cfg);

/* TODO: 返回内置默认配置 */
void cr_config_defaults(cr_config_t *cfg);

#endif /* CHATROOM_CONFIG_H */
