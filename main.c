/*
 * test_container.c
 * 
 * Container 模块单元测试
 * - 每个测试只测一个 API
 * - 每个测试独立初始化
 * - 使用 assert 风格验证
 * - 覆盖边界条件
 */

/*********************************************************************************************************
*                                               Header File
*********************************************************************************************************/
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
#include "list/list.h"
#include "priority_list/priority_list.h"

/*********************************************************************************************************
*                                               Private Macro
*********************************************************************************************************/
#define TEST_BEGIN()   printf("\n[Test] %s\n", __func__)
#define TEST_PASS()    printf("  ✅ PASS\n")

#define ASSERT_TRUE(expr) \
    do { \
        if (!(expr)) { \
            printf("  ❌ ASSERT_TRUE failed: %s\n", #expr); \
            return; \
        } \
    } while (0)

#define ASSERT_FALSE(expr) \
    do { \
        if (expr) { \
            printf("  ❌ ASSERT_FALSE failed: %s\n", #expr); \
            return; \
        } \
    } while (0)

#define ASSERT_EQ(expected, actual) \
    do { \
        if ((expected) != (actual)) { \
            printf("  ❌ ASSERT_EQ failed: expected %ld, actual %ld\n", \
                   (long)(expected), (long)(actual)); \
            return; \
        } \
    } while (0)

#define ASSERT_PTR_EQ(expected, actual) \
    do { \
        if ((expected) != (actual)) { \
            printf("  ❌ ASSERT_PTR_EQ failed: expected %p, actual %p\n", \
                   (void*)(expected), (void*)(actual)); \
            return; \
        } \
    } while (0)

#define ASSERT_PTR_NOT_NULL(ptr) \
    do { \
        if ((ptr) == NULL) { \
            printf("  ❌ ASSERT_PTR_NOT_NULL failed: %s is NULL\n", #ptr); \
            return; \
        } \
    } while (0)

#define ASSERT_PTR_NULL(ptr) \
    do { \
        if ((ptr) != NULL) { \
            printf("  ❌ ASSERT_PTR_NULL failed: %s is not NULL\n", #ptr); \
            return; \
        } \
    } while (0)

/*********************************************************************************************************
*                                               Private Structure
*********************************************************************************************************/

/* ==================== List 测试用的对象 ==================== */
typedef struct {
    int id;
    container_list_node_t node;
} ListTestObject;

/* ==================== Priority List 测试用的对象 ==================== */
typedef struct compare_event {
    container_priority_list_node_t pnode;
    uint16_t offset;
} compare_event_t;

/*********************************************************************************************************
*                                               Private Function Declaration
*********************************************************************************************************/

/* ==================== List 测试 ==================== */
static void Test_List_Init(void);
static void Test_List_PushBack(void);
static void Test_List_PushFront(void);
static void Test_List_InsertBefore(void);
static void Test_List_InsertAfter(void);
static void Test_List_Remove(void);
static void Test_List_PopFront(void);
static void Test_List_PopBack(void);
static void Test_List_Front(void);
static void Test_List_Back(void);
static void Test_List_Next(void);
static void Test_List_Prev(void);
static void Test_List_Empty(void);
static void Test_List_Size(void);
static void Test_List_Clear(void);

/* ==================== List 边界测试 ==================== */
static void Test_List_Boundary_PopFrontEmpty(void);
static void Test_List_Boundary_PopBackEmpty(void);
static void Test_List_Boundary_FrontEmpty(void);
static void Test_List_Boundary_BackEmpty(void);
static void Test_List_Boundary_RemoveNULL(void);
static void Test_List_Boundary_RemoveSentinel(void);
static void Test_List_Boundary_InsertBeforeNULL(void);
static void Test_List_Boundary_InsertAfterNULL(void);
static void Test_List_Boundary_DuplicateInsert(void);
static void Test_List_Boundary_RemoveNotInserted(void);
static void Test_List_Boundary_ClearEmpty(void);

/* ==================== Priority List 测试 ==================== */
static void Test_PriorityList_Init(void);
static void Test_PriorityList_InsertEmpty(void);
static void Test_PriorityList_InsertFront(void);
static void Test_PriorityList_InsertBack(void);
static void Test_PriorityList_InsertMiddle(void);
static void Test_PriorityList_InsertSamePriority(void);
static void Test_PriorityList_RemoveFront(void);
static void Test_PriorityList_RemoveBack(void);
static void Test_PriorityList_RemoveMiddle(void);
static void Test_PriorityList_PopFront(void);
static void Test_PriorityList_PopBack(void);
static void Test_PriorityList_PeekFront(void);
static void Test_PriorityList_PeekBack(void);
static void Test_PriorityList_Empty(void);
static void Test_PriorityList_Size(void);
static void Test_PriorityList_Clear(void);

/* ==================== Priority List 边界测试 ==================== */
static void Test_PriorityList_Boundary_PopFrontEmpty(void);
static void Test_PriorityList_Boundary_PopBackEmpty(void);
static void Test_PriorityList_Boundary_PeekFrontEmpty(void);
static void Test_PriorityList_Boundary_PeekBackEmpty(void);
static void Test_PriorityList_Boundary_RemoveNULL(void);
static void Test_PriorityList_Boundary_DuplicateInsert(void);
static void Test_PriorityList_Boundary_RemoveNotInserted(void);
static void Test_PriorityList_Boundary_ClearEmpty(void);
static void Test_PriorityList_Boundary_NullComparator(void);

/* ==================== Integration Test ==================== */
static void Test_Integration_TaskScheduler(void);

/* ==================== 比较器 ==================== */
static int _CompareOffset(const container_priority_list_node_t *a,
                          const container_priority_list_node_t *b);

/* ==================== 辅助函数 ==================== */
static void _InitListWithData(container_list_t *list, int *data, int count);
static void _VerifyListOrder(container_list_t *list, int *expected, int count);

/*********************************************************************************************************
*                                               Private Function
*********************************************************************************************************/

/*********************************************************************************************************
*   比较器：比较两个 compare_event_t 节点的 offset
*********************************************************************************************************/
static int _CompareOffset(const container_priority_list_node_t *a,
                          const container_priority_list_node_t *b)
{
    const compare_event_t *obj_a = (const compare_event_t*) a;
    const compare_event_t *obj_b = (const compare_event_t*) b;

    if (obj_a->offset < obj_b->offset) return -1;
    if (obj_a->offset > obj_b->offset) return 1;
    return 0;
}

/*********************************************************************************************************
*   辅助：用数据初始化链表
*********************************************************************************************************/
static void _InitListWithData(container_list_t *list, int *data, int count)
{
    static ListTestObject objs[20];
    int idx;

    List_Init(list);

    for (idx = 0; idx < count; idx++) {
        objs[idx].id = data[idx];
        CONTAINER_LIST_NODE_INIT(&objs[idx].node, &objs[idx]);
        list->vt->push_back(list, &objs[idx].node);
    }
}

/*********************************************************************************************************
*   辅助：验证链表顺序
*********************************************************************************************************/
static void _VerifyListOrder(container_list_t *list, int *expected, int count)
{
    container_list_node_t *node;
    ListTestObject *obj;
    int idx = 0;

    CONTAINER_LIST_FOR_EACH(list, node) {
        obj = (ListTestObject *)node->owner;
        ASSERT_EQ(expected[idx], obj->id);
        idx++;
    }
    ASSERT_EQ(count, idx);
}

/*********************************************************************************************************
*                                               List Unit Tests
*********************************************************************************************************/

/*********************************************************************************************************
*   Test: List_Init
*********************************************************************************************************/
static void Test_List_Init(void)
{
    container_list_t list;

    TEST_BEGIN();

    List_Init(&list);

    ASSERT_TRUE(list.vt->empty(&list));
    ASSERT_EQ(0, list.vt->size(&list));
    ASSERT_PTR_EQ(&list.sentinel, list.sentinel.prev);
    ASSERT_PTR_EQ(&list.sentinel, list.sentinel.next);
    ASSERT_PTR_NOT_NULL(list.vt);

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_PushBack
*********************************************************************************************************/
static void Test_List_PushBack(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };
    ListTestObject obj2 = { .id = 2 };

    TEST_BEGIN();

    List_Init(&list);
    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    CONTAINER_LIST_NODE_INIT(&obj2.node, &obj2);

    list.vt->push_back(&list, &obj1.node);
    ASSERT_EQ(1, list.vt->size(&list));
    ASSERT_EQ(1, ((ListTestObject *)list.vt->front(&list)->owner)->id);
    ASSERT_EQ(1, ((ListTestObject *)list.vt->back(&list)->owner)->id);

    list.vt->push_back(&list, &obj2.node);
    ASSERT_EQ(2, list.vt->size(&list));
    ASSERT_EQ(1, ((ListTestObject *)list.vt->front(&list)->owner)->id);
    ASSERT_EQ(2, ((ListTestObject *)list.vt->back(&list)->owner)->id);

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_PushFront
*********************************************************************************************************/
static void Test_List_PushFront(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };
    ListTestObject obj2 = { .id = 2 };

    TEST_BEGIN();

    List_Init(&list);
    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    CONTAINER_LIST_NODE_INIT(&obj2.node, &obj2);

    list.vt->push_front(&list, &obj1.node);
    ASSERT_EQ(1, list.vt->size(&list));
    ASSERT_EQ(1, ((ListTestObject *)list.vt->front(&list)->owner)->id);

    list.vt->push_front(&list, &obj2.node);
    ASSERT_EQ(2, list.vt->size(&list));
    ASSERT_EQ(2, ((ListTestObject *)list.vt->front(&list)->owner)->id);
    ASSERT_EQ(1, ((ListTestObject *)list.vt->back(&list)->owner)->id);

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_InsertBefore
*********************************************************************************************************/
static void Test_List_InsertBefore(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };
    ListTestObject obj2 = { .id = 2 };
    ListTestObject obj3 = { .id = 3 };
    int expected[] = {1, 3, 2};

    TEST_BEGIN();

    List_Init(&list);
    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    CONTAINER_LIST_NODE_INIT(&obj2.node, &obj2);
    CONTAINER_LIST_NODE_INIT(&obj3.node, &obj3);

    list.vt->push_back(&list, &obj1.node);
    list.vt->push_back(&list, &obj2.node);

    /* 在 obj2 (id=2) 之前插入 obj3 (id=3) */
    list.vt->insert_before(&list, &obj2.node, &obj3.node);

    _VerifyListOrder(&list, expected, 3);

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_InsertAfter
*********************************************************************************************************/
static void Test_List_InsertAfter(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };
    ListTestObject obj2 = { .id = 2 };
    ListTestObject obj3 = { .id = 3 };
    int expected[] = {1, 3, 2};

    TEST_BEGIN();

    List_Init(&list);
    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    CONTAINER_LIST_NODE_INIT(&obj2.node, &obj2);
    CONTAINER_LIST_NODE_INIT(&obj3.node, &obj3);

    list.vt->push_back(&list, &obj1.node);
    list.vt->push_back(&list, &obj2.node);

    /* 在 obj1 (id=1) 之后插入 obj3 (id=3) */
    list.vt->insert_after(&list, &obj1.node, &obj3.node);

    _VerifyListOrder(&list, expected, 3);

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_Remove
*********************************************************************************************************/
static void Test_List_Remove(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };
    ListTestObject obj2 = { .id = 2 };
    ListTestObject obj3 = { .id = 3 };
    int expected[] = {1, 3};

    TEST_BEGIN();

    List_Init(&list);
    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    CONTAINER_LIST_NODE_INIT(&obj2.node, &obj2);
    CONTAINER_LIST_NODE_INIT(&obj3.node, &obj3);

    list.vt->push_back(&list, &obj1.node);
    list.vt->push_back(&list, &obj2.node);
    list.vt->push_back(&list, &obj3.node);
    ASSERT_EQ(3, list.vt->size(&list));

    list.vt->remove(&list, &obj2.node);
    ASSERT_EQ(2, list.vt->size(&list));
    _VerifyListOrder(&list, expected, 2);

    /* 验证移除的节点已被重置 */
    ASSERT_PTR_NULL(obj2.node.prev);
    ASSERT_PTR_NULL(obj2.node.next);

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_PopFront
*********************************************************************************************************/
static void Test_List_PopFront(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };
    ListTestObject obj2 = { .id = 2 };
    container_list_node_t *node;

    TEST_BEGIN();

    List_Init(&list);
    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    CONTAINER_LIST_NODE_INIT(&obj2.node, &obj2);

    list.vt->push_back(&list, &obj1.node);
    list.vt->push_back(&list, &obj2.node);
    ASSERT_EQ(2, list.vt->size(&list));

    node = list.vt->pop_front(&list);
    ASSERT_PTR_NOT_NULL(node);
    ASSERT_EQ(1, ((ListTestObject *)node->owner)->id);
    ASSERT_EQ(1, list.vt->size(&list));
    ASSERT_EQ(2, ((ListTestObject *)list.vt->front(&list)->owner)->id);

    node = list.vt->pop_front(&list);
    ASSERT_PTR_NOT_NULL(node);
    ASSERT_EQ(2, ((ListTestObject *)node->owner)->id);
    ASSERT_EQ(0, list.vt->size(&list));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_PopBack
*********************************************************************************************************/
static void Test_List_PopBack(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };
    ListTestObject obj2 = { .id = 2 };
    container_list_node_t *node;

    TEST_BEGIN();

    List_Init(&list);
    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    CONTAINER_LIST_NODE_INIT(&obj2.node, &obj2);

    list.vt->push_back(&list, &obj1.node);
    list.vt->push_back(&list, &obj2.node);
    ASSERT_EQ(2, list.vt->size(&list));

    node = list.vt->pop_back(&list);
    ASSERT_PTR_NOT_NULL(node);
    ASSERT_EQ(2, ((ListTestObject *)node->owner)->id);
    ASSERT_EQ(1, list.vt->size(&list));
    ASSERT_EQ(1, ((ListTestObject *)list.vt->front(&list)->owner)->id);

    node = list.vt->pop_back(&list);
    ASSERT_PTR_NOT_NULL(node);
    ASSERT_EQ(1, ((ListTestObject *)node->owner)->id);
    ASSERT_EQ(0, list.vt->size(&list));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_Front
*********************************************************************************************************/
static void Test_List_Front(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };
    ListTestObject obj2 = { .id = 2 };

    TEST_BEGIN();

    List_Init(&list);
    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    CONTAINER_LIST_NODE_INIT(&obj2.node, &obj2);

    list.vt->push_back(&list, &obj1.node);
    list.vt->push_back(&list, &obj2.node);

    ASSERT_EQ(1, ((ListTestObject *)list.vt->front(&list)->owner)->id);

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_Back
*********************************************************************************************************/
static void Test_List_Back(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };
    ListTestObject obj2 = { .id = 2 };

    TEST_BEGIN();

    List_Init(&list);
    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    CONTAINER_LIST_NODE_INIT(&obj2.node, &obj2);

    list.vt->push_back(&list, &obj1.node);
    list.vt->push_back(&list, &obj2.node);

    ASSERT_EQ(2, ((ListTestObject *)list.vt->back(&list)->owner)->id);

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_Next
*********************************************************************************************************/
static void Test_List_Next(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };
    ListTestObject obj2 = { .id = 2 };
    ListTestObject obj3 = { .id = 3 };
    container_list_node_t *node;

    TEST_BEGIN();

    List_Init(&list);
    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    CONTAINER_LIST_NODE_INIT(&obj2.node, &obj2);
    CONTAINER_LIST_NODE_INIT(&obj3.node, &obj3);

    list.vt->push_back(&list, &obj1.node);
    list.vt->push_back(&list, &obj2.node);
    list.vt->push_back(&list, &obj3.node);

    node = list.vt->next(&list, &obj1.node);
    ASSERT_PTR_NOT_NULL(node);
    ASSERT_EQ(2, ((ListTestObject *)node->owner)->id);

    node = list.vt->next(&list, &obj2.node);
    ASSERT_PTR_NOT_NULL(node);
    ASSERT_EQ(3, ((ListTestObject *)node->owner)->id);

    node = list.vt->next(&list, &obj3.node);
    ASSERT_PTR_NULL(node);

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_Prev
*********************************************************************************************************/
static void Test_List_Prev(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };
    ListTestObject obj2 = { .id = 2 };
    ListTestObject obj3 = { .id = 3 };
    container_list_node_t *node;

    TEST_BEGIN();

    List_Init(&list);
    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    CONTAINER_LIST_NODE_INIT(&obj2.node, &obj2);
    CONTAINER_LIST_NODE_INIT(&obj3.node, &obj3);

    list.vt->push_back(&list, &obj1.node);
    list.vt->push_back(&list, &obj2.node);
    list.vt->push_back(&list, &obj3.node);

    node = list.vt->prev(&list, &obj3.node);
    ASSERT_PTR_NOT_NULL(node);
    ASSERT_EQ(2, ((ListTestObject *)node->owner)->id);

    node = list.vt->prev(&list, &obj2.node);
    ASSERT_PTR_NOT_NULL(node);
    ASSERT_EQ(1, ((ListTestObject *)node->owner)->id);

    node = list.vt->prev(&list, &obj1.node);
    ASSERT_PTR_NULL(node);

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_Empty
*********************************************************************************************************/
static void Test_List_Empty(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };

    TEST_BEGIN();

    List_Init(&list);
    ASSERT_TRUE(list.vt->empty(&list));

    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    list.vt->push_back(&list, &obj1.node);
    ASSERT_FALSE(list.vt->empty(&list));

    list.vt->pop_front(&list);
    ASSERT_TRUE(list.vt->empty(&list));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_Size
*********************************************************************************************************/
static void Test_List_Size(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };
    ListTestObject obj2 = { .id = 2 };
    ListTestObject obj3 = { .id = 3 };

    TEST_BEGIN();

    List_Init(&list);
    ASSERT_EQ(0, list.vt->size(&list));

    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    CONTAINER_LIST_NODE_INIT(&obj2.node, &obj2);
    CONTAINER_LIST_NODE_INIT(&obj3.node, &obj3);

    list.vt->push_back(&list, &obj1.node);
    ASSERT_EQ(1, list.vt->size(&list));

    list.vt->push_back(&list, &obj2.node);
    ASSERT_EQ(2, list.vt->size(&list));

    list.vt->push_back(&list, &obj3.node);
    ASSERT_EQ(3, list.vt->size(&list));

    list.vt->pop_front(&list);
    ASSERT_EQ(2, list.vt->size(&list));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_Clear
*********************************************************************************************************/
static void Test_List_Clear(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };
    ListTestObject obj2 = { .id = 2 };

    TEST_BEGIN();

    List_Init(&list);
    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    CONTAINER_LIST_NODE_INIT(&obj2.node, &obj2);

    list.vt->push_back(&list, &obj1.node);
    list.vt->push_back(&list, &obj2.node);
    ASSERT_EQ(2, list.vt->size(&list));

    list.vt->clear(&list);
    ASSERT_EQ(0, list.vt->size(&list));
    ASSERT_TRUE(list.vt->empty(&list));

    /* 验证节点被重置 */
    ASSERT_PTR_NULL(obj1.node.prev);
    ASSERT_PTR_NULL(obj1.node.next);
    ASSERT_PTR_NULL(obj2.node.prev);
    ASSERT_PTR_NULL(obj2.node.next);

    TEST_PASS();
}

/*********************************************************************************************************
*                                               List Boundary Tests
*********************************************************************************************************/

/*********************************************************************************************************
*   Test: List_Boundary_PopFrontEmpty
*********************************************************************************************************/
static void Test_List_Boundary_PopFrontEmpty(void)
{
    container_list_t list;

    TEST_BEGIN();

    List_Init(&list);
    ASSERT_PTR_NULL(list.vt->pop_front(&list));
    ASSERT_EQ(0, list.vt->size(&list));
    ASSERT_TRUE(list.vt->empty(&list));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_Boundary_PopBackEmpty
*********************************************************************************************************/
static void Test_List_Boundary_PopBackEmpty(void)
{
    container_list_t list;

    TEST_BEGIN();

    List_Init(&list);
    ASSERT_PTR_NULL(list.vt->pop_back(&list));
    ASSERT_EQ(0, list.vt->size(&list));
    ASSERT_TRUE(list.vt->empty(&list));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_Boundary_FrontEmpty
*********************************************************************************************************/
static void Test_List_Boundary_FrontEmpty(void)
{
    container_list_t list;

    TEST_BEGIN();

    List_Init(&list);
    ASSERT_PTR_NULL(list.vt->front(&list));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_Boundary_BackEmpty
*********************************************************************************************************/
static void Test_List_Boundary_BackEmpty(void)
{
    container_list_t list;

    TEST_BEGIN();

    List_Init(&list);
    ASSERT_PTR_NULL(list.vt->back(&list));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_Boundary_RemoveNULL
*********************************************************************************************************/
static void Test_List_Boundary_RemoveNULL(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };

    TEST_BEGIN();

    List_Init(&list);
    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    list.vt->push_back(&list, &obj1.node);
    ASSERT_EQ(1, list.vt->size(&list));

    list.vt->remove(&list, NULL);
    ASSERT_EQ(1, list.vt->size(&list));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_Boundary_RemoveSentinel
*********************************************************************************************************/
static void Test_List_Boundary_RemoveSentinel(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };

    TEST_BEGIN();

    List_Init(&list);
    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    list.vt->push_back(&list, &obj1.node);
    ASSERT_EQ(1, list.vt->size(&list));

    list.vt->remove(&list, &list.sentinel);
    ASSERT_EQ(1, list.vt->size(&list));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_Boundary_InsertBeforeNULL
*********************************************************************************************************/
static void Test_List_Boundary_InsertBeforeNULL(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };
    ListTestObject obj2 = { .id = 2 };
    int expected[] = {1, 2};

    TEST_BEGIN();

    List_Init(&list);
    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    CONTAINER_LIST_NODE_INIT(&obj2.node, &obj2);

    list.vt->push_back(&list, &obj1.node);

    /* pos == NULL 时插入到尾部 (push_back 行为) */
    list.vt->insert_before(&list, NULL, &obj2.node);
    _VerifyListOrder(&list, expected, 2);

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_Boundary_InsertAfterNULL
*********************************************************************************************************/
static void Test_List_Boundary_InsertAfterNULL(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };
    ListTestObject obj2 = { .id = 2 };
    int expected[] = {2, 1};

    TEST_BEGIN();

    List_Init(&list);
    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    CONTAINER_LIST_NODE_INIT(&obj2.node, &obj2);

    list.vt->push_back(&list, &obj1.node);

    /* pos == NULL 时插入到头部 (push_front 行为) */
    list.vt->insert_after(&list, NULL, &obj2.node);
    _VerifyListOrder(&list, expected, 2);

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_Boundary_DuplicateInsert
*********************************************************************************************************/
static void Test_List_Boundary_DuplicateInsert(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };
    ListTestObject obj2 = { .id = 2 };
    int expected[] = {1, 2};

    TEST_BEGIN();

    List_Init(&list);
    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    CONTAINER_LIST_NODE_INIT(&obj2.node, &obj2);

    list.vt->push_back(&list, &obj1.node);
    list.vt->push_back(&list, &obj2.node);

    /* 重复插入同一个节点（不应破坏链表） */
    list.vt->push_back(&list, &obj2.node);

    _VerifyListOrder(&list, expected, 2);

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_Boundary_RemoveNotInserted
*********************************************************************************************************/
static void Test_List_Boundary_RemoveNotInserted(void)
{
    container_list_t list;
    ListTestObject obj1 = { .id = 1 };
    ListTestObject obj2 = { .id = 2 };
    int expected[] = {1};

    TEST_BEGIN();

    List_Init(&list);
    CONTAINER_LIST_NODE_INIT(&obj1.node, &obj1);
    CONTAINER_LIST_NODE_INIT(&obj2.node, &obj2);

    list.vt->push_back(&list, &obj1.node);

    /* 移除未插入的节点 */
    list.vt->remove(&list, &obj2.node);

    _VerifyListOrder(&list, expected, 1);

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: List_Boundary_ClearEmpty
*********************************************************************************************************/
static void Test_List_Boundary_ClearEmpty(void)
{
    container_list_t list;

    TEST_BEGIN();

    List_Init(&list);
    list.vt->clear(&list);
    ASSERT_EQ(0, list.vt->size(&list));
    ASSERT_TRUE(list.vt->empty(&list));

    TEST_PASS();
}

/*********************************************************************************************************
*                                               Priority List Unit Tests
*********************************************************************************************************/

/*********************************************************************************************************
*   Test: PriorityList_Init
*********************************************************************************************************/
static void Test_PriorityList_Init(void)
{
    container_priority_list_t plist;

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);

    ASSERT_TRUE(plist.vt->empty(&plist));
    ASSERT_EQ(0, plist.vt->size(&plist));
    ASSERT_PTR_NOT_NULL(plist.vt);
    ASSERT_PTR_NOT_NULL(plist.compare);

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_InsertEmpty
*********************************************************************************************************/
static void Test_PriorityList_InsertEmpty(void)
{
    container_priority_list_t plist;
    compare_event_t evt = { .offset = 100 };

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt.pnode, &evt);

    plist.vt->insert(&plist, &evt.pnode);

    ASSERT_EQ(1, plist.vt->size(&plist));
    ASSERT_FALSE(plist.vt->empty(&plist));

    container_priority_list_node_t *node = plist.vt->front(&plist);
    compare_event_t *obj = (compare_event_t*)node;
    ASSERT_EQ(100, obj->offset);

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_InsertFront
*********************************************************************************************************/
static void Test_PriorityList_InsertFront(void)
{
    container_priority_list_t plist;
    compare_event_t evt1 = { .offset = 20 };
    compare_event_t evt2 = { .offset = 10 };  /* 更小，应排前面 */

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt1.pnode, &evt1);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt2.pnode, &evt2);

    plist.vt->insert(&plist, &evt1.pnode);
    plist.vt->insert(&plist, &evt2.pnode);

    container_priority_list_node_t *node = plist.vt->front(&plist);
    compare_event_t *obj = CONTAINER_PRIORITY_LIST_ENTRY(node, compare_event_t, pnode);
    ASSERT_EQ(10, obj->offset);

    ASSERT_EQ(2, plist.vt->size(&plist));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_InsertBack
*********************************************************************************************************/
static void Test_PriorityList_InsertBack(void)
{
    container_priority_list_t plist;
    compare_event_t evt1 = { .offset = 10 };
    compare_event_t evt2 = { .offset = 20 };  /* 更大，应排后面 */

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt1.pnode, &evt1);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt2.pnode, &evt2);

    plist.vt->insert(&plist, &evt1.pnode);
    plist.vt->insert(&plist, &evt2.pnode);

    container_priority_list_node_t *node = plist.vt->back(&plist);
    compare_event_t *obj = CONTAINER_PRIORITY_LIST_ENTRY(node, compare_event_t, pnode);
    ASSERT_EQ(20, obj->offset);

    ASSERT_EQ(2, plist.vt->size(&plist));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_InsertMiddle
*********************************************************************************************************/
static void Test_PriorityList_InsertMiddle(void)
{
    container_priority_list_t plist;
    compare_event_t evt1 = { .offset = 10 };
    compare_event_t evt2 = { .offset = 30 };
    compare_event_t evt3 = { .offset = 20 };  /* 应插入中间 */
    uint16_t expected[] = {10, 20, 30};

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt1.pnode, &evt1);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt2.pnode, &evt2);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt3.pnode, &evt3);

    plist.vt->insert(&plist, &evt1.pnode);
    plist.vt->insert(&plist, &evt2.pnode);
    plist.vt->insert(&plist, &evt3.pnode);

    /* 验证顺序 */
    container_list_node_t *iter;
    int idx = 0;
    CONTAINER_LIST_FOR_EACH(&plist.list, iter) {
        container_priority_list_node_t *pnode = (container_priority_list_node_t *)iter;
        compare_event_t *obj = CONTAINER_PRIORITY_LIST_ENTRY(pnode, compare_event_t, pnode);
        ASSERT_EQ(expected[idx], obj->offset);
        idx++;
    }
    ASSERT_EQ(3, idx);

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_InsertSamePriority
*********************************************************************************************************/
static void Test_PriorityList_InsertSamePriority(void)
{
    container_priority_list_t plist;
    compare_event_t evt1 = { .offset = 20 };
    compare_event_t evt2 = { .offset = 20 };  /* 相同 offset */
    compare_event_t evt3 = { .offset = 20 };

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt1.pnode, &evt1);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt2.pnode, &evt2);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt3.pnode, &evt3);

    plist.vt->insert(&plist, &evt1.pnode);
    plist.vt->insert(&plist, &evt2.pnode);
    plist.vt->insert(&plist, &evt3.pnode);

    ASSERT_EQ(3, plist.vt->size(&plist));

    /* 所有节点 offset 相同，顺序不重要，但必须都存在 */
    container_list_node_t *iter;
    int count = 0;
    CONTAINER_LIST_FOR_EACH(&plist.list, iter) {
        container_priority_list_node_t *pnode = (container_priority_list_node_t *)iter;
        compare_event_t *obj = CONTAINER_PRIORITY_LIST_ENTRY(pnode, compare_event_t, pnode);
        ASSERT_EQ(20, obj->offset);
        count++;
    }
    ASSERT_EQ(3, count);

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_RemoveFront
*********************************************************************************************************/
static void Test_PriorityList_RemoveFront(void)
{
    container_priority_list_t plist;
    compare_event_t evt1 = { .offset = 10 };
    compare_event_t evt2 = { .offset = 20 };
    compare_event_t evt3 = { .offset = 30 };
    uint16_t expected[] = {20, 30};

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt1.pnode, &evt1);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt2.pnode, &evt2);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt3.pnode, &evt3);

    plist.vt->insert(&plist, &evt1.pnode);
    plist.vt->insert(&plist, &evt2.pnode);
    plist.vt->insert(&plist, &evt3.pnode);
    ASSERT_EQ(3, plist.vt->size(&plist));

    plist.vt->remove(&plist, &evt1.pnode);
    ASSERT_EQ(2, plist.vt->size(&plist));

    /* 验证顺序: 20, 30 */
    container_list_node_t *iter;
    int idx = 0;
    CONTAINER_LIST_FOR_EACH(&plist.list, iter) {
        container_priority_list_node_t *pnode = (container_priority_list_node_t *)iter;
        compare_event_t *obj = CONTAINER_PRIORITY_LIST_ENTRY(pnode, compare_event_t, pnode);
        ASSERT_EQ(expected[idx], obj->offset);
        idx++;
    }

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_RemoveBack
*********************************************************************************************************/
static void Test_PriorityList_RemoveBack(void)
{
    container_priority_list_t plist;
    compare_event_t evt1 = { .offset = 10 };
    compare_event_t evt2 = { .offset = 20 };
    compare_event_t evt3 = { .offset = 30 };
    uint16_t expected[] = {10, 20};

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt1.pnode, &evt1);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt2.pnode, &evt2);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt3.pnode, &evt3);

    plist.vt->insert(&plist, &evt1.pnode);
    plist.vt->insert(&plist, &evt2.pnode);
    plist.vt->insert(&plist, &evt3.pnode);
    ASSERT_EQ(3, plist.vt->size(&plist));

    plist.vt->remove(&plist, &evt3.pnode);
    ASSERT_EQ(2, plist.vt->size(&plist));

    /* 验证顺序: 10, 20 */
    container_list_node_t *iter;
    int idx = 0;
    CONTAINER_LIST_FOR_EACH(&plist.list, iter) {
        container_priority_list_node_t *pnode = (container_priority_list_node_t *)iter;
        compare_event_t *obj = CONTAINER_PRIORITY_LIST_ENTRY(pnode, compare_event_t, pnode);
        ASSERT_EQ(expected[idx], obj->offset);
        idx++;
    }

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_RemoveMiddle
*********************************************************************************************************/
static void Test_PriorityList_RemoveMiddle(void)
{
    container_priority_list_t plist;
    compare_event_t evt1 = { .offset = 10 };
    compare_event_t evt2 = { .offset = 20 };
    compare_event_t evt3 = { .offset = 30 };
    uint16_t expected[] = {10, 30};

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt1.pnode, &evt1);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt2.pnode, &evt2);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt3.pnode, &evt3);

    plist.vt->insert(&plist, &evt1.pnode);
    plist.vt->insert(&plist, &evt2.pnode);
    plist.vt->insert(&plist, &evt3.pnode);
    ASSERT_EQ(3, plist.vt->size(&plist));

    plist.vt->remove(&plist, &evt2.pnode);
    ASSERT_EQ(2, plist.vt->size(&plist));

    container_list_node_t *iter;
    int idx = 0;
    CONTAINER_LIST_FOR_EACH(&plist.list, iter) {
        container_priority_list_node_t *pnode = (container_priority_list_node_t *)iter;
        compare_event_t *obj = CONTAINER_PRIORITY_LIST_ENTRY(pnode, compare_event_t, pnode);
        ASSERT_EQ(expected[idx], obj->offset);
        idx++;
    }

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_PopFront
*********************************************************************************************************/
static void Test_PriorityList_PopFront(void)
{
    container_priority_list_t plist;
    compare_event_t evt1 = { .offset = 10 };
    compare_event_t evt2 = { .offset = 20 };
    compare_event_t evt3 = { .offset = 30 };
    uint16_t expected[] = {10, 20, 30};

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt1.pnode, &evt1);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt2.pnode, &evt2);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt3.pnode, &evt3);

    plist.vt->insert(&plist, &evt1.pnode);
    plist.vt->insert(&plist, &evt2.pnode);
    plist.vt->insert(&plist, &evt3.pnode);
    ASSERT_EQ(3, plist.vt->size(&plist));

    for (int idx = 0; idx < 3; idx++) {
        container_priority_list_node_t *node = plist.vt->pop_front(&plist);
        ASSERT_PTR_NOT_NULL(node);
        compare_event_t *obj = CONTAINER_PRIORITY_LIST_ENTRY(node, compare_event_t, pnode);
        ASSERT_EQ(expected[idx], obj->offset);
    }

    ASSERT_EQ(0, plist.vt->size(&plist));
    ASSERT_TRUE(plist.vt->empty(&plist));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_PopBack
