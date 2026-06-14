#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct 
{
    void *buff;
    size_t size;
}Element;

typedef struct {
    Element *buffer;       // Pointer to the dynamic array block on the heap
    size_t size;       // Number of elements currently inside the vector
    size_t capacity;   // Maximum elements allocated before needing a resize
} Vector;

// Initializes the data structure with a starting capacity
Vector* vector_create(size_t initial_capacity) {
    if (initial_capacity == 0) return NULL;

    Vector *vec = (Vector*)malloc(sizeof(Vector));
    if (!vec) return NULL;

    vec->buffer = (Element*)malloc(initial_capacity * sizeof(Element));
    if (!vec->buffer) {
        free(vec);
        return NULL;
    }

    vec->size = 0;
    vec->capacity = initial_capacity;
    return vec;
}


Element* vector_get(Vector *vec, int index) {
    return &vec->buffer[index];
}

bool vector_push_front(Vector *vec, void *value, size_t size) {
    if (!vec) return false;

    if (vec->size >= vec->capacity) {
        size_t new_capacity = vec->capacity * 2;
        int *new_buffer = (Element*)realloc(vec->buffer, new_capacity * sizeof(Element));
        
        if (!new_buffer) return false; // Reallocation failed

        vec->buffer = new_buffer;
        vec->capacity = new_capacity;
    }

    for (size_t i = 0; i < vec->size i++)
    {
        vec->buffer[i + 1] = vec->buffer[i];
    }
    vec->buffer[0].buff = malloc(size)
    vec->buffer[0].size = size
    memcpy(vec->buffer[vec->size].buff, value, size);
    vec->size++;
    return true;
}

bool vector_push(Vector *vec, void *value, size_t size) {
    if (!vec) return false;

    // Handle resizing if capacity is reached
    if (vec->size >= vec->capacity) {
        size_t new_capacity = vec->capacity * 2;
        int *new_buffer = (Element*)realloc(vec->buffer, new_capacity * sizeof(Element));
        
        if (!new_buffer) return false; // Reallocation failed

        vec->buffer = new_buffer;
        vec->capacity = new_capacity;
    }

    vec->buffer[vec->size].buff = malloc(size);
    vec->buffer[vec->size].size = size;
    memcpy(vec->buffer[vec->size].buff, value, size);
    vec->size++;
    return true;
}


bool vector_push_int(Vector *vec, int value) {
    return vector_push(vec, value, sizeof(value))
}

bool vector_push_str(Vector *vec, char *value) {
    return vector_push(vec, value, sizeof(value));
}


bool vector_delete(Vector *vec, void* value, size_t size) {
    if (!vec) return false;
    
    long index = -1;

    for (size_t i = 0; i < vec->size; i++)
    {
        if (memcmp(vec->buffer[i].buff, value, size) == 0){
            index = i;
            break;
        }
    }
    if (index == -1)
    {
        return false;
    }
    for (size_t i = index + 1; i < vec->size; i++)
    {
        vec->buffer[i - 1] = vec->buffer[i];
    }
    vec->size--;
    if (vec->size < vec->capacity/2)
    {
        size_t new_capacity = vec->capacity / 2;
        int *new_buffer = (Element*)realloc(vec->buffer, new_capacity * sizeof(Element));
        if (!new_buffer) return false; // Reallocation failed
        vec->buffer = new_buffer;
        vec->capacity = new_capacity;
    }
    
    return true;
}


// Cleans up the dynamic array from the heap
void vector_destroy(Vector *vec) {
    if (!vec) return;
    if (vec->buffer) {
        free(vec->buffer);
    }
    free(vec);
}