#define OPENSSL_API_COMPAT 0x10100000L

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <sstream>

#include <openssl/sha.h>
#include <opencv2/opencv.hpp>

// Вычисление SHA256 хэша из строки данных
std::string calculateSHA256(const std::string& data) {
    unsigned char hash[SHA256_DIGEST_LENGTH];  // Массив для хранения хэша (32 байта)
    SHA256_CTX sha256;                         // Контекст SHA256
    SHA256_Init(&sha256);                      // Инициализация контекста
    SHA256_Update(&sha256, data.c_str(), data.size());  // Добавление данных
    SHA256_Final(hash, &sha256);               // Завершение и получение хэша
    
    std::stringstream ss;
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(hash[i]);
    }
    return ss.str();  // Возвращаем хэш в виде hex-строки
}

// Получение хэша изображения
std::string getImageHash(const cv::Mat& image) {
    std::vector<uchar> buf;
    cv::imencode(".png", image, buf);  // Кодируем изображение в PNG (в память)
    std::string imageData(buf.begin(), buf.end());  // Преобразуем в строку
    return calculateSHA256(imageData);  // Вычисляем хэш
}

// Сохранение результатов в txt-файл
void saveResultToFile(const std::string& filename, const std::string& hash1, 
                      const std::string& hash2, bool areEqual) {
    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        std::cerr << "Ошибка: не удалось создать файл " << filename << std::endl;
        return;
    }
    
    outFile << " РЕЗУЛЬТАТЫ ХЭШИРОВАНИЯ ИЗОБРАЖЕНИЯ " << std::endl;
    outFile << "Алгоритм: SHA-256" << std::endl;
    outFile << "" << std::endl;
    outFile << std::endl;
    outFile << "Хэш-сумма исходного изображения (SHA256):" << std::endl;
    outFile << hash1 << std::endl;
    outFile << std::endl;
    outFile << "Хэш-сумма измененного изображения (SHA256):" << std::endl;
    outFile << hash2 << std::endl;
    outFile << std::endl;
    outFile << "Результат сравнения: " << (areEqual ? "Хэши совпадают" : "Хэши НЕ совпадают") << std::endl;
    outFile << std::endl;
    outFile << "Пояснение: Даже изменение одного пикселя приводит к полному изменению хэш-суммы" << std::endl;

    outFile.close();
    std::cout << "Результаты сохранены в файл: " << filename << std::endl;
}

int main() {
    std::cout << " ПРОВЕРКА ЦЕЛОСТНОСТИ ИЗОБРАЖЕНИЯ " << std::endl;
    std::cout << "Алгоритм: SHA-256" << std::endl;
    std::cout << "" << std::endl << std::endl;
    
    std::string imagePath;
    std::cout << "Введите путь к изображению (или нажмите Enter для тестового): ";
    std::getline(std::cin, imagePath);
    
    cv::Mat originalImage;
    
    // Если путь не указан - создаём тестовое изображение
    if (imagePath.empty()) {
        std::cout << "\nСоздание тестового изображения..." << std::endl;
        originalImage = cv::Mat(300, 400, CV_8UC3, cv::Scalar(100, 150, 200));  // Синее изображение
        cv::putText(originalImage, "Test Image", cv::Point(50, 150), 
                   cv::FONT_HERSHEY_SIMPLEX, 1, cv::Scalar(255, 255, 255), 2);
        cv::imwrite("test_image.png", originalImage);  // Сохраняем на диск
        imagePath = "test_image.png";
        std::cout << "Создано тестовое изображение: test_image.png" << std::endl;
    } else {
        originalImage = cv::imread(imagePath);  // Загружаем изображение с диска
        if (originalImage.empty()) {
            std::cerr << "Ошибка: не удалось загрузить изображение по пути " << imagePath << std::endl;
            return 1;
        }
    }
    
    std::cout << "\nЗагружено изображение: " << imagePath << std::endl;
    std::cout << "Размер изображения: " << originalImage.cols << "x" << originalImage.rows << std::endl;
    
    std::cout << "\n[1/4] Вычисление хэш-суммы исходного изображения..." << std::endl;
    std::string originalHash = getImageHash(originalImage);
    std::cout << "SHA256: " << originalHash << std::endl;
    
    std::cout << "\n[2/4] Изменение одного пикселя изображения..." << std::endl;
    cv::Mat modifiedImage = originalImage.clone();  // Копируем изображение
    
    if (modifiedImage.channels() == 3) {  // Цветное изображение (3 канала)
        cv::Vec3b& pixel = modifiedImage.at<cv::Vec3b>(0, 0);  // Берём первый пиксель
        std::cout << "Исходное значение пикселя (0,0): B" << (int)pixel[0] 
                  << " G" << (int)pixel[1] << " R" << (int)pixel[2] << std::endl;
        
        pixel[0] = pixel[0] + 1;  // Увеличиваем синий канал на 1
        
        std::cout << "Новое значение пикселя (0,0):    B" << (int)pixel[0] 
                  << " G" << (int)pixel[1] << " R" << (int)pixel[2] << std::endl;
    } else {  // Чёрно-белое изображение (1 канал)
        modifiedImage.at<uchar>(0, 0) = modifiedImage.at<uchar>(0, 0) + 1;
        std::cout << "Изменен первый пиксель (значение увеличено на 1)" << std::endl;
    }
    
    std::cout << "\n[3/4] Вычисление хэш-суммы измененного изображения..." << std::endl;
    std::string modifiedHash = getImageHash(modifiedImage);
    std::cout << "SHA256: " << modifiedHash << std::endl;
    
    std::cout << "\n[4/4] Сравнение хэш-сумм..." << std::endl;
    bool areEqual = (originalHash == modifiedHash);  // Сравниваем хэши
    
    std::cout << "\n РЕЗУЛЬТАТ " << std::endl;
    std::cout << "Исходный хэш:      " << originalHash << std::endl;
    std::cout << "Измененный хэш:    " << modifiedHash << std::endl;
    std::cout << "Результат:         " << (areEqual ? "Хэши СОВПАДАЮТ" : "Хэши НЕ СОВПАДАЮТ") << std::endl;
    std::cout << "\n" << std::endl;
    
    if (!areEqual) {
        std::cout << "ВЫВОД: Даже минимальное изменение изображения (один пиксель)" << std::endl;
        std::cout << "приводит к полному изменению хэш-суммы SHA256." << std::endl;
        std::cout << "Это свойство используется для проверки целостности данных.\n" << std::endl;
    }
    
    saveResultToFile("hash_results.txt", originalHash, modifiedHash, areEqual);
    cv::imwrite("modified_image.png", modifiedImage);  // Сохраняем изменённое изображение
    std::cout << "Измененное изображение сохранено как: modified_image.png" << std::endl;
    
    return 0;
}