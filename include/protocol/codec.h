#ifndef CHATROOM_CODEC_H
#define CHATROOM_CODEC_H

/* 编解码：长度前缀定界，解决 TCP 粘包/半包。
 *   +--------+--------+---------+
 *   | len(4B) | type(1B)| payload |
 *   +--------+--------+---------+
 * len 为大端序，只统计 payload 长度，且不得超过 CR_MSG_MAX。 */

#include <stddef.h>
#include "protocol/message.h"

/* TODO: 把 msg 编码进 out（至少 cap 字节），返回写入字节数 */
int cr_encode(const cr_msg_t *msg, void *out, size_t cap);

/* TODO: 从缓冲区解析一条完整消息；不足一条返回 0，格式错误返回 CR_ERR */
int cr_decode(const void *buf, size_t len, cr_msg_t **out, size_t *consumed);

#endif /* CHATROOM_CODEC_H */
