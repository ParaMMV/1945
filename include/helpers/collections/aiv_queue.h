#ifndef AIV_QUEUE_H
#define AIV_QUEUE_H

#include "helpers/collections/aiv_list.h"
#include <stdbool.h>

typedef aiv_list_t aiv_queue_t;

void aiv_queue_init(aiv_queue_t *queue);
void aiv_queue_enqueue(aiv_queue_t *queue, void *item);
void *aiv_queue_dequeue(aiv_queue_t *queue);
bool aiv_queue_is_empty(aiv_queue_t *queue);
void aiv_queue_destroy(aiv_queue_t *queue);

#endif