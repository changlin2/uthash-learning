#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "src/uthash.h"

// 1. 定义哈希表条目结构体
typedef struct {
    int id;              // 键（必须是整数，且命名为 id）
    char name[50];       // 值（可以是任意你需要的字段）
    UT_hash_handle hh;   // 哈希句柄（必须存在）
} User;

User *users = NULL;      // 哈希表指针（初始为 NULL）

// 2. 插入/更新
void add_user(int id, const char *name) {
    User *u;
    HASH_FIND_INT(users, &id, u);  // 先查找是否已存在
    if (u == NULL) {
        u = (User *)malloc(sizeof(User));
        u->id = id;
        HASH_ADD_INT(users, id, u); // 添加到哈希表，注意参数：表指针，键字段名，新条目指针
    }
    strcpy(u->name, name);
}

// 3. 查找
User *find_user(int id) {
    User *u;
    HASH_FIND_INT(users, &id, u);
    return u;
}

// 4. 删除
void delete_user(int id) {
    User *u;
    HASH_FIND_INT(users, &id, u);
    if (u) {
        HASH_DEL(users, u);
        free(u);
    }
}

// 5. 遍历所有条目
void print_all() {
    User *u, *tmp;
    printf("All users:\n");
    HASH_ITER(hh, users, u, tmp) {
        printf("  id=%d, name=%s\n", u->id, u->name);
    }
}

// 6. 清空整个哈希表
void delete_all() {
    User *u, *tmp;
    HASH_ITER(hh, users, u, tmp) {
        HASH_DEL(users, u);
        free(u);
    }
}

int main() {
    // 插入一些用户
    add_user(1, "Alice");
    add_user(2, "Bob");
    add_user(3, "Charlie");
    add_user(2, "Bobby");  // 覆盖 id=2 的 name

    print_all();

    // 查找
    User *u = find_user(2);
    if (u) printf("\nFound user 2: %s\n", u->name);

    // 删除
    delete_user(3);
    printf("\nAfter deleting user 3:\n");
    print_all();

    // 清空
    delete_all();
    printf("\nAfter delete_all: users=%p\n", users);

    return 0;
}