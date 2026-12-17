# Состояние проекта mailgw

## Сделано
- Создана базовая структура каталогов (`src`, `include`, `tests`, `scripts`).
- Настроен `CMakeLists.txt` (стандарт C++20, ядро `mailgw_core`, бинарник `mailgw`, подключение Doctest через `FetchContent`).
- Настроен 4-уровневый `CMakePresets.json` (`dev`, `debug` с ASan/UBSan, `release`, `package`).
- Спроектирован интерфейс `include/HeaderParser.hpp` (`Header`, `ParsedHeaders`, `parse_mail_headers`), добавлены заглушки и первый тест-заглушка.

## Стоп-точка
- Каркас успешно компилируется и проходит `ctest --preset debug`, парсер возвращает `std::nullopt`.

## Первый шаг на 10 минут
- Написать unit-тесты в `tests/test_header_parser.cpp` (базовые заголовки, поиск `get()` без учета регистра, расчет `body_offset`) и реализовать базовый парсинг в `src/HeaderParser.cpp`.
