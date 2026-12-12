#include <stdio.h>
#include <stdbool.h>

#include "stack.h"
#include "queue.h"
#include "stack_from_queues.h"
#include "queue_from_stacks.h"

int main() {
    printf("=======================================\n");
    printf(" TESTING YOUR CUSTOM C DATA STRUCTURES  \n");
    printf("=======================================\n\n");

    // ----------------------------------------------------
    // 1. TESTING STANDARD ARRAY STACK (LIFO)
    // ----------------------------------------------------
    printf("--- [1] Standard Stack ---\n");
    stack std_stack;
    init_stack(&std_stack);

    push(&std_stack, 10);
    push(&std_stack, 20);
    push(&std_stack, 30);
    printf("Pushed: 10, 20, 30\n");

    printf("Popped (Should be 30): %d\n", pop(&std_stack));
    printf("Popped (Should be 20): %d\n", pop(&std_stack));
    printf("Popped (Should be 10): %d\n\n", pop(&std_stack));


    // ----------------------------------------------------
    // 2. TESTING STANDARD CIRCULAR QUEUE (FIFO)
    // ----------------------------------------------------
    printf("--- [2] Standard Queue ---\n");
    queue std_queue;
    init_queue(&std_queue);

    enqueue(&std_queue, 100);
    enqueue(&std_queue, 200);
    enqueue(&std_queue, 300);
    printf("Enqueued: 100, 200, 300\n");

    printf("Dequeued (Should be 100): %d\n", dequeue(&std_queue));
    printf("Dequeued (Should be 200): %d\n", dequeue(&std_queue));
    printf("Dequeued (Should be 300): %d\n\n", dequeue(&std_queue));


    // ----------------------------------------------------
    // 3. TESTING STACK FROM TWO QUEUES (LIFO behavior)
    // ----------------------------------------------------
    printf("--- [3] Stack From Two Queues ---\n");
    // Instantiate underlying queues and setup wrapper struct
    queue s_q1, s_q2;
    init_queue(&s_q1);
    init_queue(&s_q2);

    stack_from_queues custom_stack;
    custom_stack.active_queue = &s_q1;
    custom_stack.helper_queue = &s_q2;

    push_(&custom_stack, 5);
    push_(&custom_stack, 6);
    push_(&custom_stack, 7);
    printf("Pushed into wrapper: 5, 6, 7\n");

    printf("Popped (Should be 7): %d\n", pop_(&custom_stack));
    printf("Popped (Should be 6): %d\n", pop_(&custom_stack));
    printf("Popped (Should be 5): %d\n\n", pop_(&custom_stack));


    // ----------------------------------------------------
    // 4. TESTING QUEUE FROM TWO STACKS (FIFO behavior)
    // ----------------------------------------------------
    printf("--- [4] Queue From Two Stacks ---\n");
    // Instantiate underlying stacks and setup wrapper struct
    stack q_s1, q_s2;
    init_stack(&q_s1);
    init_stack(&q_s2);

    queue_from_stacks custom_queue;
    custom_queue.input_stack = &q_s1;
    custom_queue.output_stack = &q_s2;

    enqueue_(&custom_queue, 50);
    enqueue_(&custom_queue, 60);
    enqueue_(&custom_queue, 70);
    printf("Enqueued into wrapper: 50, 60, 70\n");

    printf("Dequeued (Should be 50): %d\n", dequeue_(&custom_queue));
    printf("Dequeued (Should be 60): %d\n", dequeue_(&custom_queue));
    printf("Dequeued (Should be 70): %d\n\n", dequeue_(&custom_queue));

    printf("=========================================\n");
    printf("All tests triggered! Check outputs above.\n");
    printf("=========================================\n");

    return 0;
}
