#include "GameEngine.hpp"
#include <iostream>

int main() {
    try {
        std::cout << "=========================================" << std::endl;
        std::cout << "   Лабораторная работа #7" << std::endl;
        std::cout << "   Асинхронное программирование" << std::endl;
        std::cout << "   Вариант 8: Белка Оборотень и Друид" << std::endl;
        std::cout << "=========================================" << std::endl;
        
        std::cout << "\n :" << std::endl;
        std::cout << "1. Белка убивает оборотня и друида" << std::endl;
        std::cout << "2. Оборотень убивает друида" << std::endl;
        std::cout << "3. Друид не убивает никого" << std::endl;
        std::cout << "4. Дистанции передвижения: S=5, W=40, D=10" << std::endl;
        std::cout << "5. Дистанции атаки: S=5, W=5, D=10" << std::endl;
        
        std::cout << "\n Создание 50 NPC..." << std::endl;
        std::cout << "Размер карты: 100x100" << std::endl;
        std::cout << "Длительность: 30 секунд" << std::endl;
        
        GameEngine game(50);
        game.run(30);
        
        std::cout << "\n=========================================" << std::endl;
        std::cout << "  Симуляция завершена" << std::endl;
        std::cout << "   Подробности в файле game_log_lab7.txt" << std::endl;
        std::cout << "=========================================" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}