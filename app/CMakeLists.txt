cmake_minimum_required(VERSION 3.10)
project(trab02_azerbaijao_tech)

# Configuração básica
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Diretórios de include
include_directories(include)

# --- Executável Principal ---
add_executable(app
    src/main.cpp
    src/data/Point.cpp
    src/data/OSMReader.cpp
    src/data/CSVExporter.cpp
    src/structures/KDTree.cpp
    src/structures/QuadTree.cpp
    src/structures/SpatialStructure.cpp
    src/queries/CategoryQuery.cpp
    src/queries/NearestNeighbor.cpp
    src/queries/RangeQuery.cpp
    src/queries/CategoryNeighbor.cpp
    src/utils/Statistics.cpp
    src/utils/Timer.cpp
    src/utils/Utils.cpp
)

# --- Testes Unitários ---
# Teste da KD-Tree
add_executable(test_kdtree
    src/test_kdtree.cpp
    src/data/Point.cpp
    src/structures/KDTree.cpp
)

# Teste da Quadtree
add_executable(test_quadtree
    src/test_quadtree.cpp
    src/data/Point.cpp
    src/structures/QuadTree.cpp
)

# Teste de Performance
add_executable(performance_tests
    src/performance_tests.cpp
    src/data/Point.cpp
    src/data/OSMReader.cpp
    src/structures/KDTree.cpp
    src/structures/QuadTree.cpp
    src/utils/Timer.cpp
)

# --- Opções de Compilação ---
target_compile_options(app PRIVATE -Wall -Wextra)
target_compile_options(test_kdtree PRIVATE -Wall -Wextra)
target_compile_options(test_quadtree PRIVATE -Wall -Wextra)
target_compile_options(performance_tests PRIVATE -Wall -Wextra)

# --- Dependências ---
# Para todos os executáveis
foreach(target app test_kdtree test_quadtree performance_tests)
    target_include_directories(${target} PRIVATE include)
endforeach()

# --- Opcional: Configuração para Debug ---
option(DEBUG_MODE "Enable debug mode" OFF)
if(DEBUG_MODE)
    add_definitions(-DDEBUG)
endif()