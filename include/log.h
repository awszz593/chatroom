#ifndef CHATROOM_LOG_H
#define CHATROOM_LOG_H

/* 日志：统一输出格式 [时间][级别][模块] 消息 */

typedef enum {
    CR_LOG_DEBUG = 0,
    CR_LOG_INFO,
    CR_LOG_WARN,
    CR_LOG_ERROR
} cr_log_level_t;

/* TODO: 初始化日志（级别、是否写文件） */
int  cr_log_init(cr_log_level_t level, const char *file);

/* TODO: 关闭日志，刷盘 */
void cr_log_close(void);

/* TODO: 变参输出，线程安全（内部加锁或使用 flockfile） */
void cr_log(cr_log_level_t level, const char *module, const char *fmt, ...);

#define CR_DEBUG(mod, ...) cr_log(CR_LOG_DEBUG, mod, __VA_ARGS__)
#define CR_INFO(mod, ...)  cr_log(CR_LOG_INFO,  mod, __VA_ARGS__)
#define CR_WARN(mod, ...)  cr_log(CR_LOG_WARN,  mod, __VA_ARGS__)
#define CR_ERROR(mod, ...) cr_log(CR_LOG_ERROR, mod, __VA_ARGS__)

#endif /* CHATROOM_LOG_H */
