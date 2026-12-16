#include "protocol/codec.h"

/* TODO: 实现 cr_encode / cr_decode
 * 要点：长度字段用 htonl/ntohl；decode 时校验 len <= CR_MSG_MAX；
 *       buf 中可能有多条消息或半条，需用 consumed 告诉调用方消耗了多少字节。 */
