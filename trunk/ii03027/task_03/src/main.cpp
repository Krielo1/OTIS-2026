#include <iostream>
#include <fstream>
#include <iomanip>
#include <memory>
#include <vector>
#include "pid.h"
#include "plant.h"

int main() {
    double T0 = 0.1; 
    double setpoint = 10.0; 
    
    double Kp = 1.5, Ki = 0.5, Kd = 0.1;
    double u_min = 0.0, u_max = 100.0;
    
    PID pid(Kp, Ki, Kd, T0, u_min, u_max);
    
    std::unique_ptr<Plant> plant;
    int model_choice = 1; 
    
    if (model_choice == 1) plant = std::make_unique<Model1_3>();
    else if (model_choice == 2) plant = std::make_unique<Model2_10>();
    else plant = std::make_unique<Model3_2>();

    int mode;
    std::cout << "Выберите режим (1 - Режим А [N шагов], 2 - Режим Б [до ошибки eps]): ";
    std::cin >> mode;

    std::ofstream out("simulation_results.csv");
    out << "Time,Setpoint,Output,Control\n";

    double y = 0.0;
    double u = 0.0;
    
    if (mode == 1) {
        int N;
        std::cout << "Введите количество шагов N: ";
        std::cin >> N;
        
        for (int k = 0; k <= N; ++k) {
            double t = k * T0;
            out << t << "," << setpoint << "," << y << "," << u << "\n";
            u = pid.compute(setpoint, y);
            y = plant->update(u, T0);
        }
    } else {
        double eps;
        std::cout << "Введите допустимую ошибку eps: ";
        std::cin >> eps;
        
        int k = 0;
        int max_steps = 10000; 
        while (k < max_steps) {
            double t = k * T0;
            out << t << "," << setpoint << "," << y << "," << u << "\n";
            
            if (std::abs(setpoint - y) < eps && k > 10) { 
                std::cout << "Установившийся режим достигнут на шаге " << k << "\n";
                break;
            }
            
            u = pid.compute(setpoint, y);
            y = plant->update(u, T0);
            k++;
        }
    }
    
    out.close();
    std::cout << "Симуляция завершена. Данные сохранены в simulation_results.csv\n";
    return 0;
}