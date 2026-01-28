cmake_minimum_required(VERSION 3.16)
project(fem_elasticity VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(FEM_WARNINGS_AS_ERRORS "Treat warnings as errors" ON)

add_library(fem
  src/mesh/Mesh.cpp
  src/mesh/GmshReader.cpp

  src/elements/Tri3.cpp
  src/materials/LinearElastic.cpp

  src/assembly/Assembler.cpp
  src/bc/BoundaryCondition.cpp

  src/solver/SparseMatrix.cpp
  src/solver/CGSolver.cpp
  src/solver/LinearSystem.cpp

  src/post/StressRecovery.cpp
  src/post/VTKWriter.cpp
  
  src/common/Utilities.cpp

)

target_include_directories(fem PUBLIC include)

if (MSVC)
  target_compile_options(fem PRIVATE /W4)
  if (FEM_WARNINGS_AS_ERRORS)
    target_compile_options(fem PRIVATE /WX)
  endif()
else()
  target_compile_options(fem PRIVATE -Wall -Wextra -Wpedantic)
  if (FEM_WARNINGS_AS_ERRORS)
    target_compile_options(fem PRIVATE -Werror)
  endif()
endif()

add_executable(fem_run src/main.cpp)
target_link_libraries(fem_run PRIVATE fem)

add_executable(patch_test examples/patch_test/patch_test.cpp)
target_link_libraries(patch_test PRIVATE fem)

add_executable(cantilever examples/cantilever/cantilever.cpp)
target_link_libraries(cantilever PRIVATE fem)

enable_testing()
add_executable(test_patch tests/test_patch.cpp)
target_link_libraries(test_patch PRIVATE fem)
add_test(NAME patch COMMAND test_patch)
