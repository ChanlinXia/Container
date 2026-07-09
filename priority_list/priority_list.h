/*********************************************************************************************************
*
*   @author   Created by Chanlin on 2026/7/7.
*   @version  1.0
*   @update   
*********************************************************************************************************/
#ifndef STI_CHIP_PRIORITY_LIST_H
#define STI_CHIP_PRIORITY_LIST_H

/*********************************************************************************************************
*                                               Header File
*********************************************************************************************************/
#include <stddef.h>
#include <stdbool.h>
#include "list.h"

#ifdef __cplusplus
extern "C" {
#endif

/*********************************************************************************************************
*                                               Public Macro
*********************************************************************************************************/

/* ==================== 节点辅助宏 ==================== */
#define CONTAINER_PRIORITY_LIST_NODE_INIT(node_ptr, owner_ptr) \
do {                                                                \
    CONTAINER_LIST_NODE_INIT(&(node_ptr)->node, owner_ptr);         \
} while (0)


#define CONTAINER_PRIORITY_LIST_ENTRY(node, type, member) \
((type *)((char *)(node) - offsetof(type, member)))

/*********************************************************************************************************
*                                               Enum
*********************************************************************************************************/

/*********************************************************************************************************
*                                               Public Structure
*********************************************************************************************************/
struct container_priority_list_t;
struct container_priority_list_node_t;
struct container_priority_list_vt_t;

/* ==================== 优先级列表节点 ==================== */
typedef struct container_priority_list_node_t {
    container_list_node_t node;       /* 嵌入链表节点 */
    // int priority;                     /* 优先级值 (数值越小优先级越高) */
} container_priority_list_node_t;

/* ==================== 优先级比较器 ==================== */
/* 返回值: < 0 表示 a 优先级高于 b, 0 表示相等, > 0 表示 a 优先级低于 b */
typedef int (*container_priority_compare_t)(const container_priority_list_node_t *a,
                                            const container_priority_list_node_t *b);

/* ==================== 虚函数表 ==================== */
typedef struct container_priority_list_vt_t {
    /* 插入操作 - O(n) */
    void (*insert)(struct container_priority_list_t *self, container_priority_list_node_t *node);

    /* 删除操作 - O(1) */
    void (*remove)(struct container_priority_list_t *self, container_priority_list_node_t *node);
    container_priority_list_node_t *(*pop_front)(struct container_priority_list_t *self);
    container_priority_list_node_t *(*pop_back)(struct container_priority_list_t *self);

    /* 访问操作 - O(1) */
    container_priority_list_node_t *(*front)(const struct container_priority_list_t *self);
    container_priority_list_node_t *(*back)(const struct container_priority_list_t *self);

    /* 查询操作 */
    bool (*empty)(const struct container_priority_list_t *self);
    size_t (*size)(const struct container_priority_list_t *self);

    /* 清空操作 - O(n) */
    void (*clear)(struct container_priority_list_t *self);
} container_priority_list_vt_t;

/* ==================== 优先级列表对象 ==================== */
typedef struct container_priority_list_t {
    const container_priority_list_vt_t *vt;
    container_list_t list;                     /* 组合: 内部链表 */
    container_priority_compare_t compare;      /* 优先级比较器 */
} container_priority_list_t;

/* ==================== 外部虚表 ==================== */
// extern const container_priority_list_vt_t g_container_priority_list_vt;

/*********************************************************************************************************
*                                               API List
*********************************************************************************************************/
void PriorityList_Init(container_priority_list_t *self, container_priority_compare_t compare);
void PriorityList_SetComparator(container_priority_list_t *self, container_priority_compare_t compare);



#ifdef __cplusplus
}
#endif

#endif /* STI_CHIP_PRIORITY_LIST_H */