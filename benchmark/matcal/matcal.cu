#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/time.h>

#include <fstream>
#include <iostream>
#include <string>

#include "apis_cu.h"
#include "cuda_runtime.h"
#include "device_launch_parameters.h"



__global__ void matrix_add_gpu(int64_t* A, int64_t* B, int64_t* C, int height, int width) {
    int row = blockIdx.x * blockDim.x + threadIdx.x; 
    if (row < height) {
        for (int col = 0; col < width; col++) {
            C[row * width + col] = A[row * width + col] + B[row * width + col];
        }
    }
}

int main(int argc, char** argv) {

    int idX = atoi(argv[1]);
    int idY = atoi(argv[2]);
    int64_t *d_dataA, *d_dataB, *d_dataC;
    const int size = 25 * 100;
    int height = 25;
    int width  = 100;

    cudaMalloc((void**)&d_dataA, sizeof(int64_t) * size);
    cudaMalloc((void**)&d_dataB, sizeof(int64_t) * size);
    cudaMalloc((void**)&d_dataC, sizeof(int64_t) * size);

  
    receiveMessage(idX, idY, 0, 0, d_dataA, sizeof(int64_t) * size);
    receiveMessage(idX, idY, 0, 0, d_dataB, sizeof(int64_t) * size);

    int threadsPerBlock = 32; 
    int blocksPerGrid = (100 + threadsPerBlock - 1) / threadsPerBlock;
     matrix_add_gpu<<<blocksPerGrid, threadsPerBlock>>>(d_dataA, d_dataB, d_dataC, height, width);


    sendMessage(0, 0, idX, idY, d_dataC, sizeof(int64_t) * size);
    
    // 释放设备内存
    cudaFree(d_dataA);
    cudaFree(d_dataB);
    cudaFree(d_dataC);
    return 0;
}
