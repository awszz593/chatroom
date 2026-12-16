#include "core/user.h"

/* TODO: 用户表实现
 * 要点：建议哈希表 + pthread_rwlock；nick 重复时拒绝注册；
 *       cr_user_list 输出以逗号分隔的昵称串，注意 cap 边界。 */
