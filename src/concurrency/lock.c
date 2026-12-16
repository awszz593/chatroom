#include "concurrency/lock.h"

/* TODO: 第 7 项 锁实现
 * 要点：mutex 默认属性即可；spinlock 用于计数等极短临界区；
 *       返回值统一为 0 / CR_ERR，便于上层判断。 */
