# ColibriTest

Клиент–серверное приложение на **Qt 6.5.2** / C++17: GUI-сервер управляет устройствами, консольный клиент шлёт JSON-телеметрию по TCP.

## Состав

| Цель | Описание |
|------|----------|
| `colibri-server` | GUI: клиенты, данные, event log, Start/Stop, пороги (Settings) |
| `colibri-client` | Консоль: подключение к `127.0.0.1:12345`, reconnect 5 с, телеметрия |
| `colibri-shared` | Общий JSON-протокол (строка = объект + `\n`) |

Структура репозитория: `server/`, `client/`, `shared/`, `docs/`, `dist/`.

**Готовая сборка (без Qt Creator):** `dist/windows-mingw64-release/` — портативный Release: `server/colibri-server.exe` и `client/colibri-client.exe` вместе с нужными Qt/MinGW DLL. Сначала сервер, потом клиент(ы).

## Требования

- CMake **≥ 3.21**
- Компилятор с C++17 (MSVC / GCC / Clang)
- **Qt 6.5.2** — модули: Core, Gui, Widgets, Network

На Windows удобно поставить Qt через [Qt Online Installer](https://www.qt.io/download) (компонент 6.5.2 + соответствующий MSVC kit).

## Сборка

Из корня репозитория:

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH=<путь_к_Qt6.5.2>
cmake --build build --config Release
```

Примеры `CMAKE_PREFIX_PATH`:

- Windows MSVC: `C:/Qt/6.5.2/msvc2019_64`
- Linux: `/opt/Qt/6.5.2/gcc_64`
- macOS: `~/Qt/6.5.2/macos`

Бинарники (типично):

- `build/server/Release/colibri-server` (или `build/server/colibri-server`)
- `build/client/Release/colibri-client`

На Windows после сборки для server/client вызывается `windeployqt`, чтобы подтянуть Qt DLL рядом с exe.

### Пересборка `dist/` (при необходимости)

```bash
cmake -S . -B build-release -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=E:/Qt/6.5.2/mingw_64
cmake --build build-release -j
# скопировать из build-release/server и build-release/client только exe + dll + plugins → dist/windows-mingw64-release/
```

### Qt Creator

1. Open `CMakeLists.txt` в корне.
2. Kit с Qt 6.5.2.
3. Build → Run `colibri-server`, отдельно `colibri-client`.

## Запуск

Из `dist/windows-mingw64-release/` или из своей сборки:

1. Запустить **сервер** (`colibri-server`).
2. Запустить один или несколько **клиентов** (`colibri-client`).
3. На сервере нажать **Start** — клиенты начинают слать `NetworkMetrics` / `DeviceStatus` / `Log`.
4. **Stop** — остановка телеметрии.
5. Меню **Settings → Thresholds** — пороги; превышения пишутся в event log.

Порт по умолчанию: **12345** (localhost).

## Кратко об архитектуре

- Серверная логика (сокеты, клиенты, разбор JSON) в **отдельном `QThread`**; GUI обновляется сигналами.
- Пороги хранятся в `QSettings`, доступ к ним с GUI и worker защищён `QMutex`.
- Некорректный JSON и connect/disconnect попадают в event log.

Подробности протокола и сценариев: `docs/`.
