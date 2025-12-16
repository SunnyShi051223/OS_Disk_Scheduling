//
// Created by 32874 on 2025/12/16.
//

#ifndef OS_DISK_SCHEDULING_DISK_H
#define OS_DISK_SCHEDULING_DISK_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>

#define MAX_REQUESTS 100

// 函数声明
void FCFS(int start, int requests[], int n);
void SSTF(int start, int requests[], int n);
void SCAN(int start, int requests[], int n, int direction);


#endif //OS_DISK_SCHEDULING_DISK_H
