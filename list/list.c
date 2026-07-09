/*
 * container_list.c
 *
 * 双向链表实现
 * - 哨兵节点环形双向链表
 * - static 函数无下划线前缀 (通过 static 关键字控制可见性)
 * - 通过 g_container_list_vt 暴露接口
 */

/*********************************************************************************************************
*                                              Header File
*********************************************************************************************************/
#include "list.h"
#include <stddef.h>

/*********************************************************************************************************
*                                              Private Macro
*********************************************************************************************************/

/*********************************************************************************************************
*                                              Static Declaration and Variable
*********************************************************************************************************/
static bool List_IsNodeLinked(const container_list_node_t *node);
static void List_UnlinkNode(container_list_node_t *node);

static void List_PushFront(container_list_t *self, container_list_node_t *node);
static void List_PushBack(container_list_t *self, container_list_node_t *node);
static void List_InsertBefore(container_list_t *self, container_list_node_t *pos, container_list_node_t *node);
static void List_InsertAfter(container_list_t *self, container_list_node_t *pos, container_list_node_t *node);

static void List_Remove(container_list_t *self, container_list_node_t *node);
static container_list_node_t *List_PopFront(container_list_t *self);
static container_list_node_t *List_PopBack(container_list_t *self);

static container_list_node_t *List_Front(const container_list_t *self);
static container_list_node_t *List_Back(const container_list_t *self);
static container_list_node_t *List_Next(const container_list_t *self, const container_list_node_t *node);
static container_list_node_t *List_Prev(const container_list_t *self, const container_list_node_t *node);

static bool List_Empty(const container_list_t *self);
static size_t List_Size(const container_list_t *self);

static void List_Clear(container_list_t *self);

const container_list_vt_t g_container_list_vt = {
    .push_front     = List_PushFront,
    .push_back      = List_PushBack,
    .insert_before  = List_InsertBefore,
    .insert_after   = List_InsertAfter,
    .remove         = List_Remove,
    .pop_front      = List_PopFront,
    .pop_back       = List_PopBack,
    .front          = List_Front,
    .back           = List_Back,
    .next           = List_Next,
    .prev           = List_Prev,
    .empty          = List_Empty,
    .size           = List_Size,
    .clear          = List_Clear
};

/*********************************************************************************************************
*                                              Static Function
*********************************************************************************************************/

/*********************************************************************************************************
*   检查节点是否在链表中 (调试辅助)
*
*   @param   node  待检查的节点
*   @return  true  - 节点已在链表中
*            false - 节点不在链表中
*   @note
*********************************************************************************************************/
static bool List_IsNodeLinked(const container_list_node_t *node)
{
    return (node->prev != NULL) && (node->next != NULL);
}

/*********************************************************************************************************
*   从链表中摘除节点 (不重置 owner)
*
*   @param   node  待摘除的节点
*   @return  void
*   @note    node 的 prev/next 由调用者决定是否重置
*********************************************************************************************************/
static void List_UnlinkNode(container_list_node_t *node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
}

/*********************************************************************************************************
*   将节点插入链表头部
*
*   @param   self  链表对象
*   @param   node  待插入的节点
*   @return  void
*   @note   调用者需保证 node 不在任何链表中
*********************************************************************************************************/
static void List_PushFront(container_list_t *self, container_list_node_t *node)
{
    /* 检查节点是否已在链表中 */
    if (node->prev != NULL || node->next != NULL) {
        return;
    }

    node->prev = &self->sentinel;
    node->next = self->sentinel.next;
    self->sentinel.next->prev = node;
    self->sentinel.next = node;
    self->count++;
}

/*********************************************************************************************************
*   将节点插入链表尾部
*
*   @param   self  链表对象
*   @param   node  待插入的节点
*   @return  void
*   @note   调用者需保证 node 不在任何链表中
*********************************************************************************************************/
static void List_PushBack(container_list_t *self, container_list_node_t *node)
{
    /* 检查节点是否已在链表中 */
    if (node->prev != NULL || node->next != NULL) {
        return;
    }

    node->prev = self->sentinel.prev;
    node->next = &self->sentinel;
    self->sentinel.prev->next = node;
    self->sentinel.prev = node;
    self->count++;
}

/*********************************************************************************************************
*   在指定位置之前插入节点
*
*   @param   self  链表对象
*   @param   pos   插入位置 (若为 NULL，则插入到尾部)
*   @param   node  待插入的节点
*   @return  void
*   @note   调用者需保证 node 不在任何链表中
*********************************************************************************************************/
static void List_InsertBefore(container_list_t *self, container_list_node_t *pos, container_list_node_t *node)
{
    if (pos == NULL) {
        List_PushBack(self, node);
        return;
    }

    /* 检查节点是否已在链表中 */
    if (node->prev != NULL || node->next != NULL) {
        return;
    }

    node->prev = pos->prev;
    node->next = pos;
    pos->prev->next = node;
    pos->prev = node;
    self->count++;
}

/*********************************************************************************************************
*   在指定位置之后插入节点
*
*   @param   self  链表对象
*   @param   pos   插入位置 (若为 NULL，则插入到头部)
*   @param   node  待插入的节点
*   @return  void
*   @note   调用者需保证 node 不在任何链表中
*********************************************************************************************************/
static void List_InsertAfter(container_list_t *self, container_list_node_t *pos, container_list_node_t *node)
{
    if (pos == NULL) {
        List_PushFront(self, node);
        return;
    }

    /* 检查节点是否已在链表中 */
    if (node->prev != NULL || node->next != NULL) {
        return;
    }

    node->prev = pos;
    node->next = pos->next;
    pos->next->prev = node;
    pos->next = node;
    self->count++;
}