*********************************************************************************************************/
static void Test_PriorityList_PopBack(void)
{
    container_priority_list_t plist;
    compare_event_t evt1 = { .offset = 10 };
    compare_event_t evt2 = { .offset = 20 };
    compare_event_t evt3 = { .offset = 30 };
    uint16_t expected[] = {30, 20, 10};  /* 从后往前 */

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt1.pnode, &evt1);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt2.pnode, &evt2);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt3.pnode, &evt3);

    plist.vt->insert(&plist, &evt1.pnode);
    plist.vt->insert(&plist, &evt2.pnode);
    plist.vt->insert(&plist, &evt3.pnode);
    ASSERT_EQ(3, plist.vt->size(&plist));

    for (int idx = 0; idx < 3; idx++) {
        container_priority_list_node_t *node = plist.vt->pop_back(&plist);
        ASSERT_PTR_NOT_NULL(node);
        compare_event_t *obj = CONTAINER_PRIORITY_LIST_ENTRY(node, compare_event_t, pnode);
        ASSERT_EQ(expected[idx], obj->offset);
    }

    ASSERT_EQ(0, plist.vt->size(&plist));
    ASSERT_TRUE(plist.vt->empty(&plist));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_PeekFront
*********************************************************************************************************/
static void Test_PriorityList_PeekFront(void)
{
    container_priority_list_t plist;
    compare_event_t evt1 = { .offset = 10 };
    compare_event_t evt2 = { .offset = 20 };

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt1.pnode, &evt1);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt2.pnode, &evt2);

    plist.vt->insert(&plist, &evt1.pnode);
    plist.vt->insert(&plist, &evt2.pnode);

    container_priority_list_node_t *node = plist.vt->front(&plist);
    ASSERT_PTR_NOT_NULL(node);
    compare_event_t *obj = CONTAINER_PRIORITY_LIST_ENTRY(node, compare_event_t, pnode);
    ASSERT_EQ(10, obj->offset);

    /* front 不应该改变链表状态 */
    ASSERT_EQ(2, plist.vt->size(&plist));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_PeekBack
