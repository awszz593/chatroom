#ifndef CHATROOM_TUI_H
#define CHATROOM_TUI_H

/* 第 11 项 图形界面：基于 ncurses 的终端界面。
 * 未定义 WITH_TUI 时全部退化为空实现，保证无 ncurses 环境也能编译。 */

/* TODO: 初始化界面（initscr、颜色、三区布局） */
int  cr_tui_init(void);

/* TODO: 刷新界面：顶部状态栏 / 中部消息区 / 底部输入行 */
void cr_tui_render(void);

/* TODO: 追加一条消息到滚动区 */
void cr_tui_append(const char *from, const char *text);

/* TODO: 更新状态栏（在线数 / 房间数 / 连接数） */
void cr_tui_status(int users, int rooms, int conns);

/* TODO: 非阻塞获取用户输入（无输入返回 NULL） */
char *cr_tui_input(void);

/* TODO: 退出并恢复终端 */
void cr_tui_shutdown(void);

#endif /* CHATROOM_TUI_H */
