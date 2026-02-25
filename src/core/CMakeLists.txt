# Создаем статическую библиотеку core_lib из наших исходников
add_library(core_lib STATIC
    RungeKutta4.h
    RungeKutta4.cpp
    Tasks.h
    Tasks.cpp
)

# Указываем, что все, кто линкует эту библиотеку, 
# должны искать заголовочные файлы в текущей папке (src/core).
# Благодаря PUBLIC, нам не придется писать в GUI длинные пути 
# типа #include "../core/RungeKutta4.h", хватит просто #include "RungeKutta4.h"
target_include_directories(core_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Для ядра нам достаточно стандартной библиотеки C++,
# поэтому никакие зависимости от Qt сюда не добавляем.