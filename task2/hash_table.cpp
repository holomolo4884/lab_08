#include "hash_table.h"
#include <iostream>
#include <cmath>

HashTable::HashTable() : currentSize(10), numElements(0) {
    table.resize(currentSize);   // Создаём таблицу на 10 позиций
}

HashTable::~HashTable() {
    for (auto& list : table) {
        list.clear();            // Очищаем каждый список
    }
    table.clear();               // Очищаем вектор
}

int HashTable::hashFunction(const std::string& key) const {
    size_t hash = 0;             // Начальное значение хэша
    size_t prime = 31;           // Простое число для лучшего распределения
    
    for (char c : key) {
        hash = hash * prime + static_cast<size_t>(c);
    }
    
    return static_cast<int>(hash % currentSize);  // Ограничиваем диапазон
}

void HashTable::rehash() {
    std::vector<std::list<HashNode>> oldTable = std::move(table);  // Сохраняем старую таблицу
    int oldSize = currentSize;
    
    currentSize *= 2;            // Увеличиваем размер вдвое
    table.clear();               // Очищаем текущую таблицу
    table.resize(currentSize);   // Создаём таблицу нового размера
    numElements = 0;             // Сбрасываем счётчик элементов
    
    for (const auto& list : oldTable) {
        for (const auto& node : list) {
            add(node.key, node.value);  // Перехешируем все элементы
        }
    }
    
    std::cout << "  [Таблица расширена с " << oldSize << " до " << currentSize << " позиций]" << std::endl;
}

void HashTable::add(const std::string& key, double value) {
    int index = hashFunction(key);   // Вычисляем хэш (позицию в таблице)
    
    // Проверяем, нет ли уже такого ключа
    for (auto& node : table[index]) {
        if (node.key == key) {
            node.value = value;      // Обновляем цену
            std::cout << "Товар \"" << key << "\" обновлен. Новая цена: " << value << " руб." << std::endl;
            return;
        }
    }
    
    // Добавляем новый элемент в список по индексу
    table[index].push_back(HashNode(key, value));
    numElements++;                   // Увеличиваем счётчик элементов
    
    std::cout << "Товар \"" << key << "\" добавлен. Цена: " << value << " руб." << std::endl;
    std::cout << "  Хэш ключа: " << index << std::endl;
    
    // Если заполнено более 70% - расширяем таблицу
    if (static_cast<double>(numElements) / currentSize > 0.7) {
        rehash();
    }
}

bool HashTable::remove(const std::string& key) {
    int index = hashFunction(key);   // Вычисляем хэш (позицию в таблице)
    auto& list = table[index];
    
    for (auto it = list.begin(); it != list.end(); ++it) {
        if (it->key == key) {
            list.erase(it);          // Удаляем элемент из списка
            numElements--;           // Уменьшаем счётчик элементов
            std::cout << "Товар \"" << key << "\" удален из справочника." << std::endl;
            return true;
        }
    }
    
    std::cout << "Товар \"" << key << "\" не найден в справочнике." << std::endl;
    return false;
}

double HashTable::find(const std::string& key) const {
    int index = hashFunction(key);   // Вычисляем хэш (позицию в таблице)
    
    for (const auto& node : table[index]) {
        if (node.key == key) {
            std::cout << "Товар \"" << key << "\" найден. Цена: " << node.value << " руб." << std::endl;
            std::cout << "  Позиция в хэш-таблице: " << index << std::endl;
            return node.value;
        }
    }
    
    std::cout << "Товар \"" << key << "\" не найден в справочнике." << std::endl;
    return -1.0;
}

bool HashTable::isEmpty() const {
    return numElements == 0;         // Пусто, если нет элементов
}

int HashTable::getSize() const {
    return numElements;              // Возвращаем количество элементов
}

int HashTable::getCapacity() const {
    return currentSize;              // Возвращаем размер таблицы (ёмкость)
}

void HashTable::printTable() const {
    std::cout << "\n ХЭШ-ТАБЛИЦА " << std::endl;
    std::cout << "Размер таблицы: " << currentSize << " позиций" << std::endl;
    std::cout << "Количество товаров: " << numElements << std::endl;
    std::cout << "Фактор загрузки: " << static_cast<double>(numElements) / currentSize * 100 << "%" << std::endl;
    
    for (int i = 0; i < currentSize; ++i) {
        if (!table[i].empty()) {
            std::cout << "Позиция " << i << ": ";
            for (const auto& node : table[i]) {
                std::cout << "[" << node.key << ": " << node.value << " руб.] ";
            }
            std::cout << std::endl;
        }
    }
}