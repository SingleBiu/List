/*
 * @Author: SingleBiu
 * @Date: 2021-07-01 18:55:31
 * @LastEditors: SingleBiu
 * @LastEditTime: 2026-12-26 20:19:04
 * @Description: 不带头结点的双向循环链表
 */
#include "List.h"

/* 全局链表头节点：定义一次，供 readdirent / get_GlobalHead 使用 */
Head_List *H = NULL;

/**
 * @description: 初始化双向链表的头结点
 * @return {Head_List *} 返回双向循环链表的头结点
 */
Head_List *init_List(void)
{
    /* 修复：sizeof(H) 是指针大小，必须用 sizeof(Head_List) */
    H = (Head_List *)malloc(sizeof(Head_List));
    if (H == NULL) {
        perror("malloc Head_List");
        return NULL;
    }
    H->len      = 0;
    H->pic_list = NULL;   /* 修复：显式初始化，避免读取未初始化值 */
    return H;
}

/**
 * @description: 读取指定路径下的文件，并将 bmp/jpg 文件加入双向循环链表
 * @param {DIR} *dir
 * @param {const char} *path  传入的路径（需以 '/' 结尾）
 * @return {int} (0) 正常退出
 */
int readdirent(DIR *dir, const char *path)
{
    int total_size = 0;   /* 所有图片文件的总大小 */
    int i = 0;            /* bmp 图片数量 */
    int j = 0;            /* jpg 图片数量 */
    int k = 0;            /* 子目录数量 */

    struct dirent *p = NULL;

    while ((p = readdir(dir)) != NULL)
    {
        /* 修复：跳过 . 和 .. ，避免统计偏差 */
        if (strcmp(p->d_name, ".") == 0 || strcmp(p->d_name, "..") == 0)
            continue;

        /* 修复：用 snprintf 防止缓冲区溢出，并增大缓冲区 */
        char filename[1024];
        snprintf(filename, sizeof(filename), "%s%s", path, p->d_name);

        struct stat st;
        /* 修复：检查 stat 返回值 */
        if (stat(filename, &st) == -1) {
            perror("stat");
            continue;
        }

        /* 是普通文件 */
        if (S_ISREG(st.st_mode))
        {
            /* 以 .bmp 结尾的文件 */
            if (strstr(p->d_name, ".bmp") != NULL)
            {
                /* 修复：变量名不再与类型名 List 冲突 */
                List *node = (List *)malloc(sizeof(List));
                if (node == NULL) { perror("malloc List"); continue; }
                node->next = NULL;
                node->prev = NULL;
                node->pathname = (char *)malloc(strlen(filename) + 1);
                if (node->pathname == NULL) { perror("malloc pathname"); free(node); continue; }
                strcpy(node->pathname, filename);

                H = insert_List(H, node);
                i++;
                total_size += (int)st.st_size;   /* 修复：只统计图片大小 */
            }
            /* 以 .jpg 结尾的文件 */
            else if (strstr(p->d_name, ".jpg") != NULL)
            {
                List *node = (List *)malloc(sizeof(List));
                if (node == NULL) { perror("malloc List"); continue; }
                node->next = NULL;
                node->prev = NULL;
                node->pathname = (char *)malloc(strlen(filename) + 1);
                if (node->pathname == NULL) { perror("malloc pathname"); free(node); continue; }
                strcpy(node->pathname, filename);

                H = insert_List(H, node);
                j++;
                total_size += (int)st.st_size;   /* 修复：只统计图片大小 */
            }
        }
        /* 是目录 */
        else if (S_ISDIR(st.st_mode))
        {
            k++;
        }

        printf("\n|| %s ||\n", filename);
    }

    printf("这个目录下面有 %d 个bmp文件  %d 个jpg文件  %d 个子目录  总大小为 %d KB\n",
           i, j, k, total_size / 1024);

    return 0;
}

/**
 * @description: 向带头结点的双向循环链表插入一个结点（尾插）
 * @param {Head_List} *h 头结点
 * @param {List} *p      待插入结点
 * @return {Head_List*}  返回头结点
 */
Head_List *insert_List(Head_List *h, List *p)
{
    if (h == NULL || p == NULL) return h;

    if (h->len == 0)
    {
        h->pic_list = p;
        p->next = p->prev = p;   /* 单节点自环 */
        h->len++;
        return h;
    }

    /* 尾插：找到最后一个节点（其 next 指向 pic_list） */
    List *tmp = h->pic_list;
    while (tmp->next != h->pic_list)
        tmp = tmp->next;

    tmp->next      = p;
    p->prev        = tmp;
    p->next        = h->pic_list;
    h->pic_list->prev = p;

    h->len++;
    return h;
}

Head_List *get_GlobalHead(void)
{
    return H;
}

int get_ListLen(Head_List *h)
{
    if (h == NULL) return -1;
    return h->len;
}

/**
 * @description: 打印链表中所有路径（修复：循环链表用 do-while 遍历一圈）
 */
void print_List(Head_List *h)
{
    if (h == NULL || h->len == 0 || h->pic_list == NULL) return;

    List *p = h->pic_list;
    do {
        printf("%s\n", p->pathname);
        p = p->next;
    } while (p != h->pic_list);   /* 回到起点即止 */
}

/**
 * @description: 释放链表及头节点（修复：死循环 + double free）
 */
void free_List(Head_List *h)
{
    if (h == NULL) return;

    if (h->pic_list != NULL)
    {
        List *head = h->pic_list;
        List *p    = head;
        do {
            List *next = p->next;
            free(p->pathname);
            free(p);
            p = next;
        } while (p != head);   /* 遍历一圈后停止，不再访问已释放节点 */
    }

    free(h);
    H = NULL;   /* 全局指针置空，防止悬空引用 */
}