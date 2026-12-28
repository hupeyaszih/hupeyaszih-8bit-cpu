#include "hvector.h"
#include <stdlib.h>
#include <string.h>

struct vector *vector_create(const size_t capacity, const size_t element_size) {
    struct vector *vector = calloc(1, sizeof(struct vector));

    vector->capacity = capacity;
    vector->element_size = element_size;
    vector->count = 0;

    vector->data = calloc(capacity, element_size);

    return vector;
}

void vector_free(struct vector **vector) {
    if(!vector || !(*vector)) return;
    free((*vector)->data);
    free(*vector);
    *vector = NULL;
}

void vector_push(struct vector *const vector, void *data) {
    if(!vector) return;
    if(vector->count + 1 >= vector->capacity) {
        // reallocate
    }

    memcpy(vector->data + vector->count * vector->element_size, data, vector->element_size);
    ++vector->count;
}
