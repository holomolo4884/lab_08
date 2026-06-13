#include "hash_table.h"
#include <iostream>
#include <string>

void printMenu() {
    std::cout << "\n МЕНЮ " << std::endl;
    std::cout << "1. Добавить товар" << std::endl;
    std::cout << "2. Найти товар" << std::endl;
    std::cout << "3. Удалить товар" << std::endl;
    std::cout << "4. Показать всю таблицу" << std::endl;
    std::cout << "5. Показать статистику" << std::endl;
    std::cout << "6. Выйти" << std::endl;
    std::cout << "Ваш выбор: ";
}

int main() {
    std::cout << " МАГАЗИН СТРОИТЕЛЬНЫХ МАТЕРИАЛОВ " << std::endl;
    std::cout << "Справочник цен (хэш-таблица)" << std::endl;
    
    HashTable priceList;
    
    std::cout << "\n Добавление начальных товаров:" << std::endl;
    priceList.add("Цемент М500", 350.0);
    priceList.add("Песок строительный", 1200.0);
    priceList.add("Кирпич красный", 15.5);
    priceList.add("Доска обрезная", 8500.0);
    priceList.add("Гвозди 100мм", 120.0);
    
    int choice;
    std::string key;
    double value;
    
    do {
        printMenu();
        std::cin >> choice;
        std::cin.ignore();
        
        switch (choice) {
            case 1: {
                std::cout << "Введите название товара: ";
                std::getline(std::cin, key);
                std::cout << "Введите цену (руб.): ";
                std::cin >> value;
                std::cin.ignore();
                priceList.add(key, value);
                break;
            }
            case 2: {
                std::cout << "Введите название товара для поиска: ";
                std::getline(std::cin, key);
                double result = priceList.find(key);
                if (result != -1.0) {
                    std::cout << "Цена товара \"" << key << "\": " << result << " руб." << std::endl;
                }
                break;
            }
            case 3: {
                std::cout << "Введите название товара для удаления: ";
                std::getline(std::cin, key);
                priceList.remove(key);
                break;
            }
            case 4: {
                priceList.printTable();
                break;
            }
            case 5: {
                std::cout << "\n СТАТИСТИКА " << std::endl;
                std::cout << "Количество товаров: " << priceList.getSize() << std::endl;
                std::cout << "Емкость таблицы: " << priceList.getCapacity() << std::endl;
                std::cout << "Таблица " << (priceList.isEmpty() ? "пуста" : "не пуста") << std::endl;
                break;
            }
            case 6: {
                std::cout << "До свидания!" << std::endl;
                break;
            }
            default: {
                std::cout << "Неверный выбор. Попробуйте снова." << std::endl;
                break;
            }
        }
    } while (choice != 6);
    
    return 0;
}
