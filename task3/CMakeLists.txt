cmake_minimum_required(VERSION 3.16)
project(Task3_OpenSSL_OpenCV)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Поиск OpenCV
find_package(OpenCV REQUIRED COMPONENTS core imgproc imgcodecs)
if(NOT OpenCV_FOUND)
    message(FATAL_ERROR "OpenCV не найден! Установите OpenCV через: brew install opencv")
endif()

message(STATUS "OpenCV version: ${OpenCV_VERSION}")
message(STATUS "OpenCV include dirs: ${OpenCV_INCLUDE_DIRS}")
message(STATUS "OpenCV libs: ${OpenCV_LIBS}")

# Поиск OpenSSL
find_package(OpenSSL REQUIRED)
if(NOT OPENSSL_FOUND)
    message(FATAL_ERROR "OpenSSL не найден! Установите OpenSSL через: brew install openssl")
endif()

# Явно указываем путь к OpenSSL на macOS
if(APPLE)
    set(OPENSSL_ROOT_DIR "/opt/homebrew/opt/openssl@3")
    set(OPENSSL_INCLUDE_DIR "/opt/homebrew/opt/openssl@3/include")
    set(OPENSSL_LIBRARIES "/opt/homebrew/opt/openssl@3/lib/libcrypto.dylib")
endif()

message(STATUS "OpenSSL include dir: ${OPENSSL_INCLUDE_DIR}")

# Создаем исполняемый файл
add_executable(hash_image_app main.cpp)

# Явно указываем include директории (ДОБАВЛЕН OPENSSL)
target_include_directories(hash_image_app PRIVATE 
    ${OpenCV_INCLUDE_DIRS}
    ${OPENSSL_INCLUDE_DIR}      
)

# Линкуем библиотеки
target_link_libraries(hash_image_app 
    ${OpenCV_LIBS}
    ${OPENSSL_LIBRARIES}
)