#include "../include/TCluster.h"
#include <iostream>
#include <locale>


int main() {
    setlocale(LC_ALL, "Russian");
    while (true) {
        std::cout << "Введите колличество процессоров (1 - 64):\n";
        int count_servers;
        std::cin >> count_servers;

        std::cout << "Введите размер очереди (5 - 50):\n";
        int size_queue;
        std::cin >> size_queue;

        std::cout << "Введите колличество тактов (10 - 1000):\n";
        int count_ticks;
        std::cin >> count_ticks;

        try {
            TCluster cluster(count_servers, size_queue);
            cluster.Simulate(count_ticks);
            cluster.PrintStats();
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
            continue;
        }
        std::cout << "Завершить работу?\n 1 - да 2 - нет: \n";
        int a;
        std::cin >> a;
        if (a == 1) {
            break;
        }
    }
}