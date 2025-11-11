#include <cstdint>
#include <cstdio>
#include <iostream>

#include "../interchiplet/includes/pipe_comm.h"
InterChiplet::PipeComm global_pipe_comm;


#define NREG 4
#define NMEM 16

// 定义指令格式
typedef union {
    struct {
        uint8_t rs : 2, rt : 2, op : 4;
    } rtype;
    struct {
        uint8_t addr : 4, op : 4;
    } mtype;
    uint8_t inst;
} inst_t;

#define DECODE_R(inst) \
    uint8_t rt = (inst).rtype.rt, rs = (inst).rtype.rs
#define DECODE_M(inst) \
    uint8_t addr = (inst).mtype.addr

uint8_t pc = 0;
uint8_t R[NREG] = {};
uint8_t M[NMEM] = {
    0b11100111,  // LD R0, M[7]     ; 加载内存地址7的值到R0
    0b00000100,  // MOV R1, R0      ; R1 = R0
    0b11100110,  // LD R0, M[6]     ; 加载内存地址6的值到R0  
    0b00010001,  // ADD R1, R0, R1  ; R1 = R0 + R1 ; 计算总和
    0b11110111,  // ST M[7], R0     ; 将R0(计算结果)的值存储到内存地址7
    0b11000000,  // Ebreak          ; 结束程序
    0b00010000,  // 内存地址6        ; 加数1 ：16
    0b00100001,  // 内存地址7        ; 加数2 ：33
    0b00000000,  // 空
};
int interChipletSend(int dst_x, int dst_y, int src_x, int src_y, void *addr, int nbytes)
{
    int *data = (int*)(addr);
    std::string fileName = InterChiplet::sendSync(src_x, src_y, dst_x, dst_y);

    // Corrected call to write_data, passing a pointer to the data in memory M
    global_pipe_comm.write_data(fileName.c_str(), data, nbytes);

    InterChiplet::writeSync(
        0, src_x, src_y, dst_x, dst_y, nbytes, 0);

    return 0;
}
int halt = 0; // 结束标志
int cycle = 0;

// 执行一条指令
void exec_once() {
    inst_t this_inst;
    this_inst.inst = M[pc]; // 取指
    switch (this_inst.rtype.op) {
        case 0b0000: {
            DECODE_R(this_inst);
            R[rt] = R[rs];
            break;
        }
        case 0b0001: {
            DECODE_R(this_inst);
            R[rt] += R[rs];
            break;
        }
        case 0b1110: {
            DECODE_M(this_inst);
            R[0] = M[addr];
            break;
        }
        case 0b1111: {
            DECODE_M(this_inst);
            M[addr] = R[0];
            break;
        }
        default:
            printf("Invalid instruction with opcode = %x, halting...\n", this_inst.rtype.op);
            halt = 1;
            break;
    }
    // printf("cycle:%d\n", cycle++);
    // for (int i = 0; i < NREG; i++) {
    //     printf("R[%d] = %d\n", i, R[i]);
    // }
    pc++; // 更新PC
}

int main() {
    while (1) {
        exec_once();
        if (halt) break;
    }
    printf("The result of 16 + 33 is %d\n", M[7]);
        printf("\n--- Starting Inter-Chiplet Send Test ---\n");
    int64_t *A = (int64_t *)malloc(sizeof(int64_t) * 1);
    if (A == nullptr) {
        std::cerr << "Error: Memory allocation failed!" << std::endl;
        return 1;
    }
    A[0]=M[7];

    interChipletSend(1, 0, 0, 0, A, sizeof(int64_t)*1);
    interChipletSend(0, 1, 0, 0, A, sizeof(int64_t)*1);
    interChipletSend(1, 1, 0, 0, A, sizeof(int64_t)*1);

    printf("--- Inter-Chiplet Send Test Finished ---\n");

    return 0;
}