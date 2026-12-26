/*
 * @Author: SingleBiu
 * @Date: 2026-12-17 10:14:03
 * @LastEditors: SingleBiu
 * @LastEditTime: 2026-12-26 20:17:48
 * @Description: 遍历目录，收集 bmp/jpg 到双向循环链表并打印
 */
#include "List.h"

int main(int argc, char *argv[])
{
    /* 修复：路径统一以 '/' 结尾，避免 sprintf 拼接错误 */
    const char *raw = (argc > 1) ? argv[1] : ".";
    char path[256];
    size_t n = strlen(raw);
    if (raw[n - 1] == '/')
        snprintf(path, sizeof(path), "%s", raw);
    else
        snprintf(path, sizeof(path), "%s/", raw);

    /* 初始化全局链表头（原来漏掉调用，导致 H 为 NULL） */
    if (init_List() == NULL)
        return 1;

    DIR *dir = opendir(path);
    if (!dir) {
        perror("opendir");
        free_List(get_GlobalHead());
        return 1;
    }

    /* 读取目录项并加入链表 */
    readdirent(dir, path);
    closedir(dir);   /* 修复：关闭目录流，避免资源泄漏 */

    /* 修复：局部变量改名，避免遮蔽全局 H */
    Head_List *head = get_GlobalHead();
    printf("\n链表中共有 %d 个节点\n", get_ListLen(head));

    print_List(head);

    free_List(head);

    system("pause");
    return 0;
}