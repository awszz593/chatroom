/* 程序入口：解析命令行参数，按角色（服务端 / 客户端）分发。
 * 当前为框架骨架：仅打印版本信息，功能待实现。 */

#include <stdio.h>
#include <string.h>

#include "common.h"
#include "config.h"

static void usage(const char *prog)
{
    printf("用法: %s [server|client] [选项]\n", prog);
    printf("  server  -c <配置文件>   启动服务端（默认 config/server.conf）\n");
    printf("  client  -H <host> -p <port> -n <昵称>\n");
    printf("  -v, --version           显示版本\n");
    printf("  -h, --help              显示帮助\n");
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        usage(argv[0]);
        return 0;
    }

    if (strcmp(argv[1], "-v") == 0 || strcmp(argv[1], "--version") == 0) {
        printf("%s %s\n", CR_NAME, CR_VERSION);
        return 0;
    }

    /* TODO: 解析参数后分别调用 cr_server_run() / cr_client_run() */
    printf("%s %s — 框架骨架，功能待实现\n", CR_NAME, CR_VERSION);
    (void)argc;
    (void)argv;
    return 0;
}
