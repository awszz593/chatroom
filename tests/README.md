# 测试

功能实现后在此补充：

- `test_codec.c` —— 编解码单元测试（粘包、半包、超长消息）
- `test_conn_pool.c` —— 连接池并发测试（多线程 acquire/release，跑 ASan/TSan）
- `test_stress.sh` —— 压测脚本：模拟 N 个客户端并发连接、收发消息
- `valgrind.sh` —— 内存泄漏与竞态检查

约定：`make debug` 构建 + `valgrind --tool=helgrind` 检查数据竞争。
