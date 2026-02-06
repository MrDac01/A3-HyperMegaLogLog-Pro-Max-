#include <iostream>
#include <fstream>
#include <set>
#include <iomanip>
#include <cmath>
#include "RandomStreamGen.h"
#include "HyperLogLog.h"

struct Statistics {
    double mean;
    double std_dev;
};

// Точное вычисление количества уникальных элементов
uint64_t exactCount(const std::vector<std::string>& stream) {
    std::set<std::string> unique_items(stream.begin(), stream.end());
    return unique_items.size();
}

// Вычисление статистики по нескольким запускам
Statistics computeStatistics(const std::vector<uint64_t>& estimates) {
    double sum = 0.0;
    for (uint64_t val : estimates) {
        sum += val;
    }
    double mean = sum / estimates.size();
    
    double variance = 0.0;
    for (uint64_t val : estimates) {
        variance += (val - mean) * (val - mean);
    }
    variance /= estimates.size();
    
    return {mean, std::sqrt(variance)};
}

int main() {
    // Параметры эксперимента
    const size_t STREAM_SIZE = 100000;
    const uint8_t B = 12;  // 2^12 = 4096 регистров
    const int NUM_RUNS = 10;  // Количество запусков для статистики
    
    std::cout << "HyperLogLog Analysis\n";
    std::cout << "====================\n";
    std::cout << "Stream size: " << STREAM_SIZE << "\n";
    std::cout << "Precision (b): " << (int)B << "\n";
    std::cout << "Number of registers: " << (1 << B) << "\n";
    std::cout << "Theoretical std error: ~" << (1.04 / std::sqrt(1 << B)) * 100 << "%\n\n";
    
    // Файлы для графиков
    std::ofstream graph1("graph1_data.csv");
    std::ofstream graph2("graph2_data.csv");
    
    graph1 << "Step,Percentage,ExactCount,HLL_Estimate\n";
    graph2 << "Step,Percentage,Mean,StdDev,Upper,Lower\n";
    
    // Генерация потока
    RandomStreamGen stream_gen(STREAM_SIZE);
    stream_gen.generateFullStream();
    
    // Анализ на разных этапах
    std::vector<double> percentages = {5, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    
    for (size_t step = 0; step < percentages.size(); ++step) {
        double perc = percentages[step];
        auto stream_part = stream_gen.getStreamPart(perc);
        
        // Точное значение
        uint64_t exact = exactCount(stream_part);
        
        // Множественные запуски HLL для статистики
        std::vector<uint64_t> estimates;
        for (int run = 0; run < NUM_RUNS; ++run) {
            HyperLogLog hll(B);
            for (const auto& item : stream_part) {
                hll.add(item);
            }
            estimates.push_back(hll.estimate());
        }
        
        Statistics stats = computeStatistics(estimates);
        
        std::cout << std::fixed << std::setprecision(1);
        std::cout << "Step " << (step + 1) << " (" << perc << "%): ";
        std::cout << "Exact=" << exact << ", ";
        std::cout << "HLL_Mean=" << (uint64_t)stats.mean << ", ";
        std::cout << "Error=" << std::setprecision(2) 
                  << (std::abs((int64_t)stats.mean - (int64_t)exact) * 100.0 / exact) << "%, ";
        std::cout << "StdDev=" << (uint64_t)stats.std_dev << "\n";
        
        // Запись для графика 1
        graph1 << (step + 1) << "," << perc << "," << exact << "," << (uint64_t)stats.mean << "\n";
        
        // Запись для графика 2
        graph2 << (step + 1) << "," << perc << "," 
               << (uint64_t)stats.mean << "," << (uint64_t)stats.std_dev << ","
               << (uint64_t)(stats.mean + stats.std_dev) << ","
               << (uint64_t)(stats.mean - stats.std_dev) << "\n";
    }
    
    graph1.close();
    graph2.close();
    
    std::cout << "\nData saved to graph1_data.csv and graph2_data.csv\n";
    std::cout << "Use Python/matplotlib or Excel to visualize the results.\n";
    
    return 0;
}