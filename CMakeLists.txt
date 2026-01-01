# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 1.5.1)
set(toolchainVersion 13_2_Rel1)
set(picotoolVersion 2.0.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico CACHE STRING "Board type")

cmake_minimum_required(VERSION 3.13)

# Caminho do SDK
set(PICO_SDK_PATH "$ENV{PICO_SDK_PATH}" CACHE PATH "Path to Pico SDK")

# IMPORTA o SDK ANTES do 'project()'
include(${PICO_SDK_PATH}/external/pico_sdk_import.cmake)

# Define o projeto
project(celula_de_carga C CXX ASM)

# Inicializa o SDK
pico_sdk_init()

# Cria o executável com seu código
add_executable(celula_de_carga
    celula_de_carga.c
)

# Linka com stdlib e outros componentes
target_link_libraries(celula_de_carga pico_stdlib)

# Ativa saída USB e UART
pico_enable_stdio_usb(celula_de_carga 1)
pico_enable_stdio_uart(celula_de_carga 0)

# Gera .uf2, .bin, etc
pico_add_extra_outputs(celula_de_carga)
