/* main.c */
#include "disk.h"

void print_menu() {
    printf("\n=============================\n");
    printf("      磁盘调度算法模拟系统      \n");
    printf("=============================\n");
    printf("1. 输入/重置 磁盘请求序列\n");
    printf("2. 执行 先来先服务 (FCFS)\n");
    printf("3. 执行 最短寻道时间优先 (SSTF)\n");
    printf("4. 执行 电梯算法 (SCAN)\n");
    printf("0. 退出\n");
    printf("=============================\n");
    printf("请输入选项: ");
}

int main() {
    // 禁用输出缓冲，确保 print 立即显示（解决部分IDE控制台不显示提示词的问题）
    setvbuf(stdout, NULL, _IONBF, 0);

    int requests[MAX_REQUESTS];
    int n = 0;      // 请求数量
    int start = 0;  // 起始磁头位置
    int direction = 1; // 1: 增加方向, 0: 减小方向
    int choice;
    int has_input = 0; // 标记是否已输入数据

    while (1) {
        print_menu();
        // 检查 scanf 返回值防止死循环（虽然作业中不强求，但更健壮）
        if (scanf("%d", &choice) != 1) {
            // 清除缓冲区中的非数字字符
            while(getchar() != '\n');
            printf("输入无效，请输入数字。\n");
            continue;
        }

        if (choice == 0) break;

        // 如果未输入数据且选了算法，强制先输入
        if (choice != 1 && !has_input) {
            printf("\n[警告] 请先执行步骤 1 输入数据！\n");
            continue;
        }

        switch (choice) {
            case 1:
                printf("\n请输入当前磁头位置: ");
                scanf("%d", &start);

                printf("请输入请求磁道的数量 (最大 %d): ", MAX_REQUESTS);
                scanf("%d", &n);

                if (n > MAX_REQUESTS) {
                    printf("[提示] 输入数量超过上限，已自动截断为 %d。\n", MAX_REQUESTS);
                    n = MAX_REQUESTS;
                }
                if (n <= 0) {
                    printf("[错误] 请求数量必须大于0。\n");
                    has_input = 0;
                    break;
                }

                printf("请输入 %d 个磁道号 (用空格分隔): ", n);
                for (int i = 0; i < n; i++) {
                    scanf("%d", &requests[i]);
                }

                printf("请输入SCAN算法移动方向 (1:磁道号增加, 0:磁道号减小): ");
                scanf("%d", &direction);

                has_input = 1;
                printf("[成功] 数据已录入。\n");
                break;

            case 2:
                FCFS(start, requests, n);
                break;

            case 3:
                SSTF(start, requests, n);
                break;

            case 4:
                SCAN(start, requests, n, direction);
                break;

            default:
                printf("无效选项，请重试。\n");
        }
    }

    return 0;
}