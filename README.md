# SEC5 — проверка заголовков C++

Утилита читает один исходный файл, извлекает имена заголовков из директив
`#include` и сравнивает их с разрешённым списком. Проект использует C++17,
CMake и GoogleTest.

## Сборка и тесты

Нужны CMake 3.14 или новее и компилятор с поддержкой C++17.
При первой настройке `FetchContent` загружает с GitHub 

Из корня проекта выполните команды:

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```
Также  тесты можно запустить и напрямую через: `./build/sec5_tests`.

## Запуск

```sh
./build/sec5 list examples/sample.cpp
./build/sec5 check examples/sample.cpp examples/allowed.txt
```

Команда `list` печатает имена без повторов в порядке первого появления.

```text
iostream
vector
```

Для записи списка в файл можно перенаправить вывод команды.

```sh
./build/sec5 list examples/sample.cpp > headers.txt
```

Формат списка разрешений — одно имя на строку без кавычек и угловых
скобок.

В [allowed.txt](examples/allowed.txt) разрешён только `iostream`.
Команда `check` сообщает о подключении `vector` в строке 2 и возвращает код `1`.

```text
examples/sample.cpp:2: header not allowed: vector
```

Код завершения `0` означает успешную работу, `1` — найдены заголовки вне
списка, `2` — неправильная команда или ошибка открытия файла. В режиме
`check` выводится каждое нарушение, даже если имя уже встречалось.

## Как работает код

В [main.cpp](src/main.cpp) программа проверяет аргументы, открывает файлы
и выводит результат. В [includes.hpp](include/includes.hpp) объявлены
структура `Include` (имя заголовка и номер строки), тип `AllowedHeaders`
(`std::unordered_set<std::string>`) и шесть функций из [includes.cpp](src/includes.cpp).

| Функция | Что делает |
|---|---|
| `readIncludes` | Читает исходник через `std::getline` и сохраняет каждое подключение с номером строки. |
| `withoutComments` | Удаляет комментарии. Флаг `inBlockComment` сохраняется между строками. |
| `headerName` | Проверяет знак `#` и слово `include`, затем извлекает имя между `<…>` или `"…"`. |
| `trim` | Убирает пробельные символы по краям строки. |
| `readAllowedHeaders` | Читает список разрешений и добавляет непустые имена в множество. |
| `findForbidden` | Отбирает все подключения, для которых `allowed.count(include.name) == 0`. |
