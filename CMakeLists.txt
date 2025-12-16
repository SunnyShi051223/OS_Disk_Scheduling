cmake_minimum_required(VERSION 3.28)
project(OS_Disk_Scheduling C)

set(CMAKE_C_STANDARD 11)

add_executable(OS_Disk_Scheduling main.c
        disk.c
        disk.h)
