#минимальная версия CMake для корректной работы - 3.21
cmake_minimum_required(VERSION 3.21) 
project(mailgw VERSION 0.1.0 LANGUAGES CXX)

#включаем требования к минимальному стандарту языка. Сборка упадет, 
#если установленный компилятор данный стандарт не поддерживает. Кроме
#того, запрещаем нестандартные расширения компиляторов, чтобы код
#оставался переносимым
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED_ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#Встроенный модуль CMake для скачивания и подключения внешних 
#зависимостей на этапе конфигурации
include(FetchContent)

#включаем генерацию файла compile_commands.json в каталоге сборки. Он
#используется различными IDE (VSCode, Kate LSP, clangd) и нужен для
#того, чтобы эти IDE правильно понимали пути к заголовкам и флаги
#компиляции
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#включаем строгие предупреждения компилятора (GCC/CLang) для всех
#целей проекта (базовые, дополнительные и строгое соответствие 
#стандарту C++
add_compile_options(-Wall -Wextra -Wpedantic)

#==СБОРКА ЯДРА И ОСНОВНОГО ВЫПОЛНЯЕМОГО ФАЙЛА

#создаем цель для статической библиотеки ядра, в ней сосредоточена
#основная логика. Нужно для того, чтобы не компилировать одни и те же
#файлы дважды - для программы и тестов
add_library(mailgw_core STATIC
	src/HeaderParser.cpp
)
#указываем, где лежат includes для библиотеки. 
#деректива PUBLIC означает, что заголовочные файлы нужны как самой
#библиотеке, так и всем целям, к которым она будет прилинкована 
target_include_directories(mailgw_core PUBLIC include)

#создаем цель для основного исполняемого файла программы
add_executable(mailgw src/main.cpp)
#линкуем к ней нашу статическую библиотеку. Директива PRIVATE означает,
#что это внутренняя зависимость самого исполняемого файла и дальше 
#никому это не попадет
target_link_libraries(mailgw PRIVATE mailgw_core)

#==ПОДКЛЮЧАЕМ ТЕСТОВЫЙ ФРЕЙМФОРК (Doctest)
#создаем переменную-опцию, включающую тесты. Для релизной сборки в 
#Docker-образе её можно будет выключить флагом -DBUILD_TESTING=OFF, 
#чтобы не качать и не собирать тесты
option(BUILD_TESTING "Build unit tests" ON)
if(BUILD_TESTING)
	#включаем встронную в CMake подсистему запусков тестов 
	enable_testing()
	#настраиваем внешнюю зависимость doctest
	FetchContent_Declare(
		doctest
		GIT_REPOSITORY https://github.com/doctest/doctest.git
		GIT_TAG v2.4.11
	)
	FetchContent_MakeAvailable(doctest)
	
	#создаем отдельную цель исполняемого файла для тестов и линкуем к 
	#нему нашу библиотеку ядра и фреймфорк doctest
	add_executable(unit_tests
		tests/test_header_parser.cpp
	)
	target_link_libraries(unit_tests PRIVATE mailgw_core doctest::doctest)
	
	#подгружаем вспомогательный скрипт из репозитория doctest
	include(${doctest_SOURCE_DIR}/scripts/cmake/doctest.cmake)
	#запускаем тесты
	doctest_discover_tests(unit_tests)
endif()
