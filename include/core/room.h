#ifndef CHATROOM_ROOM_H
#define CHATROOM_ROOM_H

/* 业务层：房间与广播 */

#include <stdint.h>
#include "common.h"

typedef struct {
    int      id;
    char     name[CR_ROOM_NAME_MAX];
    uint32_t member_cnt;
    /* TODO: 成员集合（int 数组或哈希） */
} cr_room_t;

/* TODO: 房间表初始化 / 销毁 */
int  cr_room_init(void);
void cr_room_destroy(void);

/* TODO: 创建 / 查找 / 删除房间 */
cr_room_t *cr_room_create(const char *name);
cr_room_t *cr_room_find(int id);
int        cr_room_remove(int id);

/* TODO: 用户加入 / 离开 */
int cr_room_join(int room_id, uint64_t user_id);
int cr_room_leave(int room_id, uint64_t user_id);

/* TODO: 向房间内除发送者外的所有人广播（内部遍历成员、逐个投递） */
int cr_room_broadcast(int room_id, uint64_t from_user, const cr_msg_t *msg);

#endif /* CHATROOM_ROOM_H */
