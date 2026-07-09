/*********************************************************************************************************
*
*   @author   Created by Chanlin on 2026/7/7.
*   @version  1.0
*   @update   
*********************************************************************************************************/

#ifndef STI_CHIP_LIST_H
#define STI_CHIP_LIST_H

/*********************************************************************************************************
*                                               Header File
*********************************************************************************************************/
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif
/*********************************************************************************************************
*                                               Public Macro
*********************************************************************************************************/
/* ==================== 遍历宏 ==================== */
#define CONTAINER_LIST_FOR_EACH(list, node) \
for ((node) = (list)->vt->front(list); \
(node) != NULL; \
(node) = (list)->vt->next(list, (node)))

#define CONTAINER_LIST_FOR_EACH_SAFE(list, node, tmp) \
for ((node) = (list)->vt->front(list), \
(tmp) = (node) ? (list)->vt->next(list, (node)) : NULL; \
(node) != NULL; \
(node) = (tmp), \
(tmp) = (tmp) ? (list)->vt->next(list, (tmp)) : NULL)

#define CONTAINER_LIST_FOR_EACH_REVERSE(list, node) \
for ((node) = (list)->vt->back(list); \
(node) != NULL; \
(node) = (list)->vt->prev(list, (node)))

#define CONTAINER_LIST_FOR_EACH_REVERSE_SAFE(list, node, tmp) \
for ((node) = (list)->vt->back(list), \
(tmp) = (node) ? (list)->vt->prev(list, (node)) : NULL; \
(node) != NULL; \
(node) = (tmp), \
(tmp) = (tmp) ? (list)->vt->prev(list, (tmp)) : NULL)

/* ==================== 节点辅助宏 ==================== */
#define CONTAINER_LIST_NODE_INIT(node_ptr, owner_ptr)    \
do {                                                     \
    (node_ptr)->owner = (void *)(owner_ptr);             \
    (node_ptr)->prev = NULL;                             \
    (node_ptr)->next = NULL;                             \
} while (0)

#define CONTAINER_LIST_ENTRY(node, type, member) \
((type *)((char *)(node) - offsetof(type, member)))

/*********************************************************************************************************
*                                               Enum
*********************************************************************************************************/

/*********************************************************************************************************
*                                               Public Structure
*********************************************************************************************************/
struct container_list_t;
struct container_list_node_t;
struct container_list_vt_t;

/* ==================== 链表节点 ==================== */
typedef struct container_list_node_t {
    void *owner;                /* 指向拥有此节点的对象 */
    struct container_list_node_t *prev;
    struct container_list_node_t *next;
}container_list_node_t;

/* ==================== 虚函数表 ==================== */
typedef struct container_list_vt_t {
	/* 插入操作 - O(1) */
	void (*push_front)(struct container_list_t *self, struct container_list_node_t *node);
	void (*push_back)(struct container_list_t *self, struct container_list_node_t *node);
	void (*insert_before)(struct container_list_t *self, struct container_list_node_t *pos, struct container_list_node_t *node);
	void (*insert_after)(struct container_list_t *self, struct container_list_node_t *pos, struct container_list_node_t *node);

	/* 删除操作 - O(1) */
	void (*remove)(struct container_list_t *self, struct container_list_node_t *node);
	struct container_list_node_t *(*pop_front)(struct container_list_t *self);
	struct container_list_node_t *(*pop_back)(struct container_list_t *self);

	/* 访问操作 - O(1) */
	struct container_list_node_t *(*front)(const struct container_list_t *self);
	struct container_list_node_t *(*back)(const struct container_list_t *self);
	struct container_list_node_t *(*next)(const struct container_list_t *self, const struct container_list_node_t *node);
	struct container_list_node_t *(*prev)(const struct container_list_t *self, const struct container_list_node_t *node);

	/* 查询操作 */
	bool (*empty)(const struct container_list_t *self);
	size_t (*size)(const struct container_list_t *self);

	/* 清空操作 - O(n) */
	void (*clear)(struct container_list_t *self);
}container_list_vt_t;

/* ==================== 链表对象 ==================== */
typedef struct container_list_t {
	struct container_list_node_t sentinel;  /* 哨兵节点，不应直接访问 */
	size_t count;               /* 节点数量，不应直接访问 */
	const struct container_list_vt_t *vt;   /* 虚函数表 */
}container_list_t;

/*********************************************************************************************************
*                                               API List
*********************************************************************************************************/
void List_Init(struct container_list_t *self);

#ifdef __cplusplus
}
#endif

#endif //STI_CHIP_LIST_H
