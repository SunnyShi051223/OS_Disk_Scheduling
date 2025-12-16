/* disk.c */
#include "disk.h"

// 比较函数，用于qsort排序
// static 关键字表示该函数只在当前文件内部可见，避免命名冲突
static int cmp(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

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
    printf("平均寻道长度: %.2f\n", (float)total_movement / n);
}

// 2. 最短寻道时间优先 (SSTF)
void SSTF(int start, int requests[], int n) {
    // 申请内存
    int *temp_req = (int *)malloc(n * sizeof(int));
    // 使用 calloc 自动初始化为 0，替代 malloc + 循环赋值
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
        int min_dist = INT_MAX; // 需在头文件包含 <limits.h>
        int index = -1;

        // 寻找最近的未访问磁道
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
    printf("平均寻道长度: %.2f\n", (float)total_movement / n);

    // 必须释放所有动态申请的内存
    free(temp_req);
    free(visited);
}

// 3. 电梯算法 (SCAN - 实际上实现的是 LOOK 逻辑，即到最远请求处掉头)
void SCAN(int start, int requests[], int n, int direction) {
    int *temp_req = (int *)malloc(n * sizeof(int));
    if (!temp_req) {
        printf("内存分配失败！\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        temp_req[i] = requests[i];
    }

    // 对请求序列进行排序
    qsort(temp_req, n, sizeof(int), cmp);

    // 寻找切分点：第一个大于等于 start 的位置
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
        // 方向：增加 (向右)
        // 1. 先向右访问到最大值
        for (int i = split_index; i < n; i++) {
            int dist = abs(temp_req[i] - current);
            total_movement += dist;
            current = temp_req[i];
            printf(" -> %d", current);
        }
        // 2. 掉头向左访问剩余部分
        for (int i = split_index - 1; i >= 0; i--) {
            int dist = abs(temp_req[i] - current);
            total_movement += dist;
            current = temp_req[i];
            printf(" -> %d", current);
        }
    } else {
        // 方向：减小 (向左)
        // 1. 先向左访问到最小值
        for (int i = split_index - 1; i >= 0; i--) {
            int dist = abs(temp_req[i] - current);
            total_movement += dist;
            current = temp_req[i];
            printf(" -> %d", current);
        }
        // 2. 掉头向右访问剩余部分
        for (int i = split_index; i < n; i++) {
            int dist = abs(temp_req[i] - current);
            total_movement += dist;
            current = temp_req[i];
            printf(" -> %d", current);
        }
    }

    printf("\n磁头移动总磁道数: %d\n", total_movement);
    printf("平均寻道长度: %.2f\n", (float)total_movement / n);

    free(temp_req);
}