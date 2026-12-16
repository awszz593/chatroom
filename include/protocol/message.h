#ifndef CHATROOM_MESSAGE_H
#define CHATROOM_MESSAGE_H

/* 协议层：消息类型与结构。
 * 业务层通过这里的枚举区分语义，网络层只搬运字节。 */

#include <stdint.h>
#include "common.h"

typedef enum {
    CR_MSG_LOGIN   = 1,   /* C->S 昵称登录 */
    CR_MSG_LOGIN_ACK,     /* S->C 登录结果 */
    CR_MSG_CHAT,          /* C<->S 群聊文本 */
    CR_MSG_PRIVATE,       /* C<->S 私聊 */
    CR_MSG_JOIN,          /* C->S 进入房间 */
    CR_MSG_LEAVE,         /* C->S 离开房间 */
    CR_MSG_USERLIST,      /* S->C 在线列表 */
    CR_MSG_PING,          /* 双向 心跳请求（第 12 项） */
    CR_MSG_PONG,          /* 双向 心跳响应 */
    CR_MSG_QUIT,          /* C->S 主动退出 */
    CR_MSG_ERROR          /* S->C 错误提示 */
} cr_msg_type_t;

typedef struct {
    uint8_t  type;        /* cr_msg_type_t */
    uint32_t len;         /* payload 长度 */
    char    *payload;     /* 指向堆内存或栈缓冲，由调用方约定所有权 */
} cr_msg_t;

/* TODO: 构造 / 释放消息对象 */
cr_msg_t *cr_msg_new(cr_msg_type_t type, const void *data, uint32_t len);
void      cr_msg_free(cr_msg_t *msg);

/* TODO: 取类型名（日志与调试用） */
const char *cr_msg_type_name(cr_msg_type_t type);

#endif /* CHATROOM_MESSAGE_H */
