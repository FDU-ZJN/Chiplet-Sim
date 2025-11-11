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


__global__ void mandelbrot_kernel(uint8_t* output, int width, int height, 
                                 double x_min, double x_max, 
                                 double y_min, double y_max, 
                                 int max_iterations) {
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;
    
    if (x < width && y < height) {
 
        double cx = x_min + (x_max - x_min) * x / width;
        double cy = y_min + (y_max - y_min) * y / height;
        

        double zx = 0.0, zy = 0.0;
        int iterations = 0;
        
        while (zx * zx + zy * zy <= 4.0 && iterations < max_iterations) {
            double temp = zx * zx - zy * zy + cx;
            zy = 2.0 * zx * zy + cy;
            zx = temp;
            iterations++;
        }
        

        if (iterations == max_iterations) {
            output[y * width + x] = 0; 
        } else {

            double smooth_iter = iterations + 1 - log(log2(zx * zx + zy * zy));
            output[y * width + x] = 255 * (1.0 - smooth_iter / max_iterations);
        }
    }
}

int main(int argc, char** argv) {
    int idX = atoi(argv[1]);
    int idY = atoi(argv[2]);
    

    int params[7],param_debug[7]; 
    double bound[4],bounds[4]; 
    
    receiveMessage(idX, idY, 0, 0, params, sizeof(int) * 7);
    receiveMessage(idX, idY, 0, 0, bound, sizeof(double) * 4);
    cudaMemcpy(param_debug, params, sizeof(int) * 7,cudaMemcpyDeviceToHost);
    cudaMemcpy(bounds, bound, sizeof(double) * 4,cudaMemcpyDeviceToHost);
    printf("=== Received Parameters ===\n");
    printf("Image dimensions: %d x %d\n", param_debug[0], param_debug[1]);
    printf("Max iterations: %d\n", param_debug[2]);
    printf("Start Y: %d, Region height: %d\n", param_debug[3], param_debug[4]);
    printf("===========================\n");
    int width = param_debug[0];
    int height = param_debug[1];
    int max_iterations = param_debug[2];
    int data_size = width * height;
    

    uint8_t* d_output;
    cudaMalloc((void**)&d_output, sizeof(uint8_t) * data_size);
    

    dim3 blockSize(16, 16);
        int gridX = (width + blockSize.x - 1) / blockSize.x;
    int gridY = (height + blockSize.y - 1) / blockSize.y;
    

    gridX = (gridX > 65535) ? 65535 : gridX;  // CUDA最大网格维度
    gridY = (gridY > 65535) ? 65535 : gridY;
    
    dim3 gridSize(gridX, gridY);
    
    printf("Kernel configuration:\n");
    printf("  Grid: (%d, %d, 1)\n", gridSize.x, gridSize.y);
    printf("  Block: (%d, %d, 1)\n", blockSize.x, blockSize.y);
    printf("  Total threads: %d\n", gridSize.x * gridSize.y * blockSize.x * blockSize.y);
    printf("  Pixels to compute: %d\n", width * height);
    std::cout << "Starting GPU..." << std::endl;
    mandelbrot_kernel<<<gridSize, blockSize>>>(d_output, width, height,
                                              bounds[0], bounds[1], bounds[2], bounds[3],
                                              max_iterations);
    std::cout << "End GPU..." << std::endl;
    sendMessage(0, 0, idX, idY, d_output, sizeof(uint8_t) * data_size);
    

    cudaFree(d_output);
    return 0;
}