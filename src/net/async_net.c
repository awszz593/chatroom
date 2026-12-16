#include "net/async_net.h"

/* TODO: 第 5 项 异步网络实现（select 或 poll）
 * 要点：fd 集合用动态数组维护；每次 poll 重建关注集；
 *       就绪后回调用户 cb；支持 timeout 与 stop 退出。epoll 属优级，不做。 */
