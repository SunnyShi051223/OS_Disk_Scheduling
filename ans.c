//
// Created by 32874 on 2025/12/16.
//

/* * 磁盘调度算法模拟系统 (Disk Scheduling Simulator)
 * 包含算法: FCFS, SSTF, SCAN (LOOK variant)
 * * 提交说明: 本代码为单文件版本，可以直接在 OJ 或编译器中运行。
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h> // 必须包含，用于 INT_MAX

// 最大请求数限制
#define MAX_REQUESTS 100

// --- 函数声明 ---
void FCFS(int start, int requests[], int n);
void SSTF(int start, int requests[], int n);
void SCAN(int start, int requests[], int n, int direction);

// 辅助函数：qsort 的比较函数
static int cmp(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

// --- 算法实现 ---

// 1. 先来先服务 (FCFS)
void FCFS(int start, int requests[], int n) {
    int current = start;
    int total_movement = 0;

    printf("\n--- [FCFS] 调度结果 ---\n");
    printf("访问顺序: %d", start);

    for (int i = 0; i < n; i++) {
        int distance = abs(requests[i] - current);
        total_movement += distance;
        printf(" -> %d", requests[i]);
        current = requests[i];
    }

    printf("\n磁头移动总磁道数: %d\n", total_movement);
    if (n > 0)
        printf("平均寻道长度: %.2f\n", (float)total_movement / n);
}

// 2. 最短寻道时间优先 (SSTF)
void SSTF(int start, int requests[], int n) {
    // 申请内存
    int *temp_req = (int *)malloc(n * sizeof(int));
    // 使用 calloc 自动初始化为 0，替代 malloc + 循环赋值，效率更高且防错
    int *visited = (int *)calloc(n, sizeof(int));

    // 严谨性检查：防止内存分配失败
    if (!temp_req || !visited) {
        printf("内存分配失败！\n");
        if (temp_req) free(temp_req);
        if (visited) free(visited);
        return;
    }

    // 复制请求序列
    for (int i = 0; i < n; i++) {
        temp_req[i] = requests[i];
    }

    int current = start;
    int total_movement = 0;
    int count = 0;

    printf("\n--- [SSTF] 调度结果 ---\n");
    printf("访问顺序: %d", start);

    while (count < n) {
        int min_dist = INT_MAX;
        int index = -1;

        // 寻找距离当前磁头最近的未访问磁道
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                int dist = abs(temp_req[i] - current);
                if (dist < min_dist) {
                    min_dist = dist;
                    index = i;
                }
            }
        }

        if (index != -1) {
            visited[index] = 1;
            total_movement += min_dist;
            current = temp_req[index];
            printf(" -> %d", current);
            count++;
        }
    }

    printf("\n磁头移动总磁道数: %d\n", total_movement);
    if (n > 0)
        printf("平均寻道长度: %.2f\n", (float)total_movement / n);

    // 释放动态内存
    free(temp_req);
    free(visited);
}

// 3. 电梯算法 (SCAN)
// 注：此处实现的是 LOOK 算法（到达最远的请求处即掉头，不强行走到磁盘边界 0 或 MAX）
// direction: 1 代表向磁道号增加的方向, 0 代表向减小的方向
void SCAN(int start, int requests[], int n, int direction) {
    int *temp_req = (int *)malloc(n * sizeof(int));
    if (!temp_req) {
        printf("内存分配失败！\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        temp_req[i] = requests[i];
    }

    // 先排序
    qsort(temp_req, n, sizeof(int), cmp);

    // 找到当前位置在有序序列中的分割点
    // split_index 是第一个大于等于 start 的请求的索引
    int split_index = -1;
    for (int i = 0; i < n; i++) {
        if (temp_req[i] >= start) {
            split_index = i;
            break;
        }
    }

    // 如果所有请求都比 start 小，split_index 保持 -1，需修正为 n
    // 这样下面的循环逻辑才能正确处理（只向减小方向移动）
    if (split_index == -1) {
        split_index = n;
    }

    int current = start;
    int total_movement = 0;

    printf("\n--- [SCAN/Elevator] 调度结果 ---\n");
    printf("访问顺序: %d", start);

    if (direction == 1) {
        // 向大方向移动 (先访问右边，再掉头访问左边)
        // 1. 右边部分 (split_index 到 n-1)
        for (int i = split_index; i < n; i++) {
            int dist = abs(temp_req[i] - current);
            total_movement += dist;
            current = temp_req[i];
            printf(" -> %d", current);
        }
        // 2. 左边部分 (split_index-1 到 0)
        for (int i = split_index - 1; i >= 0; i--) {
            int dist = abs(temp_req[i] - current);
            total_movement += dist;
            current = temp_req[i];
            printf(" -> %d", current);
        }
    } else {
        // 向小方向移动 (先访问左边，再掉头访问右边)
        // 1. 左边部分 (split_index-1 到 0)
        for (int i = split_index - 1; i >= 0; i--) {
            int dist = abs(temp_req[i] - current);
            total_movement += dist;
            current = temp_req[i];
            printf(" -> %d", current);
        }
        // 2. 右边部分 (split_index 到 n-1)
        for (int i = split_index; i < n; i++) {
            int dist = abs(temp_req[i] - current);
            total_movement += dist;
            current = temp_req[i];
            printf(" -> %d", current);
        }
    }

    printf("\n磁头移动总磁道数: %d\n", total_movement);
    if (n > 0)
        printf("平均寻道长度: %.2f\n", (float)total_movement / n);

    free(temp_req);
}

// --- 主菜单与主函数 ---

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
    // 禁用输出缓冲，确保 print 立即显示（解决部分评测机不显示提示词的问题）
    setvbuf(stdout, NULL, _IONBF, 0);

    int requests[MAX_REQUESTS];
    int n = 0;      // 请求数量
    int start = 0;  // 起始磁头位置
    int direction = 1; // 1: 增加方向, 0: 减小方向
    int choice;
    int has_input = 0; // 标记是否已输入数据

    while (1) {
        print_menu();

        // 增加对 scanf返回值的检查，防止非数字输入导致死循环
        if (scanf("%d", &choice) != 1) {
            // 清除输入缓冲区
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

                // 健壮性检查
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