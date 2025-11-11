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
#define PerCycle 10000
#define TOTAL_CYCLES 100
#define Epoch 10
struct PerfPacket {
    double injection_rate;
    int destination_node;
    int source_node;          
};
class InjectionRateController {
private:
    double injection_rate;
    long long injection_interval;
    long long cycle_counter;
    long long next_injection_cycle; 
    
public:
    InjectionRateController(double rate = 0.1) {
        setInjectionRate(rate);
        cycle_counter = 0;
        next_injection_cycle = 0;
    }
    
    void setInjectionRate(double rate) {
        if (rate <= 0.01) rate = 0.01;
        if (rate > 1.0) rate = 1.0; 
        
        injection_rate = rate;
        injection_interval = PerCycle*(long long)(1.0 / rate);
    }
    
    bool shouldInject() {
        cycle_counter++;
        if (cycle_counter >= next_injection_cycle) {
            next_injection_cycle = cycle_counter + injection_interval;
            return true;
        }
        return false;
    }
    
    double getInjectionRate() const {
        return injection_rate;
    }
    
    long long getCycleCounter() const {
        return cycle_counter;
    }
    
    long long getInjectionInterval() const {
        return injection_interval;
    }
    
    void resetCounter() {
        cycle_counter = 0;
        next_injection_cycle = 0;
    }
};

int main(int argc, char** argv) {

    int idX = atoi(argv[1]);
    int idY = atoi(argv[2]);
    int64_t *d_dataA;
    const int size = 100* 100;

    cudaMalloc((void**)&d_dataA, sizeof(int64_t) * size);


  
    for(int i =0 ; i<10;i++)
    {
        PerfPacket packet;
        PerfPacket packet2;
        cudaMalloc((void**)&packet, sizeof(PerfPacket));
        cudaMalloc((void**)&packet2, sizeof(PerfPacket));
        receiveMessage(idX, idY, 0, 0, &packet2, sizeof(PerfPacket));
        cudaMemcpy(&packet, &packet2, sizeof(PerfPacket), cudaMemcpyDeviceToHost);
            std::cout << "成功接收PerfPacket数据包:" << std::endl;
            std::cout << "  - 注入率: " << packet.injection_rate << std::endl;
            std::cout << "  - 目标节点: " << packet.destination_node << std::endl;
            std::cout << "  - 源节点: " << packet.source_node << std::endl;
            std::cout << "  - 当前节点idY: " << idY << std::endl;
        if(idY == packet.destination_node)
        {
        InjectionRateController rate_controller(packet.injection_rate);
            for(long long cycle = 0; cycle < TOTAL_CYCLES*PerCycle ; cycle++) {
        if (rate_controller.shouldInject()) {
            receiveMessage(0, idY, 0, packet.source_node, d_dataA, sizeof(int64_t) * size);
        }
        }
        }
        else if(idY == packet.source_node)
        {
        InjectionRateController rate_controller(packet.injection_rate);
            for(long long cycle = 0; cycle < TOTAL_CYCLES*PerCycle ; cycle++) {
        if (rate_controller.shouldInject()) {
            sendMessage(0, packet.destination_node, 0, idY ,d_dataA, sizeof(int64_t) * size);
        }
        }  
        }
    }
    
    // 释放设备内存
    cudaFree(d_dataA);
    return 0;
}
