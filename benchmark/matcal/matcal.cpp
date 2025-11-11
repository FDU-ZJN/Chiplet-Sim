#include <iostream>
#include <fstream>
#include "apis_c.h"

#define Row 100
#define Col 100
#define SubRow 25
#define SubCol 50

int idX, idY;

void add_submatrices(int64_t *A, int64_t *B, int64_t *C, int sub_id) {
    int64_t *subA = A + sub_id * SubRow * Col;
    int64_t *subB = B + sub_id * SubRow * Col;
    int64_t *subC = C + sub_id * SubRow * Col;


    InterChiplet::sendMessage(0, sub_id+1, idX, idY, subA, sizeof(int64_t) * SubRow * Col);
    InterChiplet::sendMessage(0, sub_id+1, idX, idY, subB, sizeof(int64_t) * SubRow * Col);


    InterChiplet::receiveMessage(idX, idY, 0, sub_id +1, subC, sizeof(int64_t) * SubRow * Col);
}

int main(int argc, char** argv) {
    idX = atoi(argv[1]);
    idY = atoi(argv[2]);

    int64_t *A = (int64_t *)malloc(sizeof(int64_t) * Row * Col);
    int64_t *B = (int64_t *)malloc(sizeof(int64_t) * Row * Col);
    int64_t *C = (int64_t *)malloc(sizeof(int64_t) * Row * Col);


    for (int i = 0; i < Row * Col; i++) {
        A[i] = rand() % 51; // 0 到 50 的随机数
        B[i] = rand() % 51;
    }
    std::cout <<"A matrix:"<< std::endl;
    for (int i = 0; i < Row; i++) {
        for (int j = 0; j < Col; j++) {
            std::cout << A[i * Col + j] << " ";
        }
        std::cout << std::endl;
    }
    std::cout <<"B matrix:"<< std::endl;
    for (int i = 0; i < Row; i++) {
        for (int j = 0; j < Col; j++) {
            std::cout << B[i * Col + j] << " ";
        }
        std::cout << std::endl;
    }


    for (int i = 0; i < 4; i++) {
        add_submatrices(A, B, C, i);
    }


    for (int i = 0; i < Row; i++) {
        for (int j = 0; j < Col; j++) {
            std::cout << C[i * Col + j] << " ";
        }
        std::cout << std::endl;
    }


    // 释放内存
    free(A);
    free(B);
    free(C);
    return 0;
}
