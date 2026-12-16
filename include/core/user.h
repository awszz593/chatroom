#ifndef CHATROOM_USER_H
#define CHATROOM_USER_H

/* 业务层：在线用户会话 */

#include <stdint.h>
#include "common.h"
#include "net/conn_pool.h"

typedef struct {
    uint64_t  id;
    char      nick[CR_NICK_MAX];
    cr_conn_t *conn;        /* 关联的连接池槽位 */
    int       in_room;      /* 所在房间 id，-1 表示大厅 */
    int64_t   login_time;
} cr_user_t;

/* TODO: 用户表初始化 / 销毁（建议哈希表 + 读写锁） */
int  cr_user_table_init(void);
void cr_user_table_destroy(void);

/* TODO: 新增 / 查找 / 删除用户 */
cr_user_t *cr_user_add(const char *nick, cr_conn_t *conn);
cr_user_t *cr_user_find_by_id(uint64_t id);
int        cr_user_remove(uint64_t id);

/* TODO: 导出全部在线昵称（供 USERLIST 消息） */
int cr_user_list(char *out, size_t cap);

#endif /* CHATROOM_USER_H */
