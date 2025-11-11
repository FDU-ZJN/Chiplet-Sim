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
int result = 0;
int main(int argc, char** argv) {
    // 读取本进程所代表的chiplet编号

    int idX = atoi(argv[1]);
    int idY = atoi(argv[2]);
    int64_t *d_dataA;
    cudaMalloc((void**)&d_dataA, sizeof(int64_t) * 1);

    receiveMessage(idX, idY, 0, 0, d_dataA, sizeof(int64_t) * 1);
    int64_t *h_dataA;
    h_dataA = (int64_t *)malloc(sizeof(int64_t) * 1);
    cudaMemcpy(h_dataA, d_dataA, sizeof(int64_t) * 1, cudaMemcpyDeviceToHost);
    result = h_dataA[0];
    std::cout<< "Result:"<<std::endl;
    std::cout<< result<<std::endl;

    cudaFree(d_dataA);

    return 0;
}
