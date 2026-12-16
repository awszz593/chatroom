#include "log.h"

/* TODO: 实现 cr_log_init / cr_log_close / cr_log
 * 要点：加锁保证多线程输出不交错；时间戳精确到毫秒；支持输出到 stderr 或文件。 */
