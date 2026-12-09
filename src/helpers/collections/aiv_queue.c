#include "helpers/collections/aiv_queue.h"
#include <stdlib.h>

void aiv_queue_init(aiv_queue_t *queue)
{
    aiv_list_init(queue);
}

void aiv_queue_enqueue(aiv_queue_t *queue, void *item)
{
    aiv_list_add(queue, item);
}

void *aiv_queue_dequeue(aiv_queue_t *queue)
{
    if (aiv_queue_is_empty(queue))
    {
        return NULL;
    }

    aiv_list_node_t *node = queue->head;
    void *data = node->data;

    queue->head = node->next;

    if (queue->head == NULL)
    {
        queue->tail = NULL;
    }

    free(node);

    return data;
}

bool aiv_queue_is_empty(aiv_queue_t *queue)
{
    return aiv_list_is_empty(queue);
}

void aiv_queue_destroy(aiv_queue_t *queue)
{
    aiv_list_destroy(queue);
}