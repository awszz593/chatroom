#ifndef CHATROOM_CLIENT_H
#define CHATROOM_CLIENT_H

/* 客户端：连接服务端，收发消息；TUI 启用时由 ui/tui 接管输入输出 */

typedef struct cr_client cr_client_t;

/* TODO: 连接指定服务端，返回客户端句柄 */
cr_client_t *cr_client_connect(const char *host, int port, const char *nick);

/* TODO: 主循环：阻塞读取 stdin / socket 并分发 */
int  cr_client_run(cr_client_t *cli);

/* TODO: 发送文本消息 */
int  cr_client_send(cr_client_t *cli, const char *text);

/* TODO: 断开并释放 */
void cr_client_destroy(cr_client_t *cli);

#endif /* CHATROOM_CLIENT_H */
