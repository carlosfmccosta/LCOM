#ifndef QUEUE_H
#define QUEUE_H

#include <stdlib.h>
#include <stdio.h>

/**
 * @brief Structure representing a circular queue.
 */
typedef struct {
    int *buf;  /**< Pointer to array storing queue elements. */
    int in, out; /**< Indices pointed by buf for inserting and removing elements. */
    int size; /**< Size of the queue. */
    int count; /**< Number of elements currently in the queue. */
} queue_t;

/**
 * @brief Creates a new queue.
 * 
 * @param size Initial queue size.
 * @return Pointer to newly allocated queue, or NULL on failure.
 */
queue_t *new_queue(unsigned int size);

/**
 * @brief Deletes a queue and frees its allocated memory.
 * 
 * @param q Pointer to the queue to delete.
 */
void delete_queue(queue_t *q);

/**
 * @brief Enqueues an element into the queue.
 * 
 * @param q Pointer to the queue.
 * @param n Element to enqueue.
 * @return 0 on success, -1 if queue is full or allocation fails.
 */
int put_queue(queue_t *q, int n);

/**
 * @brief Dequeues the first element from the queue.
 * 
 * @param q Pointer to the queue.
 * @param p Pointer to store the dequeued element.
 * @return 0 on success, -1 if queue is empty.
 */
int get_queue(queue_t *q, int *p);

/**
 * @brief Adjusts queue indices to ensure they remain within valid bounds.
 *
 * This function ensures that the `in` and `out` indices remain within 
 * the size limit of the circular queue by applying modular arithmetic.
 *
 * @param q Pointer to the queue structure.
 */
static void adjust_queue(queue_t *q);


/**
 * @brief Resizes the queue dynamically to accommodate more elements.
 *
 * This function doubles the queue size, reallocating memory accordingly.
 * If successful, it moves existing elements and updates metadata.
 *
 * @param q Pointer to the queue structure.
 * @return 0 on success, -1 if memory allocation fails.
 */
static int resize_queue(queue_t *q);

#endif // QUEUE_H
