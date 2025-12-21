# HTTP Calculator Server (C++)

Микросервис на C++, который принимает математические выражения через HTTP POST запросы, вычисляет их и возвращает результат в формате JSON. Проект настроен для работы в изолированном Docker-контейнере.

## 🚀 Особенности
- Поддержка арифметических операций: `+`, `-`, `*`, `/`.
- Поддержка приоритетов (скобки `()`).
- JSON API (команды `echo` и `exp`).
- Полная изоляция среды разработки через Docker.

## 🛠 Требования
1. **Docker Desktop** (с движком WSL 2).
2. **Visual Studio Code** + расширение **Dev Containers**.

## 📦 Быстрый старт (VS Code Dev Containers)

1. Откройте папку проекта в VS Code.
2. Нажмите на синий квадрат в левом нижнем углу и выберите **"Reopen in Container"**.
3. Дождитесь сборки образа (установятся `GCC`, `CMake`, `OpenSSL`).
4. При сборке контейнера должны скачаться необходимые библиотеки `httplib.h`, `json.hpp`
5. Соберите проект:
   ```bash-
   mkdir -p build_linux && cd build_linux
   cmake ..
   make
   ./CalculatorServer
   ```

## 🔌 Использование (Примеры запросов)

Сервер слушает порт `8080`. Для тестирования из Windows (PowerShell) используйте следующие команды:

### 1. Проверка команды Echo
Использование переменной `$json` помогает избежать проблем с кавычками в PowerShell:
```powershell
Invoke-RestMethod -Uri http://localhost:8080/calculate -Method Post -ContentType "application/json" -Body '{"cmd": "echo"}'
```
**Ожидаемый ответ:** `{"res":"echo"}`

### 2. Вычисление выражения
```powershell
Invoke-RestMethod -Uri http://localhost:8080/calculate -Method Post -ContentType "application/json" -Body '{"exp": "(2 + 3) * 4"}'
```
**Ожидаемый ответ:** `{"res":20.0}`

## 🏗 Структура проекта
- `CalculatorServer.cpp` — основной код сервера и логика вычислений.
- `CMakeLists.txt` — конфигурация сборки проекта.
- `Dockerfile` — описание Linux-окружения (Ubuntu 22.04).
- `.devcontainer/` — настройки интеграции VS Code с Docker.
- `httplib.h` / `json.hpp` — сторонние библиотеки (header-only).
