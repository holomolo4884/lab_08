#include "hash_function.h"
#include <iostream>
#include <fstream>
#include <unordered_map>
#include <string>
#include <algorithm>

// Хранилище для голосовавших: ключ = фамилия, значение = количество дубликатов
static std::unordered_map<std::string, int> votedStudents;

// Список проголосовавших в порядке добавления (для красивого вывода)
static std::vector<std::string> votingList;

// Кастомная хэш-функция для преобразования фамилии в уникальное число
size_t customHash(const std::string& surname) {
    size_t hash = 0;           // Начальное значение хэша
    size_t prime = 31;         // Простое число для лучшего распределения
    
    // Проходим по каждому символу строки
    for (size_t i = 0; i < surname.length(); ++i) {
        // Основная формула: hash = hash * prime + ASCII_код_символа
        hash = hash * prime + static_cast<size_t>(surname[i]);
        
        // Добавляем нелинейность: XOR с битовым сдвигом
        // Это улучшает распределение хэшей
        hash ^= (static_cast<size_t>(surname[i]) << (i % 8));
    }
    
    // Учитываем длину строки (умножаем на ещё одно простое число)
    hash ^= (surname.length() * 997);
    
    return hash;  // Возвращаем полученное хэш-значение
}

// Загружает список студентов из txt-файла и добавляет их как проголосовавших
void enrolled(const std::string& filepath) {
    std::ifstream file(filepath);  // Открываем файл
    
    std::string surname;
    // Читаем файл построчно
    while (std::getline(file, surname)) {
        // Удаляем пробелы, табуляции и переводы строк в начале и конце
        surname.erase(0, surname.find_first_not_of(" \t\r\n"));
        surname.erase(surname.find_last_not_of(" \t\r\n") + 1);
        
        // Если строка не пустая - обрабатываем как голос
        if (!surname.empty()) {
            unenrolled(surname);  // Вызываем функцию голосования
        }
    }
    
    file.close();  // Закрываем файл
}

// Обрабатывает голос одного студента
void unenrolled(const std::string& surname) {
    // Поиск в хэш-таблице (быстрый, O(1) в среднем)
    auto it = votedStudents.find(surname);
    
    if (it == votedStudents.end()) {        
        votedStudents[surname] = 0;           // Добавляем с 0 дубликатов
        votingList.push_back(surname);        // Добавляем в список порядка
        std::cout << "✓ " << surname << " добавлен(а) в список голосующих" << std::endl;
        
        // Демонстрация работы хэш-функции для нового студента
        size_t hashValue = customHash(surname);
        std::cout << "  Хэш-значение: " << hashValue << std::endl;
        
    } else {        
        it->second++;  // Увеличиваем счётчик дубликатов
        std::cout << "⚠ " << surname << " уже голосовал(а)! Дубликат #" << it->second << std::endl;
        
        // Демонстрация: хэш-функция возвращает ТО ЖЕ самое значение
        // Это свойство называется "детерминированность"
        size_t hashValue = customHash(surname);
        std::cout << "  Хэш-значение: " << hashValue << " (совпадает с предыдущим)" << std::endl;
    }
}

// Выводит итоговую статистику голосования
void printResults() {
    std::cout << "\n РЕЗУЛЬТАТЫ ГОЛОСОВАНИЯ " << std::endl;
    
    // Выводим количество уникальных голосовавших
    std::cout << "Количество проголосовавших: " << votingList.size() << std::endl;
    
    // Подсчитываем общее количество дубликатов
    int totalDuplicates = 0;
    for (const auto& pair : votedStudents) {
        totalDuplicates += pair.second;  // Суммируем все дубликаты
    }
    std::cout << "Общее количество дубликатов: " << totalDuplicates << std::endl;
    
    // Выводим список всех проголосовавших с их хэшами
    std::cout << "\nСписок проголосовавших студентов:" << std::endl;
    for (size_t i = 0; i < votingList.size(); ++i) {
        std::cout << i + 1 << ". " << votingList[i];
        
        // Если были дубликаты - показываем их количество
        if (votedStudents[votingList[i]] > 0) {
            std::cout << " (дубликатов: " << votedStudents[votingList[i]] << ")";
        }
        std::cout << std::endl;
        
        // Выводим хэш-значение для каждого студента
        std::cout << "   Хэш: " << customHash(votingList[i]) << std::endl;
    }
}