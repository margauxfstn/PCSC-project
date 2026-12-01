cmake_minimum_required(VERSION 3.14)
project(PCSCProject CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Eigen (cours, semaine 8) ------------------------------------------------
# On utilise Eigen s'il est installé ; sinon CMake le télécharge au premier
# chargement (il faut internet). La version est fixée avec GIT_TAG.
find_package(Eigen3 3.3 QUIET NO_MODULE)
if(NOT TARGET Eigen3::Eigen)
    include(FetchContent)
    set(BUILD_TESTING OFF CACHE BOOL "" FORCE) # pas les tests internes d'Eigen
    FetchContent_Declare(Eigen
        GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
        GIT_TAG 3.4.0
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(Eigen)
endif()

# --- Bibliothèque : tout le code sauf main -----------------------------------
add_library(rootfinding
    src/Function.cpp
    src/IterativeRootFinder.cpp
    src/Bisection.cpp
    src/Newton.cpp
    src/ModifiedNewton.cpp
    src/Chord.cpp
    src/FixedPoint.cpp
    src/AitkenFixedPoint.cpp
    src/Config.cpp
    src/FunctionLibrary.cpp
    src/SolverFactory.cpp
    src/ResultWriter.cpp)
target_include_directories(rootfinding PUBLIC include)
target_link_libraries(rootfinding PUBLIC Eigen3::Eigen)
if(NOT MSVC)
    target_compile_options(rootfinding PRIVATE -Wall -Wextra -Wpedantic)
endif()

# --- Exécutable central -------------------------------------------------------
add_executable(solver src/main.cpp)
target_link_libraries(solver PRIVATE rootfinding)

# --- Tests ----------------------------------------------------------------------
enable_testing()
add_subdirectory(tests)
