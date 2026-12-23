cmake_minimum_required(VERSION 3.25)
project(sps-hra LANGUAGES C CXX)   # C je tam kvůli gladu, ten je napsaný v C

# Přepínač pro AddressSanitizer. Zapíná ho preset "debug" (SPS_ASAN=ON).
option(SPS_ASAN "Zapnout AddressSanitizer" OFF)

# Knihovny z Fedory (balíčky SDL3-devel a glm-devel)
find_package(SDL3 REQUIRED CONFIG)
find_package(glm REQUIRED CONFIG)

# glad: malá knihovna z jednoho .c souboru
add_library(glad STATIC external/glad/src/gl.c)
target_include_directories(glad PUBLIC external/glad/include)

# Náš program
add_executable(sps-hra src/main.cpp src/engine/Window.cpp
        src/engine/Shader.h
        src/engine/Shader.cpp)
target_include_directories(sps-hra PRIVATE src)
target_compile_features(sps-hra PRIVATE cxx_std_20)
set_target_properties(sps-hra PROPERTIES CXX_EXTENSIONS OFF)
# Absolutní cesta k assets/, aby hra šla spustit z libovolné složky
target_compile_definitions(sps-hra PRIVATE ASSETS_DIR="${CMAKE_SOURCE_DIR}/assets")
target_link_libraries(sps-hra PRIVATE SDL3::SDL3 glm::glm glad)

# Varování jen pro náš kód, ne pro glad
target_compile_options(sps-hra PRIVATE -Wall -Wextra -Wpedantic)

# AddressSanitizer: přepínač je potřeba při překladu i při linkování
if(SPS_ASAN)
  target_compile_options(sps-hra PRIVATE -fsanitize=address -fno-omit-frame-pointer)
  target_link_options(sps-hra PRIVATE -fsanitize=address)
endif()
