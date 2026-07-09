/*********************************************************************************************************
*
*   @author   Created by Chanlin on 2026/7/7.
*   @version  1.0
*   @update   
*********************************************************************************************************/
/*********************************************************************************************************
*                                               Header File
*********************************************************************************************************/
#include "priority_list.h"
#include <stddef.h>

/*********************************************************************************************************
*                                               Private Macro
*********************************************************************************************************/

/*********************************************************************************************************
*                                               Static Declaration and Variable
*********************************************************************************************************/
static void PriorityList_Insert(container_priority_list_t *self, container_priority_list_node_t *node);
static void PriorityList_Remove(container_priority_list_t *self, container_priority_list_node_t *node);
static container_priority_list_node_t *PriorityList_PopFront(container_priority_list_t *self);
static container_priority_list_node_t *PriorityList_PopBack(container_priority_list_t *self);

static container_priority_list_node_t *PriorityList_Front(const container_priority_list_t *self);
static container_priority_list_node_t *PriorityList_Back(const container_priority_list_t *self);

static bool PriorityList_Empty(const container_priority_list_t *self);
static size_t PriorityList_Size(const container_priority_list_t *self);

static void PriorityList_Clear(container_priority_list_t *self);

const container_priority_list_vt_t g_container_priority_list_vt = {
    .insert     = PriorityList_Insert,
    .remove     = PriorityList_Remove,
    .pop_front  = PriorityList_PopFront,
    .pop_back   = PriorityList_PopBack,
    .front      = PriorityList_Front,
    .back       = PriorityList_Back,
    .empty      = PriorityList_Empty,
    .size       = PriorityList_Size,
    .clear      = PriorityList_Clear
};

/*********************************************************************************************************
*                                               Static Function
*********************************************************************************************************/
/*********************************************************************************************************
*   内部辅助: 获取节点在链表中的位置
*
*   @param   self      优先级列表对象
*   @param   node      待插入的节点
*   @param   out_pos   输出: 插入位置 (若为 NULL 表示插入到尾部)
*   @param   out_after 输出: true 表示插入到 pos 之后, false 表示插入到 pos 之前
*   @return  void
*   @note   遍历链表找到第一个优先级低于 (或等于) node 的节点
*********************************************************************************************************/
static void PriorityList_FindInsertPos(const container_priority_list_t *self,
                                        const container_priority_list_node_t *node,
                                        container_list_node_t **out_pos,
                                        bool *out_after)
{
    container_list_node_t *iter;
    container_priority_list_node_t *iter_priv;
    int cmp_result;

    *out_pos = NULL;
    *out_after = false;

    CONTAINER_LIST_FOR_EACH(&self->list, iter) {
        /* ✅ 直接强转，因为 iter 就是 container_priority_list_node_t 的 node 成员地址 */
        iter_priv = (container_priority_list_node_t *)iter;
        cmp_result = self->compare(node, iter_priv);

        if (cmp_result < 0) {
            *out_pos = iter;
            *out_after = false;
            return;
        }
    }
}

/*********************************************************************************************************
*   将节点按优先级插入列表
*
*   @param   self  优先级列表对象
*   @param   node  待插入的节点
*   @return  void
*   @note   按优先级从高到低排序 (数值越小优先级越高)
*********************************************************************************************************/
static void PriorityList_Insert(container_priority_list_t *self, container_priority_list_node_t *node)
{
    container_list_node_t *pos;
    bool after;

    /* 检查 node 是否已在链表中 (防止重复插入) */
    if (node->node.prev != NULL || node->node.next != NULL) {
        return;
    }

    /* 查找插入位置 */
    PriorityList_FindInsertPos(self, node, &pos, &after);

    /* 执行插入 */
    if (pos == NULL) {
        /* 插入到尾部 */
        self->list.vt->push_back(&self->list, &node->node);
    } else if (after) {
        self->list.vt->insert_after(&self->list, pos, &node->node);
    } else {
        self->list.vt->insert_before(&self->list, pos, &node->node);
    }
}

/*********************************************************************************************************
*   从优先级列表中移除指定节点
*
*   @param   self  优先级列表对象
*   @param   node  待移除的节点
*   @return  void
*   @note   
*********************************************************************************************************/
static void PriorityList_Remove(container_priority_list_t *self, container_priority_list_node_t *node)
{
    self->list.vt->remove(&self->list, &node->node);
}

