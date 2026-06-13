#include "hash_function.h"
#include <iostream>
#include <string>

int main() {
    std::cout << "Программа для учета голосов студентов" << std::endl;
    std::cout << "Загрузка студентов из файла..." << std::endl;
    enrolled("students.txt");
    
    std::cout << "\nТеперь можно вводить фамилии для голосования." << std::endl;
    std::cout << "Введите 'end' для завершения и просмотра результатов." << std::endl;
    
    std::string input;
    while (true) {
        std::cout << "Введите фамилию: ";
        std::getline(std::cin, input);
        
        input.erase(0, input.find_first_not_of(" \t\r\n"));
        input.erase(input.find_last_not_of(" \t\r\n") + 1);
        
        if (input == "end" || input == "END" || input == "End") {
            break;
        }
        
        if (!input.empty()) {
            unenrolled(input);
        } else {
            std::cout << "Пожалуйста, введите корректную фамилию!" << std::endl;
        }
        std::cout << std::endl;
    }
    
    printResults();
    
    return 0;
}
