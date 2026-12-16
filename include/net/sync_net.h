#ifndef CHATROOM_SYNC_NET_H
#define CHATROOM_SYNC_NET_H

/* 第 4 项 同步网络：阻塞式 socket 封装。
 * 统一处理 EINTR 重试、短读短写、SIGPIPE 抑制。 */

#include <sys/socket.h>

/* TODO: 创建监听 socket（SO_REUSEADDR，bind，listen） */
int cr_net_listen(const char *addr, int port, int backlog);

/* TODO: 阻塞 accept，返回新连接 fd（失败返回 CR_ERR） */
int cr_net_accept(int listen_fd, struct sockaddr_storage *peer);

/* TODO: 阻塞 connect，带超时 */
int cr_net_connect(const char *host, int port, int timeout_ms);

/* TODO: 循环发送直到 len 字节写完或出错 */
int cr_net_send_all(int fd, const void *buf, size_t len);

/* TODO: 循环接收直到 len 字节收满或对端关闭 */
int cr_net_recv_all(int fd, void *buf, size_t len);

/* TODO: 关闭 fd（屏蔽 EINTR 影响） */
void cr_net_close(int fd);

#endif /* CHATROOM_SYNC_NET_H */
