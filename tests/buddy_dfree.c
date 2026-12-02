#include "badrtos_split.h"
#include "runner.h"

#if defined(BAD_RTOS_USE_KHEAP) && defined(BAD_RTOS_KHEAP_DFREE_TRAP)

#define TASK1_PRIORITY 1

static volatile u32 fault_count;

static void usagefault_func()
{
    fault_count++;
}

static void task1(void *unused)
{
    (void) unused;
    u8 *allocated = kernel_alloc(64);
    
    BAD_ASSERT(allocated, "Failed to allocate for some reason");
    
    kernel_free(allocated,64);
    
    BAD_ASSERT(!fault_count, "Failed to free for some reason");
    
    kernel_free(allocated,64);
    
    BAD_ASSERT(fault_count == 1, "Successfully double freed");
    
    task_finish();
}

TASK_DESCR(task1_descr,1,task1,TASK1_PRIORITY);

BAD_ITER_SECTION_MEMBER(tests, bad_test_case_t, buddy_dfree_test) = {
    .task1_descr = &task1_descr,
    .usagefault_func = usagefault_func,
    .num_testcases = 3,
    .test_name = "Buddy Double free"
};

#endif