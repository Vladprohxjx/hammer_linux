cmake_minimum_required(VERSION 3.20)
project(hammer_sdl3_shell LANGUAGES CXX)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
  message(FATAL_ERROR "The SDL3 platform shell currently targets Linux.")
endif()

find_package(SDL3 3.2 CONFIG REQUIRED)

add_executable(hammer_sdl3_shell
  main.cpp
)

target_compile_features(hammer_sdl3_shell PRIVATE cxx_std_17)
target_link_libraries(hammer_sdl3_shell PRIVATE SDL3::SDL3)

include(GNUInstallDirs)
install(TARGETS hammer_sdl3_shell
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
