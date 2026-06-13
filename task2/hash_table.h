#ifndef HASH_TABLE_HPP
#define HASH_TABLE_HPP

#include <string>
#include <vector>
#include <list>
#include <utility>

// Узел хэш-таблицы: хранит пару ключ-значение
struct HashNode {
    std::string key;    // Название товара (ключ)
    double value;       // Цена товара (значение)
    
    HashNode(const std::string& k, double v) : key(k), value(v) {}
};

class HashTable {
private:
    std::vector<std::list<HashNode>> table;  // Вектор списков (метод цепочек)
    int currentSize;   // Размер таблицы (ёмкость)
    int numElements;    // Количество элементов в таблице
    
    int hashFunction(const std::string& key) const;  // Хэш-функция
    void rehash();      // Расширение таблицы при переполнении
    
public:
    HashTable();        // Конструктор (по умолчанию на 10 позиций)
    ~HashTable();       // Деструктор
    
    void add(const std::string& key, double value);     // Добавление товара
    bool remove(const std::string& key);                // Удаление товара
    double find(const std::string& key) const;          // Поиск цены по товару
    bool isEmpty() const;       // Проверка на пустоту
    int getSize() const;        // Получить количество элементов
    int getCapacity() const;    // Получить ёмкость таблицы
    void printTable() const;    // Вывод всей таблицы
};

#endif // HASH_TABLE_HPP