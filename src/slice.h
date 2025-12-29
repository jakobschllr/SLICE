#include <stdint.h>
#include <stdio.h>
#include <immintrin.h> // header for AVX - AVX-512


typedef struct Vector {
    uint16_t dim;
    float * idx;
} Vector_t;


typedef struct SliceIndex {
    
} SliceIndex_t;


// constructor to initialize vectors with different dimensions
Vector_t * init_vector(int dim, float *);

// Uses get_dot_product and get_euclid_norm to calculate cosine similarity
float calculate_similarity(SliceIndex_t * this, float * vec_ptr_1, float * vec_ptr_2);

// Saves new embedding vector to cache
int add_embedding(SliceIndex_t * this, float * vec_ptr_1);