/*********************************************************************************************************
*
*   @author   Created by Chanlin on 2026/7/6.
*   @version  1.0
*   @update   
*********************************************************************************************************/
/*********************************************************************************************************
*                                              Header File
*********************************************************************************************************/
#include "queue.h"
#include <string.h>

/*********************************************************************************************************
*                                              Private Macro
*********************************************************************************************************/
typedef struct
{
	struct container_queue_t queue;
	uint8_t *buffer;

	uint16_t item_size;
	uint16_t capacity;

	uint16_t head;
	uint16_t tail;

	uint16_t size;
} impl_queue_t;

/*********************************************************************************************************
*                                              Static Declaration and Variable
*********************************************************************************************************/
/* 入队 */
bool _Queue_Push(struct container_queue_t *queue,
				const void *item);

/* 出队 */
bool _Queue_Pop(struct container_queue_t *queue,
			   void *item);

/* 查看队首 */
bool _Queue_Front(struct container_queue_t *queue,
				 void *item);

/* 清空 */
void _Queue_Clear(struct container_queue_t *queue);

/* 是否为空 */
bool _Queue_IsEmpty(const struct container_queue_t *queue);

/* 是否已满 */
bool _Queue_IsFull(const struct container_queue_t *queue);

/* 当前元素数量 */
uint16_t _Queue_Size(const struct container_queue_t *queue);

static container_queue_vt_t s_queue_vt ={
	.push = _Queue_Push,
	.pop = _Queue_Pop,
	.front = _Queue_Front,
	.clear = _Queue_Clear,
	.size = _Queue_Size,
	.empty = _Queue_IsEmpty,
	.full = _Queue_IsFull,
};

/*********************************************************************************************************
*                                              Static Function
*********************************************************************************************************/
bool _Queue_Push(struct container_queue_t *queue,
				const void *item)
{
	impl_queue_t* this = (impl_queue_t*)queue;
	if (_Queue_IsFull(queue))
		return false;

	memcpy(this->buffer +
			   this->tail * this->item_size,
		   item,
		   this->item_size);

	this->tail++;

	if (this->tail >= this->capacity)
		this->tail = 0;

	this->size++;

	return true;
}

bool _Queue_Pop(struct container_queue_t *queue,
			   void *item)
{
	impl_queue_t* this = (impl_queue_t*)queue;
	if (_Queue_IsEmpty(queue))
		return false;

	memcpy(item,
		   this->buffer +
			   this->head * this->item_size,
		   this->item_size);

	this->head++;

	if (this->head >= this->capacity)
		this->head = 0;

	this->size--;

	return true;
}

bool _Queue_Front(struct container_queue_t *queue,
				 void *item)
{
	impl_queue_t* this = (impl_queue_t*)queue;
	if (_Queue_IsEmpty(queue))
		return false;

	memcpy(item,
		   this->buffer +
			   this->head * this->item_size,
		   this->item_size);

	return true;
}

bool _Queue_IsEmpty(const struct container_queue_t *queue)
{
	impl_queue_t* this = (impl_queue_t*)queue;
	return this->size == 0;
}

bool _Queue_IsFull(const struct container_queue_t *queue)
{
	impl_queue_t* this = (impl_queue_t*)queue;
	return this->size == this->capacity;
}

uint16_t _Queue_Size(const struct container_queue_t *queue)
{
	impl_queue_t* this = (impl_queue_t*)queue;
	return this->size;
}

void _Queue_Clear(struct container_queue_t *queue)
{
	impl_queue_t* this = (impl_queue_t*)queue;

	this->head = 0;
	this->tail = 0;
	this->size = 0;
}

/*********************************************************************************************************
*                                              API
*********************************************************************************************************/
/*********************************************************************************************************
*   pull up the pin
*
*   @param   self  the gpio dev
*   @return  void
*   @note   
*********************************************************************************************************/
bool Queue_Init(struct container_queue_t *queue,
				void *buffer,
				uint16_t capacity,
				uint16_t item_size)
{
	impl_queue_t* this = (impl_queue_t*)queue;

	this->buffer = buffer;
	this->capacity = capacity;
	this->item_size = item_size;

	this->head = 0;
	this->tail = 0;
	this->size = 0;

	return true;
}