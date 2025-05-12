#include "queue.h"

struct queue {
    int *buf;  /**< Pointer to array storing queue elements. */
    int in, out; /**< Indices pointed by buf for inserting and removing elements. */
    int size; /**< Size of the queue. */
    int count; /**< Number of elements currently in the queue. */
};

queue_t *new_queue(unsigned int size) {
  queue_t *q = (queue_t *)malloc(sizeof(queue_t));
  if( q == NULL ) {
    return NULL;
  }

  //Queue cannot have a size minor than 1
  q->size = size ? size : 1;

  q->buf = (int *)malloc(sizeof(int) * size);
  if (q->buf == NULL) {
    free(q);
    return NULL;
  }

  //Initialize queue
  q->in = 0;
  q->out = 0;
  q->count = 0;
    
  return q;
}

void delete_queue(queue_t *q) {
  if (q != NULL) {
    if (q->buf == NULL) {
      free(q->buf);
      q->buf = NULL;
    }
    free(q);
    q = NULL;
  }
}

int put_queue(queue_t *q, int n) {
  //Check if queue is full
  if (q->count >= q->size) {
    if(resize_queue(q)) {
      return -1;
    }
  }

  //Update queue
  q->buf[q->in++] = n;
  q->count++;
  adjust_queue(q);

  return 0;
}

int get_queue(queue_t *q, int *p) {
  if( q->count != 0 ) {
    *p = q->buf[q->out++];
    q->count--;
    adjust_queue(q);
    return 0;
  }
  return -1;
}

static void adjust_queue(queue_t *q) {
  q->in %= q->size;
  q->out %= q->size;
}

static int resize_queue(queue_t *q) {
  //Get more space for queue
  int *p = (int *)realloc(q->buf, 2*(q->size)*sizeof(int));
  if( p == NULL ) {
    return -1;
  }

  //Move existing elements
  q->buf = p;
  for( int i = 0; i < q->in; i++) {
    q->buf[q->size + i] = q->buf[i];
  }

  //Adjust queue data
  q->in += q->size;
  q->size *= 2;
  return 0;
}
