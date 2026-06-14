#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int *buffer;       // Pointer to the dynamic array block on the heap
    size_t size;       // Number of elements currently inside the vector
    size_t capacity;   // Maximum elements allocated before needing a resize
} IntVector;

// Initializes the data structure with a starting capacity
IntVector* vector_create(size_t initial_capacity) {
    if (initial_capacity == 0) return NULL;

    IntVector *vec = (IntVector*)malloc(sizeof(IntVector));
    if (!vec) return NULL;

    vec->buffer = (int*)malloc(initial_capacity * sizeof(int));
    if (!vec->buffer) {
        free(vec);
        return NULL;
    }

    vec->size = 0;
    vec->capacity = initial_capacity;
    return vec;
}

// Appends an element to the dynamic array
bool vector_push(IntVector *vec, int value) {
    if (!vec) return false;

    // Handle resizing if capacity is reached
    if (vec->size >= vec->capacity) {
        size_t new_capacity = vec->capacity * 2;
        int *new_buffer = (int*)realloc(vec->buffer, new_capacity * sizeof(int));
        
        if (!new_buffer) return false; // Reallocation failed

        vec->buffer = new_buffer;
        vec->capacity = new_capacity;
    }

    vec->buffer[vec->size] = value;
    vec->size++;
    return true;
}

bool vector_delete(IntVector *vec, int value) {
    if (!vec) return false;
    
    long index = -1;

    for (size_t i = 0; i < vec->size; i++)
    {
        if (vec->buffer[i] == value){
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
        int *new_buffer = (int*)realloc(vec->buffer, new_capacity * sizeof(int));
        if (!new_buffer) return false; // Reallocation failed
        vec->buffer = new_buffer;
        vec->capacity = new_capacity;
    }
    
    return true;
}


// Cleans up the dynamic array from the heap
void vector_destroy(IntVector *vec) {
    if (!vec) return;
    if (vec->buffer) {
        free(vec->buffer);
    }
    free(vec);
}