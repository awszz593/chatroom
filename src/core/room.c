#include "core/room.h"

/* TODO: 房间实现
 * 要点：广播时逐个投递进对应连接的发送队列，不要在房间锁内做网络写；
 *       成员上限受 CR_MAX_USER 约束。 */
