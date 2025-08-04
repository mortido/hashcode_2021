cmake_minimum_required (VERSION 3.1)
set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Choose the build type")

project(hashcode_ya)

if(UNIX AND NOT APPLE)
    set(LINUX TRUE)
endif()

if (LINUX)
  set(Boost_USE_STATIC_LIBS OFF)  # only find static libs
  set(Boost_USE_DEBUG_LIBS OFF) # ignore debug libs and
  set(Boost_USE_RELEASE_LIBS ON)  # only find release libs
  set(Boost_USE_MULTITHREADED ON)
  set(Boost_USE_STATIC_RUNTIME OFF)
  find_package(Boost REQUIRED)
  find_library(BOOST_STACKTRACE_BACKTRACE_LIBRARY NAMES boost_stacktrace_backtrace)
endif()

if (DEFINED ENV{MORTIDO})
  SET(CMAKE_C_COMPILER /usr/local/bin/gcc-10)
  SET(CMAKE_CXX_COMPILER /usr/local/bin/g++-10)
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fopenmp")
else()
  SET(CMAKE_C_COMPILER /usr/bin/gcc)
  SET(CMAKE_CXX_COMPILER /usr/bin/g++)
endif()

if (LINUX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wno-sign-compare -fopenmp -pthread -ldl -fopenmp -g1")
else()
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wno-sign-compare -pthread -g1")
endif()

set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -DDEBUG -O0")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(${Boost_INCLUDE_DIRS})
add_executable(binary src/main.cpp src/stacktrace.cpp)
if (LINUX)
  target_compile_definitions(binary PRIVATE BOOST_STACKTRACE_USE_BACKTRACE)
  target_link_libraries(binary ${Boost_LIBRARIES} PRIVATE dl boost_stacktrace_backtrace backtrace)
else()
  target_link_libraries(binary PRIVATE dl)
endif()

add_custom_target(create_zip ALL COMMAND ${CMAKE_COMMAND} -E tar cvf ${PROJECT_SOURCE_DIR}/data/solution.zip --format=zip ${PROJECT_SOURCE_DIR}/**/*.cpp ${PROJECT_SOURCE_DIR}/**/*.h ${PROJECT_SOURCE_DIR}/CMakeLists.txt)
