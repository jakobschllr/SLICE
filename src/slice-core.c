#include "slice.h"

// 
// __m128 4 x Float 32
// __m256 8 x Float 32
// __m512 16 x Float 32

#define INTR_SIZE 8


// Calculates dot product of two vectors (vector dimension must be multiple of 8)
float get_dot_product(size_t dim, float * vec_ptr_1, float * vec_ptr_2) {

    __m256 sum = _mm256_setzero_ps();

    for (size_t i=0; i<dim; i+=8) {
        __m256 first = _mm256_loadu_ps(vec_ptr_1 + i);
        __m256 sec = _mm256_loadu_ps(vec_ptr_2 + i);

        sum = _mm256_fmadd_ps(first, sec, sum);
    }

    float result[8];
    _mm256_storeu_ps(result, sum);
    return result[0] + result[1] + result[2] + result[3] + result[4] + result[5] + result[6] + result[7];
};


// Calculates euclidean distance
float get_euclid_norm(size_t dim, float * vec_ptr_1, float * vec_ptr_2);


int main () {

    float v1[] = {1.0f, 4.2f, 6.3f, 3.2f, 0.2f, 7.3f, 9.0f, 2.2f};
    float v2[] = {0.4f, 1.6f, 3.3f, 0.8f, 1.6f, 6.9f, 3.4f, 3.2f};

    float dot_product = get_dot_product(8,v1,v2);

    printf("Dot Product: %0.10f\n", dot_product);

    return 0;
}


// Compile with: gcc ./slice-core.c -o slice -mavx -mfma