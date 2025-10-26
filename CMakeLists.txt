# Минимальная требуемая версия CMake
cmake_minimum_required(VERSION 3.16)

# Название проекта и язык
project(QtHomeWorks LANGUAGES CXX)

# Настройка стандарта C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Поиск необходимых модулей Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network)

# Включение автоматической обработки Qt файлов
set(CMAKE_AUTOUIC ON)  # Автоматическая компиляция .ui файлов
set(CMAKE_AUTOMOC ON)  # Автоматическая обработка MOC (Meta-Object Compiler)
set(CMAKE_AUTORCC ON)  # Автоматическая компиляция ресурсов

# Стандартные настройки для Qt проектов
qt_standard_project_setup()

# Создание исполняемого файла и добавление исходных файлов
qt_add_executable(QtHomeWorks
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    udpworker.cpp
    udpworker.h
)

# Подключение необходимых библиотек Qt
target_link_libraries(QtHomeWorks PRIVATE
    Qt6::Core      # Основная библиотека Qt
    Qt6::Widgets   # Для работы с виджетами
    Qt6::Network   # Для сетевых функций (QUdpSocket)
)