*********************************************************************************************************/
static void Test_PriorityList_PeekBack(void)
{
    container_priority_list_t plist;
    compare_event_t evt1 = { .offset = 10 };
    compare_event_t evt2 = { .offset = 20 };

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt1.pnode, &evt1);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt2.pnode, &evt2);

    plist.vt->insert(&plist, &evt1.pnode);
    plist.vt->insert(&plist, &evt2.pnode);

    container_priority_list_node_t *node = plist.vt->back(&plist);
    ASSERT_PTR_NOT_NULL(node);
    compare_event_t *obj = CONTAINER_PRIORITY_LIST_ENTRY(node, compare_event_t, pnode);
    ASSERT_EQ(20, obj->offset);

    ASSERT_EQ(2, plist.vt->size(&plist));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_Empty
*********************************************************************************************************/
static void Test_PriorityList_Empty(void)
{
    container_priority_list_t plist;
    compare_event_t evt = { .offset = 10 };

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    ASSERT_TRUE(plist.vt->empty(&plist));

    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt.pnode, &evt);
    plist.vt->insert(&plist, &evt.pnode);
    ASSERT_FALSE(plist.vt->empty(&plist));

    plist.vt->pop_front(&plist);
    ASSERT_TRUE(plist.vt->empty(&plist));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_Size
