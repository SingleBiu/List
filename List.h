/*
 * @Author: SingleBiu
 * @Date: 2021-07-01 18:55:21
 * @LastEditors: SingleBiu
 * @LastEditTime: 2026-12-26 20:18:57
 * @Description: 双向链表头文件
 */
#if !defined(__List_H__)
#define __List_H__

#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

typedef struct List
{
    char        *pathname;
    struct List *prev;
    struct List *next;
} List;

typedef struct Head_List
{
    int          len;
    struct List *pic_list;
} Head_List;

Head_List *init_List(void);
int        readdirent(DIR *dir, const char *path);
Head_List *insert_List(Head_List *h, List *p);
int        get_ListLen(Head_List *h);
void       print_List(Head_List *h);
void       free_List(Head_List *h);

/* 全局头节点 getter（定义在 List.c 中） */
Head_List *get_GlobalHead(void);

#endif // __List_H__