# AVR Arduino Template for VS Code

Эта папка содержит шаблон конфигурации VS Code для проектов AVR/Arduino с Atmel Studio.

## Как использовать:

1. Скопируйте папку `.vscode` в корень вашего нового AVR проекта
2. Откройте файл `.vscode/c_cpp_properties.json` 
3. Исправьте пути если нужно (обычно они универсальные)
4. Откройте проект в VS Code

## Что включено:

### ✅ IntelliSense
- Правильная подсветка Arduino кода
- Автодополнение для Serial, pinMode, digitalWrite и т.д.
- Stub файл для глобальных Arduino объектов

### ✅ Компиляция
- `Ctrl+Shift+B` - компиляция проекта
- Задача "Build TrafficControl"
- Задача "Clean TrafficControl"

### ✅ Прошивка
- Задача "Upload to Device" - компиляция + загрузка через Atmel-ICE

### ✅ Обработка ошибок
- Ошибки компиляции автоматически появляются в панели "ПРОБЛЕМЫ"
- Можно кликать на ошибку для перехода к коду

## Файлы конфигурации:

- `c_cpp_properties.json` - настройки IntelliSense
- `tasks.json` - задачи для компиляции и прошивки
- `settings.json` - настройки C++ расширения
- `arduino_stubs.h` - объявления Arduino объектов для IntelliSense

## Что нужно изменить в новом проекте:

### В `tasks.json`:
1. Измените метки задач (замените "TrafficControl" на имя вашего проекта)
2. Измените пути к .hex файлу
3. Если другой микроконтроллер - измените `-d atmega328pb`

### В `c_cpp_properties.json`:
Обычно ничего менять не нужно, пути универсальные!

## Дополнительные микроконтроллеры:

Если используете другой чип (не ATmega328PB), измените в:
- `c_cpp_properties.json`: define `__AVR_ATmega328PB__` на ваш чип
- `tasks.json`: `-d atmega328pb` на ваш чип

Готово! 🚀
