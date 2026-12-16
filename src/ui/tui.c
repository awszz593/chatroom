#include "ui/tui.h"

/* TODO: 第 11 项 ncurses 界面实现
 * 要点：整体用 #ifdef WITH_TUI 包裹；未启用时各函数为空实现，保证可编译。
 *       布局：顶部状态栏 / 中部消息滚动区 / 底部输入行；退出时 endwin() 恢复终端。 */

#ifdef WITH_TUI
/* ncurses 相关实现待补 */
#else
/* 空实现（无 ncurses 环境降级） */
#endif
