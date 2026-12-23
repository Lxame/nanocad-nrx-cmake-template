# nanoCAD NRX CMake Template

Минимальный шаблон проекта C++ для создания NRX-приложений под платформу nanoCAD с использованием CMake.

## Требования

- **nanoCAD x64 + SDK** (работает для актуальной версии 26.0.7714.4962.8915)
- **Visual Studio 2022** с компонентами *Разработка классических приложений на C++* и **MFC для x64** (рекомендуется тулсет `v142`)
- **Qt 5.15 (msvc2019_64)** — для сборки с Qt (включена по умолчанию; можно отключить через `-DNRX_USE_QT=OFF`)
- **CMake** версии `3.20` и выше

## Настройка окружения

Задайте переменные среды:

- `NCadSDK` — путь к папке SDK nanoCAD, например:
  ```text
  C:\Program Files\Nanosoft\nanoCAD x64 26.0\SDK
  ```
- `QtRoot` — путь к x64-сборке Qt 5.15 (как в `SDK\include\Qt\qt.props`), например:
  ```text
  C:\Qt\5.15.18\msvc2019_64
  ```

При необходимости оба пути можно переопределить при конфигурации флагами `-DNCadSDK=...` и `-DQtRoot=...`.

## Опции CMake

- `-DNRX_USE_QT=ON|OFF` (по умолчанию `ON`) — включает Qt5 (`Core`, `Gui`, `Widgets`, `Xml`, `WinExtras`, `hostQt.lib`), `AUTOMOC`/`AUTOUIC`/`AUTORCC` и принудительную линковку с релизными библиотеками Qt5 даже в `Debug` (под рантайм nanoCAD).
- `-DNRX_USE_MFC=ON|OFF` (по умолчанию `ON`) — при `OFF` отключает MFC и определяет `HOST_NO_MFC` (как в примере `HelloQt` из SDK).

## Сборка

1. Для обычной сборки (Debug): `build.bat`
2. Для сборки Release (с тулсетом `v142`): `build_release.bat`
3. Для чистой сборки: `clean_build.bat`

Готовый модуль `NRXTemplate.nrx` появится в `build/Debug/` или `build/Release/`.

## Запуск в nanoCAD

1. Запустите nanoCAD и выполните команду `APPLOAD`.
2. Загрузите собранный файл `NRXTemplate.nrx`.
3. Доступные команды:
   - `HELLONRX` — выводит `Hello, NRX!` в командную строку nanoCAD.
   - `HELLOQTMODALDLG` — открывает модальное окно `QMessageBox` через `QWinWidget` *(при `NRX_USE_QT=ON`)*.
   - `HELLOQTPALETTE` — открывает/скрывает док-панель `QNcPaletteSet` с виджетом из `HelloQtChild.ui` *(при `NRX_USE_QT=ON`)*.
   - `QCALLMYFIRSTDIALOG` — открывает диалог `QNcUiBaseDialog` с выбором точки на чертеже *(при `NRX_USE_QT=ON`)*.

## Структура проекта

- `CMakeLists.txt` — конфигурация сборки NRX-библиотеки (x64, релизный CRT `/MD`, PCH, MFC, Qt5 `AUTOMOC`/`AUTOUIC`/`AUTORCC`, заголовки и библиотеки SDK).
- `src/stdafx.h` — предкомпилируемый заголовок с подключением MFC/WinAPI, `arxHeaders.h` и заголовков Qt.
- `src/HelloNRX.cpp` — точка входа `acrxEntryPoint` и регистрация команд NRX и Qt.
- `src/HelloQtChild.h`, `src/HelloQtChild.cpp`, `src/HelloQtChild.ui` — пример `Q_OBJECT`-виджета и `.ui`-формы для палитры `QNcPaletteSet`.
- `src/MyFirstDialog.h`, `src/MyFirstDialog.cpp` — пример диалога на базе `QNcUiBaseDialog` с взаимодействием с редактором nanoCAD.
