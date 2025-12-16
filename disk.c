//
// Created by 32874 on 2025/12/16.
//

#include "disk.h"


int cmp (const void * a, const void * b)
{
    return ( *(int*)a - *(int*)b );
}

//qsort 函数实现快排 时间算法o；
//qsort(nums, numsSize, sizeof(int), cmpfunc);

void FCFS(int start,int requests[],int n){
    int current=start;
    int total_movement=0;

    printf("\n ---[FCFS] 调度结果---\n");
    printf("访问顺序: %d",start);

    for(int i=0;i<n;i++){
        int distance=abs(requests[i]-current);
        total_movement+=distance;
        printf(" -> %d",requests[i]);
        current=requests[i];
    }

    printf("\n磁头移动总磁道数: %d\n", total_movement);
    printf("平均寻道长度: %.2f\n", (float)total_movement / n);
}

void SSTF(int start,int requests[],int n){
    int *temp_req=(int*)malloc(n*sizeof(int));
    int *visited=(int*) malloc(n*sizeof(int));

    for(int i=0;i<n;i++){
        temp_req[i]=requests[i];
        visited[i]=0;
    }

    int current=start;
    int total_movement=0;
    int count=0;

    printf("\n--- [SSTF] 调度结果 ---\n");
    printf("访问顺序: %d", start);

    while(count<n){
        int min_dist=INT_MAX;
        int index=-1;

        for(int i=0;i<n;i++){
            if(!visited[i]){
                int dist=abs(temp_req[i]-current);
                if(dist<min_dist){
                    min_dist=dist;
                    index=i;
                }
            }
        }

        if(index!=-1){
            visited[index]=1;
            total_movement+=min_dist;
            current=temp_req[index];
            printf(" -> %d",current);
            count++;
        }
    }

    printf("\n磁头移动总磁道数: %d\n", total_movement);
    printf("平均寻道长度: %.2f\n", (float)total_movement / n);

    free(temp_req);
    free(visited);
}

void SCAN(int start,int requests[],int n,int direction){
    int *temp_req=(int*)malloc(sizeof(int)*n);
    for(int i=0;i<n;i++){
        temp_req[i]=requests[i];
    }

    qsort(temp_req,n,sizeof(int),cmp);

    int split_index=-1;
    for(int i=0;i<n;i++){
        if(temp_req[i]>=start){
            split_index=i;
            break;
        }
    }

    int current=start;
    int total_movement=0;

    printf("\n--- [SCAN/Elevator] 调度结果 ---\n");
    printf("访问顺序: %d", start);

    if(split_index==-1){
        split_index=n;
    }

    if(direction==1){
        for(int i=split_index;i<n;i++){
            int dist=abs(temp_req[i]-current);
            total_movement+=dist;
            current=temp_req[i];
            printf(" -> %d",current);
        }

        for(int i=split_index-1;i>=0;i--){
            int dist=abs(temp_req[i]-current);
            total_movement+=dist;
            current=temp_req[i];
            printf(" -> %d",current);
        }
    }else{
        for(int i=split_index-1;i>=0;i--){
            int dist=abs(temp_req[i]-current);
            total_movement+=dist;
            current=temp_req[i];
            printf(" -> %d",current);
        }

        for(int i=split_index;i<n;i++){
            int dist=abs(temp_req[i]-current);
            total_movement+=dist;
            current=temp_req[i];
            printf(" -> %d",current);
        }
    }

    printf("\n磁头移动总磁道数: %d\n", total_movement);
    printf("平均寻道长度: %.2f\n", (float)total_movement / n);

    free(temp_req);
}