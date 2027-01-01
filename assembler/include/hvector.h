#ifndef H_VECTOR_H
#define H_VECTOR_H

#include <stddef.h>
struct vector {
    void *data;
    size_t count, capacity, element_size;
};

struct vector *vector_create(const size_t capacity, const size_t element_size);
void vector_free(struct vector **vector);

void vector_push(struct vector *const vector, void *data);
void *vector_get(const struct vector *const vector, size_t id);

#endif
