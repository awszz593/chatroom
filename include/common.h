#ifndef CHATROOM_COMMON_H
#define CHATROOM_COMMON_H

/* 全局常量与基础类型，全项目共享。 */

#include <stddef.h>
#include <stdint.h>

#define CR_NAME             "chatroom"
#define CR_VERSION          "0.1.0"

#define CR_DEFAULT_PORT     8888
#define CR_LISTEN_BACKLOG   128

#define CR_MAX_ROOM         64      /* 房间数上限 */
#define CR_MAX_USER         1024    /* 在线用户上限 */
#define CR_MAX_CONN         2048    /* 连接池容量上限 */

#define CR_NICK_MAX         32
#define CR_ROOM_NAME_MAX    32
#define CR_BUF_SIZE         8192    /* 单次读写缓冲 */
#define CR_MSG_MAX          4096    /* 单条消息 payload 上限 */

#define CR_OK               0
#define CR_ERR             -1

/* TODO: 若后续需要统一错误码字符串，在此补充 cr_strerror() 声明 */

#endif /* CHATROOM_COMMON_H */
