#ifndef HASH_FUNCTION_HPP
#define HASH_FUNCTION_HPP

#include <string>
#include <vector>

// Собственная хэш-функция для фамилий
size_t customHash(const std::string& surname);

// Функция для загрузки фамилий из файла и голосования
void enrolled(const std::string& filepath);

// Функция для обработки голоса одного студента
void unenrolled(const std::string& surname);

// Функция для печати результатов
void printResults();

#endif 
