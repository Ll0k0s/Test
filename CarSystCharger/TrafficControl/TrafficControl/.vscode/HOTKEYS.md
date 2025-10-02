# Горячие клавиши для проекта TrafficControl

## Настройка горячих клавиш

Чтобы настроить горячие клавиши:

1. Нажмите `Ctrl+K Ctrl+S` (откроется редактор клавиш)
2. Нажмите на иконку файла в правом верхнем углу (откроется keybindings.json)
3. Добавьте следующие строки:

```json
[
    {
        "key": "ctrl+alt+b",
        "command": "workbench.action.tasks.runTask",
        "args": "Build TrafficControl"
    },
    {
        "key": "ctrl+alt+u",
        "command": "workbench.action.tasks.runTask",
        "args": "Upload to Device"
    }
]
```

## Быстрый способ (без настройки горячих клавиш)

- **Компиляция**: `Ctrl+Shift+B` (стандартная сборка)
- **Прошивка**: `Ctrl+Shift+P` → введите "Run Task" → выберите "Upload to Device"

## Задачи проекта

- **Build TrafficControl** - компиляция проекта
- **Clean TrafficControl** - очистка проекта
- **Upload to Device** - компиляция + загрузка прошивки в ATmega328PB через Atmel-ICE
