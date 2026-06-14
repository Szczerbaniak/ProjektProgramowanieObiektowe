# Minimalna wersja cmake konieczna do zbudowania tego projektu
cmake_minimum_required(VERSION 3.10)

# Parametry konfiguracyjne platformy programistycznej i flagi kompilatora
set(CMAKE_CXX_COMPILER g++) # g++ jako kompilator C++
set(CMAKE_C_COMPILER gcc)   # gcc jako kompilator C
set(CMAKE_CXX_STANDARD 17)  # Standard C++ 17, bez tego parametru g++ użyje wartości domyślnej. Dla g++ od wersji 8 jest to C++14
set(CMAKE_CXX_STANDARD_REQUIRED ON) # Określony wyżej standard C++ jest wymagany

add_subdirectory(library)


# Ustawiono dodatkowo flagi debug generujące informację dla debuggera
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_C_FLAGS_DEBUG "-g3 -gdwarf-4")
set(CMAKE_CXX_FLAGS_DEBUG "-g3 -gdwarf-4")
add_compile_options(-Wall -Wpedantic -Wextra)


# Ustaw nazwę projektu i język na C++
project(RoomRental)
enable_language(CXX)

# W specjalnym pliku compile_commands.json można podejrzeć wszystkie operacje kompilatora wraz z parametrami, 
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) 
set(CMAKE_VERBOSE_MAKEFILE TRUE) 

find_package(Boost REQUIRED COMPONENTS date_time)

# Uwzględnij podprojekt znajdujący się w podkatalogu program. Musi być w nim plik CMakeLists.txt
add_subdirectory(program)
add_executable(RoomRental program/src/main.cpp)
target_link_libraries(RoomRental PRIVATE 
    Library 
    Boost::date_time
)

# 3. Wskazujemy, gdzie kompilator ma szukać plików nagłówkowych dla Fasady (np. "model/core/LogicContainer.h")
target_include_directories(RoomRental PRIVATE ${CMAKE_SOURCE_DIR}/library/include)

# Włączenie testów powoduje pojawienie się celu test w Makefiles
enable_testing()