/*********************************************************************************************************
*   移除并返回最高优先级节点 (列表头部)
*
*   @param   self  优先级列表对象
*   @return  移除的节点指针，若列表为空则返回 NULL
*   @note   
*********************************************************************************************************/
static container_priority_list_node_t *PriorityList_PopFront(container_priority_list_t *self)
{
    container_list_node_t *node;

    node = self->list.vt->pop_front(&self->list);
    if (node == NULL) {
        return NULL;
    }

    return (container_priority_list_node_t *)node;
}

/*********************************************************************************************************
*   移除并返回最低优先级节点 (列表尾部)
*
*   @param   self  优先级列表对象
*   @return  移除的节点指针，若列表为空则返回 NULL
*   @note   
*********************************************************************************************************/
static container_priority_list_node_t *PriorityList_PopBack(container_priority_list_t *self)
{
    container_list_node_t *node;

    node = self->list.vt->pop_back(&self->list);
    if (node == NULL) {
        return NULL;
    }

    return (container_priority_list_node_t *)node->owner;
}

/*********************************************************************************************************
*   获取最高优先级节点 (列表头部)
*
*   @param   self  优先级列表对象
*   @return  节点指针，若列表为空则返回 NULL
*   @note   
*********************************************************************************************************/
static container_priority_list_node_t *PriorityList_Front(const container_priority_list_t *self)
{
    container_list_node_t *node;

    node = self->list.vt->front(&self->list);
    if (node == NULL) {
        return NULL;
    }

    return (container_priority_list_node_t *)node;
}

/*********************************************************************************************************
*   获取最低优先级节点 (列表尾部)
*
*   @param   self  优先级列表对象
*   @return  节点指针，若列表为空则返回 NULL
*   @note   
*********************************************************************************************************/
static container_priority_list_node_t *PriorityList_Back(const container_priority_list_t *self)
{
    container_list_node_t *node;

    node = self->list.vt->back(&self->list);
    if (node == NULL) {
        return NULL;
    }

    return (container_priority_list_node_t *)node->owner;
}

/*********************************************************************************************************
*   判断优先级列表是否为空
*
*   @param   self  优先级列表对象
*   @return  true  - 列表为空
*            false - 列表非空
*   @note   
*********************************************************************************************************/
static bool PriorityList_Empty(const container_priority_list_t *self)
{
    return self->list.vt->empty(&self->list);
}

/*********************************************************************************************************
*   获取优先级列表节点数量
*
*   @param   self  优先级列表对象
*   @return  节点数量
*   @note   
*********************************************************************************************************/
static size_t PriorityList_Size(const container_priority_list_t *self)
{
    return self->list.vt->size(&self->list);
}

/*********************************************************************************************************
*   清空优先级列表 (重置所有节点，但不释放内存)
*
*   @param   self  优先级列表对象
*   @return  void
*   @note   所有节点的 prev/next 会被重置为 NULL
*********************************************************************************************************/
static void PriorityList_Clear(container_priority_list_t *self)
{
    self->list.vt->clear(&self->list);
}

/*********************************************************************************************************
*                                               API
*********************************************************************************************************/
/*********************************************************************************************************
*   初始化优先级列表对象
*
*   @param   self     优先级列表对象
*   @param   compare  优先级比较器 (若为 NULL，使用默认 int 比较)
*   @return  void
*   @note   
*********************************************************************************************************/
void PriorityList_Init(container_priority_list_t *self, container_priority_compare_t compare)
{
    /* 初始化内部链表 */
    List_Init(&self->list);

    /* 设置比较器 */
    self->compare = compare;

    /* 设置虚表 */
    self->vt = &g_container_priority_list_vt;
}

/*********************************************************************************************************
*   设置优先级比较器
*
*   @param   self     优先级列表对象
*   @param   compare  优先级比较器
*   @return  void
*   @note   仅当列表为空时才能修改
*********************************************************************************************************/
void PriorityList_SetComparator(container_priority_list_t *self, container_priority_compare_t compare)
{
    self->compare = compare;
}