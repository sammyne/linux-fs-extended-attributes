#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/xattr.h> // 扩展属性头文件
#include <errno.h>

// 定义自定义属性的名称
// 注意：用户自定义属性通常需要以 "user." 开头
#define ATTR_NAME "user.my_comment"
#define ATTR_VALUE "This is a secret metadata"
#define NEW_ATTR_VALUE "Updated metadata value"

int main(int argc, char *argv[]) {
    const char *filename = "hello-world.txt";

    // 创建测试文件
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error creating file");
        exit(EXIT_FAILURE);
    }
    fprintf(fp, "Hello World\n");
    fclose(fp);
    printf("Created file: %s\n", filename);

    printf("Operating on file: %s\n", filename);

    // ==========================================
    // 1. 设置属性
    // ==========================================
    printf("\n[1] Setting attribute...\n");
    // int setxattr(const char *path, const char *name, const void *value, size_t size, int flags);
    // flags: 0 表示创建或替换
    if (setxattr(filename, ATTR_NAME, ATTR_VALUE, strlen(ATTR_VALUE), 0) == -1) {
        perror("Error setting xattr");
        // 如果文件系统不支持 xattr，这里会报错 (Operation not supported)
    } else {
        printf("Set '%s' to '%s'\n", ATTR_NAME, ATTR_VALUE);
    }

    // ==========================================
    // 2. 获取属性
    // ==========================================
    printf("\n[2] Getting attribute...\n");
    char buffer[128];
    ssize_t len;

    // 第一次调用 getxattr 获取值所需的缓冲区大小
    len = getxattr(filename, ATTR_NAME, NULL, 0);
    if (len == -1) {
        perror("Error getting xattr size");
    } else {
        // 第二次调用获取实际的值
        if (getxattr(filename, ATTR_NAME, buffer, len) != -1) {
            buffer[len] = '\0'; // 确保字符串结尾
            printf("Retrieved '%s': %s\n", ATTR_NAME, buffer);
        }
    }

    // ==========================================
    // 3. 列出文件所有属性名称
    // ==========================================
    printf("\n[3] Listing all attributes...\n");
    char list_buf[256];
    ssize_t list_len;

    list_len = listxattr(filename, list_buf, sizeof(list_buf));
    if (list_len == -1) {
        perror("Error listing xattrs");
    } else {
        printf("Found %zd bytes of attribute names.\n", list_len);
        
        // 解析返回的连续字符串列表
        char *name_ptr = list_buf;
        while (name_ptr < list_buf + list_len) {
            printf(" - Attribute: %s\n", name_ptr);
            name_ptr += strlen(name_ptr) + 1; // 移动到下一个字符串
        }
    }

    // ==========================================
    // 4. 修改属性
    // ==========================================
    printf("\n[4] Updating attribute...\n");
    if (setxattr(filename, ATTR_NAME, NEW_ATTR_VALUE, strlen(NEW_ATTR_VALUE), 0) == -1) {
        perror("Error updating xattr");
    } else {
        // 验证修改
        len = getxattr(filename, ATTR_NAME, buffer, sizeof(buffer) - 1);
        if (len != -1) {
            buffer[len] = '\0';
            printf("Updated value is now: %s\n", buffer);
        }
    }

    // ==========================================
    // 5. 删除属性
    // ==========================================
    printf("\n[5] Removing attribute...\n");
    if (removexattr(filename, ATTR_NAME) == -1) {
        perror("Error removing xattr");
    } else {
        printf("Attribute '%s' removed.\n", ATTR_NAME);
    }

    // ==========================================
    // 6. 删除测试文件
    // ==========================================
    printf("\n[6] Removing test file...\n");
    if (remove(filename) == -1) {
        perror("Error removing file");
    } else {
        printf("File '%s' removed.\n", filename);
    }

    return 0;
}