/*********************************************************************************************************
*   从链表中移除指定节点
*
*   @param   self  链表对象
*   @param   node  待移除的节点 (若为 NULL 或哨兵节点，则无操作)
*   @return  void
*   @note   移除后 node 的 prev/next 会被重置为 NULL
*********************************************************************************************************/
static void List_Remove(container_list_t *self, container_list_node_t *node)
{
    /* 检查是否为 NULL、哨兵、或未插入的节点 */
    if (node == NULL || node == &self->sentinel || node->prev == NULL || node->next == NULL) {
        return;
    }

    List_UnlinkNode(node);
    node->prev = NULL;
    node->next = NULL;
    self->count--;
}

/*********************************************************************************************************
*   移除并返回链表头部节点
*
*   @param   self  链表对象
*   @return  移除的节点指针，若链表为空则返回 NULL
*   @note   移除后节点的 prev/next 会被重置为 NULL
*********************************************************************************************************/
static container_list_node_t *List_PopFront(container_list_t *self)
{
    if (self->sentinel.next == &self->sentinel) {
        return NULL;
    }

    container_list_node_t *node = self->sentinel.next;
    List_Remove(self, node);
    return node;
}

/*********************************************************************************************************
*   移除并返回链表尾部节点
*
*   @param   self  链表对象
*   @return  移除的节点指针，若链表为空则返回 NULL
*   @note   移除后节点的 prev/next 会被重置为 NULL
*********************************************************************************************************/
static container_list_node_t *List_PopBack(container_list_t *self)
{
    if (self->sentinel.prev == &self->sentinel) {
        return NULL;
    }

    container_list_node_t *node = self->sentinel.prev;
    List_Remove(self, node);
    return node;
}

/*********************************************************************************************************
*   获取链表头部节点
*
*   @param   self  链表对象
*   @return  头部节点指针，若链表为空则返回 NULL
*   @note
*********************************************************************************************************/
static container_list_node_t *List_Front(const container_list_t *self)
{
    return (self->sentinel.next == &self->sentinel) ? NULL : self->sentinel.next;
}

/*********************************************************************************************************
*   获取链表尾部节点
*
*   @param   self  链表对象
*   @return  尾部节点指针，若链表为空则返回 NULL
*   @note
*********************************************************************************************************/
static container_list_node_t *List_Back(const container_list_t *self)
{
    return (self->sentinel.prev == &self->sentinel) ? NULL : self->sentinel.prev;
}

/*********************************************************************************************************
*   获取指定节点的下一个节点
*
*   @param   self  链表对象
*   @param   node  当前节点 (若为 NULL，则返回 NULL)
*   @return  下一个节点指针，若已到尾部则返回 NULL
*   @note
*********************************************************************************************************/
static container_list_node_t *List_Next(const container_list_t *self, const container_list_node_t *node)
{
    if (node == NULL || node->next == &self->sentinel) {
        return NULL;
    }
    return (container_list_node_t *)node->next;
}

/*********************************************************************************************************
*   获取指定节点的上一个节点
*
*   @param   self  链表对象
*   @param   node  当前节点 (若为 NULL，则返回 NULL)
*   @return  上一个节点指针，若已到头部则返回 NULL
*   @note
*********************************************************************************************************/
static container_list_node_t *List_Prev(const container_list_t *self, const container_list_node_t *node)
{
    if (node == NULL || node->prev == &self->sentinel) {
        return NULL;
    }
    return (container_list_node_t *)node->prev;
}

/*********************************************************************************************************
*   判断链表是否为空
*
*   @param   self  链表对象
*   @return  true  - 链表为空
*            false - 链表非空
*   @note
*********************************************************************************************************/
static bool List_Empty(const container_list_t *self)
{
    return self->sentinel.next == &self->sentinel;
}

/*********************************************************************************************************
*   获取链表节点数量
*
*   @param   self  链表对象
*   @return  节点数量
*   @note
*********************************************************************************************************/
static size_t List_Size(const container_list_t *self)
{
    return self->count;
}

/*********************************************************************************************************
*   清空链表 (重置所有节点，但不释放内存)
*
*   @param   self  链表对象
*   @return  void
*   @note   所有节点的 prev/next 会被重置为 NULL，owner 保持不变
*********************************************************************************************************/
static void List_Clear(container_list_t *self)
{
    container_list_node_t *node;
    container_list_node_t *tmp;

    CONTAINER_LIST_FOR_EACH_SAFE(self, node, tmp) {
        node->prev = NULL;
        node->next = NULL;
    }

    self->sentinel.prev = &self->sentinel;
    self->sentinel.next = &self->sentinel;
    self->count = 0;
}

/*********************************************************************************************************
*                                              API
*********************************************************************************************************/

/*********************************************************************************************************
*   初始化链表对象
*
*   @param   self  链表对象
*   @return  void
*   @note
*********************************************************************************************************/
void List_Init(container_list_t *self)
{
    self->sentinel.prev = &self->sentinel;
    self->sentinel.next = &self->sentinel;
    self->sentinel.owner = NULL;
    self->count = 0;
    self->vt = &g_container_list_vt;
}