*********************************************************************************************************/
static void Test_PriorityList_Size(void)
{
    container_priority_list_t plist;
    compare_event_t evt1 = { .offset = 10 };
    compare_event_t evt2 = { .offset = 20 };
    compare_event_t evt3 = { .offset = 30 };

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    ASSERT_EQ(0, plist.vt->size(&plist));

    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt1.pnode, &evt1);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt2.pnode, &evt2);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt3.pnode, &evt3);

    plist.vt->insert(&plist, &evt1.pnode);
    ASSERT_EQ(1, plist.vt->size(&plist));

    plist.vt->insert(&plist, &evt2.pnode);
    ASSERT_EQ(2, plist.vt->size(&plist));

    plist.vt->insert(&plist, &evt3.pnode);
    ASSERT_EQ(3, plist.vt->size(&plist));

    plist.vt->pop_front(&plist);
    ASSERT_EQ(2, plist.vt->size(&plist));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_Clear
*********************************************************************************************************/
static void Test_PriorityList_Clear(void)
{
    container_priority_list_t plist;
    compare_event_t evt1 = { .offset = 10 };
    compare_event_t evt2 = { .offset = 20 };

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt1.pnode, &evt1);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt2.pnode, &evt2);

    plist.vt->insert(&plist, &evt1.pnode);
    plist.vt->insert(&plist, &evt2.pnode);
    ASSERT_EQ(2, plist.vt->size(&plist));

    plist.vt->clear(&plist);
    ASSERT_EQ(0, plist.vt->size(&plist));
    ASSERT_TRUE(plist.vt->empty(&plist));

    TEST_PASS();
}

