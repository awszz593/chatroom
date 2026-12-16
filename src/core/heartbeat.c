#include "core/heartbeat.h"

/* TODO: 第 12 项 心跳与延时实现
 * 要点：心跳线程周期性遍历连接池，last_active_ms 超时则发 PING；
 *       cr_delay_ms 用 nanosleep 实现，供模拟弱网演示使用。 */
