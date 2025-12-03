#include "queue.h"

queue_t* create_queue(int capacity)
{
    queue_t* queue=malloc(sizeof(queue_t));
    queue->array=(void**)malloc(sizeof(void*)*capacity); // Allocate memory for the array
    queue->capacity=capacity;
    queue->size=0; // Set initial values for size, tail, and head to 0
    queue->tail=0;
    queue->head=0;

    return queue;
}

void delete_queue(queue_t *queue)
{
    free(queue->array);
    free(queue);
}

bool push_to_queue(queue_t *queue, void *data)
{
	//printf("%d %d %d %d\n",queue->capacity,queue->size,queue->tail,queue->head);
	
    if (queue->head==queue->capacity) // If head equals capacity, wrap around to the start of the queue (reset it)
    {
        queue->head=0;
    }
    if (queue->capacity>queue->size)
    {
        queue->size++;
    }
    queue->array[queue->head]=data;
	queue->head++;
	/*if (queue->capacity<queue->size) // If queue size is greater than its capacity, double the memory
	{
		queue->capacity+=queue->capacity;
 		queue->array=realloc(queue->array,(sizeof(void*)*queue->capacity));
 		if (!queue->array)
 		{
 			fprintf(stderr,"ERROR: Allocation failed!");
 			exit(-1);
 		}
	}
	if (queue->capacity/3>queue->size) // If capacity is more than 3x greater than size, reduce capacity by 3x
	{
		queue->capacity=queue->capacity/3;
 		queue->array=realloc(queue->array,(sizeof(void*)*queue->capacity));
 		if (!queue->array)
 		{
 			fprintf(stderr,"ERROR: Allocation failed!");
 			exit(-1);
 		}
	}*/
    return 1;
}

void* pop_from_queue(queue_t *queue)
{
	//printf("%d %d %d %d\n",queue->capacity,queue->size,queue->tail,queue->head);
    void* ret=NULL;
    if (queue->size<1)
    {
        return NULL;
    }
    if (queue->tail==queue->capacity)
    {
        queue->tail=0;
    }
    ret=queue->array[queue->tail];
    queue->array[queue->tail]=NULL;
    queue->size--;
    queue->tail++;
    return ret;
}    

void* get_from_queue(queue_t *queue, int idx)
{
    if (idx<0 || idx>=queue->size)
    {
        return NULL;
    }
    if (idx+queue->tail<queue->capacity)
    {
    	return queue->array[idx+queue->tail];
    }
    else
    {
    	return queue->array[idx+queue->tail-queue->capacity];
    }
    
}
int get_queue_size(queue_t *queue)
{
    return queue->size;
}