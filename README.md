# nanoCAD NRX CMake Template

Минимальный шаблон проекта C++ для создания NRX-приложений под платформу nanoCAD с использованием CMake.

## Требования

- **nanoCAD x64 + SDK** (работает для актуальной версии 26.0.7714.4962.8915)
- **Visual Studio 2022** с компонентами *Разработка классических приложений на C++* и **MFC для x64** (рекомендуется тулсет `v142`)
- **CMake** версии `3.20` и выше

## Настройка окружения

Задайте переменную среды `NCadSDK`, указывающую на папку SDK nanoCAD, например:

```text
C:\Program Files\Nanosoft\nanoCAD x64 26.0\SDK
```

При необходимости путь можно переопределить при конфигурации флагом `-DNCadSDK=...`.

## Сборка

1. Для обычной сборки (Debug): build.bat
2. Для сборки Release (с тулсетом `v142`): build_release.bat
3. Для чистой сборки: build_clean.bat

Готовый модуль `NRXTemplate.nrx` появится в `build/Debug/` или `build/Release/`.

## Запуск в nanoCAD

1. Запустите nanoCAD и выполните команду `APPLOAD`.
2. Загрузите собранный файл `NRXTemplate.nrx`.
3. В командной строке nanoCAD введите `HELLONRX` — в консоль выведется `Hello, NRX!`.

## Структура проекта

- `CMakeLists.txt` — конфигурация сборки NRX-библиотеки (x64, MFC DLL, релизный CRT `/MD`, PCH, подключение заголовков и библиотек SDK).
- `src/stdafx.h` — предкомпилируемый заголовок с подключением MFC и `arxHeaders.h`.
- `src/HelloNRX.cpp` — точка входа `acrxEntryPoint` и пример регистрации команды `HELLONRX`.
