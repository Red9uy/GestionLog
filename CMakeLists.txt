cmake_minimum_required(VERSION 3.10)
project(GestionLog VERSION 5.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Liste des fichiers sources
set(SOURCES
    main.cpp
    Menu/menu.cpp
    Menu/menu.h
    Logs/log.cpp
    Logs/log.h
)

# Définition de la cible de l'exécutable
add_executable(GestionLog ${SOURCES})

# Dossiers d'inclusion
target_include_directories(GestionLog PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/Menu
    ${CMAKE_CURRENT_SOURCE_DIR}/Logs
)
