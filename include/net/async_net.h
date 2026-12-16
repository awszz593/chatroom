#ifndef CHATROOM_ASYNC_NET_H
#define CHATROOM_ASYNC_NET_H

/* 第 5 项 异步网络：单线程事件循环（select / poll）。
 * 注：epoll 属"优"级（第 16 项），本阶段不实现。 */

typedef struct cr_aenet cr_aenet_t;

typedef enum {
    CR_AE_READ  = 0x1,
    CR_AE_WRITE = 0x2
} cr_ae_event_t;

typedef void (*cr_ae_cb_t)(cr_aenet_t *ae, int fd, int events, void *arg);

/* TODO: 创建事件循环 */
cr_aenet_t *cr_ae_create(void);

/* TODO: 注册/修改/删除 fd 关注的事件与回调 */
int  cr_ae_add(cr_aenet_t *ae, int fd, int events, cr_ae_cb_t cb, void *arg);
int  cr_ae_mod(cr_aenet_t *ae, int fd, int events);
int  cr_ae_del(cr_aenet_t *ae, int fd);

/* TODO: 跑一轮事件循环，返回处理的就绪事件数；timeout_ms < 0 表示阻塞 */
int  cr_ae_poll(cr_aenet_t *ae, int timeout_ms);

/* TODO: 停止并要求 cr_ae_poll 退出 */
void cr_ae_stop(cr_aenet_t *ae);

/* TODO: 销毁 */
void cr_ae_destroy(cr_aenet_t *ae);

#endif /* CHATROOM_ASYNC_NET_H */
