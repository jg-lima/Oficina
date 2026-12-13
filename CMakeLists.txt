cmake_minimum_required(VERSION 3.16)
project(oficina LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Desligada (-DOFICINA_GUI=OFF ou make GUI=OFF), o Qt nem e procurado:
# o nucleo e o terminal constroem numa maquina sem Qt.
option(OFICINA_GUI "Constroi o front-end Qt (oficina_gui)" ON)

# o portao da disciplina, valendo para os tres alvos
set(OFICINA_AVISOS
    -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
    -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion
    -Wformat=2 -Werror)

# o nucleo: o dominio, sem Qt e sem terminal
add_library(oficina_lib
    src/veiculo.cpp src/carro_combustao.cpp src/carro_eletrico.cpp src/moto.cpp
    src/placa.cpp src/erros.cpp src/fila_de_servico.cpp src/balcao.cpp)
target_include_directories(oficina_lib PUBLIC include)
target_compile_options(oficina_lib PRIVATE ${OFICINA_AVISOS})

# o front-end de terminal
add_executable(oficina terminal/main.cpp terminal/painel_terminal.cpp)
target_link_libraries(oficina PRIVATE oficina_lib)
target_compile_options(oficina PRIVATE ${OFICINA_AVISOS})

# o front-end Qt: find_package, AUTOMOC e o alvo, todos dentro do if
if(OFICINA_GUI)
    set(CMAKE_AUTOMOC ON)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    add_executable(oficina_gui gui/main.cpp gui/janela_oficina.cpp gui/janela_oficina.hpp)
    # Qt6::Widgets traz os cabecalhos do Qt como de sistema: o portao vale
    # para o nosso codigo, nao para o do Qt
    target_link_libraries(oficina_gui PRIVATE oficina_lib Qt6::Widgets)
    target_compile_options(oficina_gui PRIVATE ${OFICINA_AVISOS})
endif()
