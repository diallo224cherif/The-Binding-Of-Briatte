cmake_minimum_required(VERSION 3.28)
project(Projet_C C)

set(CMAKE_C_STANDARD 11)

# Ajouter le dossier include
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/the_binding_of_briatte/include)

# Lister tous les fichiers source
set(SOURCES
        ${CMAKE_CURRENT_SOURCE_DIR}/the_binding_of_briatte/src/main_cli.c
        ${CMAKE_CURRENT_SOURCE_DIR}/the_binding_of_briatte/src/room.c
        ${CMAKE_CURRENT_SOURCE_DIR}/the_binding_of_briatte/src/item.c
        ${CMAKE_CURRENT_SOURCE_DIR}/the_binding_of_briatte/src/monster.c
)

add_executable(Projet_C ${SOURCES})