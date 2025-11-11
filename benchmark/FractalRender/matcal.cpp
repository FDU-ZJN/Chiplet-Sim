#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include "apis_c.h"
#include <cstdint>

#define IMAGE_WIDTH 800
#define IMAGE_HEIGHT 600
#define MAX_ITERATIONS 1000

int idX, idY;

// 保存为PPM格式图片
void save_ppm(const std::string& filename, uint8_t* data, int width, int height) {
    std::ofstream file(filename, std::ios::binary);
    file << "P5\n" << width << " " << height << "\n255\n";
    file.write(reinterpret_cast<char*>(data), width * height);
    file.close();
}




struct CalculationRegion {
    int start_x, start_y;
    int width, height;
    double x_min, x_max, y_min, y_max;
};

void calculate_mandelbrot_distributed() {

    double x_min = -2.0, x_max = 1.0;
    double y_min = -1.0, y_max = 1.0;
    

    uint8_t* final_image = new uint8_t[IMAGE_WIDTH * IMAGE_HEIGHT];
    

    const int num_nodes = 4;
    int region_height = IMAGE_HEIGHT / num_nodes;
    

    for (int node_id = 0; node_id < num_nodes; node_id++) {
        int start_y = node_id * region_height;
        int end_y = (node_id == num_nodes - 1) ? IMAGE_HEIGHT : start_y + region_height;
        int region_height_actual = end_y - start_y;

        double region_y_min = y_min + (y_max - y_min) * start_y / IMAGE_HEIGHT;
        double region_y_max = y_min + (y_max - y_min) * end_y / IMAGE_HEIGHT;

        int params[7] = {IMAGE_WIDTH, region_height_actual, MAX_ITERATIONS, 
                        start_y, region_height_actual, 0, 0};
        double bounds[4] = {x_min, x_max, region_y_min, region_y_max};
        
        InterChiplet::sendMessage(0, node_id + 1, idX, idY, params, sizeof(int) * 7);
        InterChiplet::sendMessage(0, node_id + 1, idX, idY, bounds, sizeof(double) * 4);
    }

    for (int node_id = 0; node_id < num_nodes; node_id++) {
        int start_y = node_id * region_height;
        int end_y = (node_id == num_nodes - 1) ? IMAGE_HEIGHT : start_y + region_height;
        int region_height_actual = end_y - start_y;
        

        uint8_t* region_data = new uint8_t[IMAGE_WIDTH * region_height_actual];
        InterChiplet::receiveMessage(idX, idY, 0, node_id + 1, 
                                   region_data, sizeof(uint8_t) * IMAGE_WIDTH * region_height_actual);

        for (int y = 0; y < region_height_actual; y++) {
            for (int x = 0; x < IMAGE_WIDTH; x++) {
                final_image[(start_y + y) * IMAGE_WIDTH + x] = region_data[y * IMAGE_WIDTH + x];
            }
        }
        
        delete[] region_data;
    }
    

    save_ppm("mandelbrot.pgm", final_image, IMAGE_WIDTH, IMAGE_HEIGHT);
    std::cout << "Mandelbrot set saved as mandelbrot.pgm" << std::endl;
    
    // 清理
    delete[] final_image;
}

int main(int argc, char** argv) {
    idX = atoi(argv[1]);
    idY = atoi(argv[2]);
    
    std::cout << "Starting distributed Mandelbrot set calculation..." << std::endl;
    std::cout << "Image size: " << IMAGE_WIDTH << " x " << IMAGE_HEIGHT << std::endl;
    std::cout << "Max iterations: " << MAX_ITERATIONS << std::endl;
    
    calculate_mandelbrot_distributed();
    
    return 0;
}