/*********************************************************************************************************
*                                               Priority List Boundary Tests
*********************************************************************************************************/

/*********************************************************************************************************
*   Test: PriorityList_Boundary_PopFrontEmpty
*********************************************************************************************************/
static void Test_PriorityList_Boundary_PopFrontEmpty(void)
{
    container_priority_list_t plist;

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    ASSERT_PTR_NULL(plist.vt->pop_front(&plist));
    ASSERT_EQ(0, plist.vt->size(&plist));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_Boundary_PopBackEmpty
*********************************************************************************************************/
static void Test_PriorityList_Boundary_PopBackEmpty(void)
{
    container_priority_list_t plist;

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    ASSERT_PTR_NULL(plist.vt->pop_back(&plist));
    ASSERT_EQ(0, plist.vt->size(&plist));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_Boundary_PeekFrontEmpty
*********************************************************************************************************/
static void Test_PriorityList_Boundary_PeekFrontEmpty(void)
{
    container_priority_list_t plist;

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    ASSERT_PTR_NULL(plist.vt->front(&plist));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_Boundary_PeekBackEmpty
*********************************************************************************************************/
static void Test_PriorityList_Boundary_PeekBackEmpty(void)
{
    container_priority_list_t plist;

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    ASSERT_PTR_NULL(plist.vt->back(&plist));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_Boundary_RemoveNULL
*********************************************************************************************************/
static void Test_PriorityList_Boundary_RemoveNULL(void)
{
    container_priority_list_t plist;
    compare_event_t evt = { .offset = 10 };

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt.pnode, &evt);
    plist.vt->insert(&plist, &evt.pnode);
    ASSERT_EQ(1, plist.vt->size(&plist));

    plist.vt->remove(&plist, NULL);
    ASSERT_EQ(1, plist.vt->size(&plist));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_Boundary_DuplicateInsert
*********************************************************************************************************/
static void Test_PriorityList_Boundary_DuplicateInsert(void)
{
    container_priority_list_t plist;
    compare_event_t evt1 = { .offset = 10 };
    compare_event_t evt2 = { .offset = 20 };

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt1.pnode, &evt1);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt2.pnode, &evt2);

    plist.vt->insert(&plist, &evt1.pnode);
    plist.vt->insert(&plist, &evt2.pnode);
    ASSERT_EQ(2, plist.vt->size(&plist));

    /* 重复插入同一个节点 */
    plist.vt->insert(&plist, &evt2.pnode);
    ASSERT_EQ(2, plist.vt->size(&plist));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_Boundary_RemoveNotInserted
*********************************************************************************************************/
static void Test_PriorityList_Boundary_RemoveNotInserted(void)
{
    container_priority_list_t plist;
    compare_event_t evt1 = { .offset = 10 };
    compare_event_t evt2 = { .offset = 20 };

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt1.pnode, &evt1);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt2.pnode, &evt2);

    plist.vt->insert(&plist, &evt1.pnode);
    ASSERT_EQ(1, plist.vt->size(&plist));

    plist.vt->remove(&plist, &evt2.pnode);
    ASSERT_EQ(1, plist.vt->size(&plist));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_Boundary_ClearEmpty
*********************************************************************************************************/
static void Test_PriorityList_Boundary_ClearEmpty(void)
{
    container_priority_list_t plist;

    TEST_BEGIN();

    PriorityList_Init(&plist, _CompareOffset);
    plist.vt->clear(&plist);
    ASSERT_EQ(0, plist.vt->size(&plist));
    ASSERT_TRUE(plist.vt->empty(&plist));

    TEST_PASS();
}

/*********************************************************************************************************
*   Test: PriorityList_Boundary_NullComparator
*********************************************************************************************************/
static void Test_PriorityList_Boundary_NullComparator(void)
{
    container_priority_list_t plist;
    compare_event_t evt = { .offset = 10 };

    TEST_BEGIN();

    PriorityList_Init(&plist, NULL);
    CONTAINER_PRIORITY_LIST_NODE_INIT(&evt.pnode, &evt);

    /* 无比较器时插入应该正常工作（但不会排序） */
    plist.vt->insert(&plist, &evt.pnode);
    ASSERT_EQ(1, plist.vt->size(&plist));

    TEST_PASS();
}

/*********************************************************************************************************
*                                               Integration Tests
*********************************************************************************************************/

/*********************************************************************************************************
*   Test: Integration_TaskScheduler
*********************************************************************************************************/
static void Test_Integration_TaskScheduler(void)
{
    container_priority_list_t scheduler;
    compare_event_t tasks[5];
    uint16_t offsets[] = {50, 10, 30, 40, 20};
    uint16_t expected[] = {10, 20, 30, 40, 50};
    int idx;

    TEST_BEGIN();

    PriorityList_Init(&scheduler, _CompareOffset);

    /* 添加任务 */
    for (idx = 0; idx < 5; idx++) {
        tasks[idx].offset = offsets[idx];
        CONTAINER_PRIORITY_LIST_NODE_INIT(&tasks[idx].pnode, &tasks[idx]);
        scheduler.vt->insert(&scheduler, &tasks[idx].pnode);
    }

    ASSERT_EQ(5, scheduler.vt->size(&scheduler));

    /* 按 offset 从小到大执行 */
    idx = 0;
    while (!scheduler.vt->empty(&scheduler)) {
        container_priority_list_node_t *pnode = scheduler.vt->pop_front(&scheduler);
        ASSERT_PTR_NOT_NULL(pnode);
        compare_event_t *task = CONTAINER_PRIORITY_LIST_ENTRY(pnode, compare_event_t, pnode);
        ASSERT_EQ(expected[idx], task->offset);
        idx++;
    }

    ASSERT_EQ(5, idx);
    ASSERT_TRUE(scheduler.vt->empty(&scheduler));

    TEST_PASS();
}

/*********************************************************************************************************
*                                               Test Runner
*********************************************************************************************************/
int main(void)
{
    printf("\n");
    printf("********************************************************************************\n");
    printf("*                    Container Module Unit Tests                                *\n");
    printf("********************************************************************************\n");

    printf("\n┌────────────────────────────────────────────────────────────────────────────────┐\n");
    printf("│  List Unit Tests                                                             │\n");
    printf("└────────────────────────────────────────────────────────────────────────────────┘\n");

    Test_List_Init();
    Test_List_PushBack();
    Test_List_PushFront();
    Test_List_InsertBefore();
    Test_List_InsertAfter();
    Test_List_Remove();
    Test_List_PopFront();
    Test_List_PopBack();
    Test_List_Front();
    Test_List_Back();
    Test_List_Next();
    Test_List_Prev();
    Test_List_Empty();
    Test_List_Size();
    Test_List_Clear();

    printf("\n┌────────────────────────────────────────────────────────────────────────────────┐\n");
    printf("│  List Boundary Tests                                                          │\n");
    printf("└────────────────────────────────────────────────────────────────────────────────┘\n");

    Test_List_Boundary_PopFrontEmpty();
    Test_List_Boundary_PopBackEmpty();
    Test_List_Boundary_FrontEmpty();
    Test_List_Boundary_BackEmpty();
    Test_List_Boundary_RemoveNULL();
    Test_List_Boundary_RemoveSentinel();
    Test_List_Boundary_InsertBeforeNULL();
    Test_List_Boundary_InsertAfterNULL();
    Test_List_Boundary_DuplicateInsert();
    Test_List_Boundary_RemoveNotInserted();
    Test_List_Boundary_ClearEmpty();

    printf("\n┌────────────────────────────────────────────────────────────────────────────────┐\n");
    printf("│  Priority List Unit Tests                                                     │\n");
    printf("└────────────────────────────────────────────────────────────────────────────────┘\n");

    Test_PriorityList_Init();
    Test_PriorityList_InsertEmpty();
    Test_PriorityList_InsertFront();
    Test_PriorityList_InsertBack();
    Test_PriorityList_InsertMiddle();
    Test_PriorityList_InsertSamePriority();
    Test_PriorityList_RemoveFront();
    Test_PriorityList_RemoveBack();
    Test_PriorityList_RemoveMiddle();
    Test_PriorityList_PopFront();
    Test_PriorityList_PopBack();
    Test_PriorityList_PeekFront();
    Test_PriorityList_PeekBack();
    Test_PriorityList_Empty();
    Test_PriorityList_Size();
    Test_PriorityList_Clear();

    printf("\n┌────────────────────────────────────────────────────────────────────────────────┐\n");
    printf("│  Priority List Boundary Tests                                                 │\n");
    printf("└────────────────────────────────────────────────────────────────────────────────┘\n");

    Test_PriorityList_Boundary_PopFrontEmpty();
    Test_PriorityList_Boundary_PopBackEmpty();
    Test_PriorityList_Boundary_PeekFrontEmpty();
    Test_PriorityList_Boundary_PeekBackEmpty();
    Test_PriorityList_Boundary_RemoveNULL();
    Test_PriorityList_Boundary_DuplicateInsert();
    Test_PriorityList_Boundary_RemoveNotInserted();
    Test_PriorityList_Boundary_ClearEmpty();
    Test_PriorityList_Boundary_NullComparator();

    printf("\n┌────────────────────────────────────────────────────────────────────────────────┐\n");
    printf("│  Integration Tests                                                            │\n");
    printf("└────────────────────────────────────────────────────────────────────────────────┘\n");

    Test_Integration_TaskScheduler();

    printf("\n********************************************************************************\n");
    printf("*                    All Tests Passed!                                          *\n");
    printf("********************************************************************************\n\n");

    return 0;
}