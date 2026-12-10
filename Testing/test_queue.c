#define CLOVE_SUITE_NAME QueueTests
#include "helpers/Testing/clove-unit.h"
#include "helpers/collections/aiv_queue.h"

CLOVE_TEST(RemovingTailUpdatesTail)
{
    aiv_list_t l; aiv_list_init(&l);
    int a = 1, b = 2;
    aiv_list_add(&l, &a);
    aiv_list_add(&l, &b);

    aiv_list_remove_after(&l, l.head);               // remove b, the tail
    aiv_list_add(&l, &b);                            // would corrupt the list if tail were stale

    CLOVE_PTR_EQ(&b, l.tail->data);
    aiv_list_destroy(&l);
}