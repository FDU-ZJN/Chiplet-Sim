#include <iostream>
#include <fstream>
#include "apis_c.h"

#define Row 100
#define Col 100
#define Nodes 5

#define PerCycle 100
#define TOTAL_CYCLES 100
#define Epoch 10
int idX, idY;

//broadcast packet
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
void BroadcastAllNodes(PerfPacket packet)
{
    for(int j = 1 ; j<Nodes ; j++)
    InterChiplet::sendMessage(0,j, 0, 0, &packet, sizeof(PerfPacket));
}
int main(int argc, char** argv) {
    idX = atoi(argv[1]);
    idY = atoi(argv[2]);

    int64_t *A = (int64_t *)malloc(sizeof(int64_t) * Row * Col);


    for (int i = 0; i < Row * Col; i++) {
        A[i] = rand() % 51;
    }
    for(int i =0 ;i<Epoch;i++)
    {
    PerfPacket packet;
    packet.injection_rate = (double)(i+1.0)/(double)Epoch;
    packet.source_node = rand()%(Nodes);
    do {
            packet.destination_node = rand()%(Nodes);// source!=target
    } while (packet.destination_node == packet.source_node);
    BroadcastAllNodes(packet);
    InjectionRateController rate_controller(packet.injection_rate);
    for(long long cycle = 0; cycle < TOTAL_CYCLES*PerCycle ; cycle++) {
        if (rate_controller.shouldInject()) {
            if(packet.source_node==idY)
            InterChiplet::sendMessage(0, packet.destination_node, 0, 0, A, sizeof(int64_t) * Row * Col);
            else if (packet.destination_node == idY)
            InterChiplet::receiveMessage(0, 0, 0, packet.source_node, A, sizeof(int64_t) * Row * Col);
        }
    }
    }
    free(A);
    return 0;
}
