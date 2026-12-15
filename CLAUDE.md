# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

- Скрипты и временные файлы создавай в каталоге ./temp
- Новые баги должны заноситсья в BUGS.md (со сквозной нумерацией, без повторов номеров), пофикшенные - в FIXED.md
- Окружение для сборки c Visual Studio - sources/scripts/promt.bat
- Компилировать и собирать ничего не нужно - я буду делать это сам

## Что это за проект

ПО цифрового запоминающего осциллографа С8-54 (МНИПИ). Репозиторий содержит прошивки четырёх контроллеров и два настольных приложения:

| Каталог | Назначение | Инструменты |
| --- | --- | --- |
| `sources/Device54` | Основная прошивка STM32F437ZIT6, стартует с `0x08020000` | Keil MDK, ARM Compiler 5.06 (`ARMCC`), C++ |
| `sources/Loader54` | Загрузчик STM32F437, стартует с `0x08000000` | Keil MDK, ARMCLANG 6.23 |
| `sources/Display` | Прошивка контроллера дисплея PIC24FJ256DA210 | MPLAB IDE 8.92 + XC16 1.31 |
| `sources/Panel` | Прошивка клавиатуры/энкодеров PIC18F2515 | MPLAB IDE 8.92 + CCS C v5.112 |
| `sources/VS/Device` | Эмулятор прибора на Windows (wxWidgets 3.3.1) | Visual Studio 2022, Win32 |
| `sources/VS/ControlPanel` | C# WinForms-пульт, декодирует поток отрисовки по COM/TCP | .NET Framework 4.6.1 |
| `sources/libs` | Общий код `common/`, вендоренный STM32Cube F4, заглушки для MSVC | — |
| `sources/scripts` | bat-скрипты сборки | cmd.exe |
| `bin/<дата>` | Готовые hex: `Device54`, `Loader54`, `Display54`, `Panel54` | ST-Link Utility 4.6 / MPLAB 8.92 |

`doc/` и `images/` — документация и ресурсы, `soft/` — разбитые на части установщики инструментов, `archive.zip` — архив. В сборке они не участвуют.

## Сборка

### Основная прошивка и загрузчик (Keil)

Скрипты запускать из их каталога в `cmd.exe`. Путь к `UV4.exe` зашит в `sources/scripts/keil/assembly.bat` (`c:\Keil_v5\UV4\UV4`).

```bat
cd sources\scripts\keil
assembly.bat build   device      :: собрать Device54
assembly.bat build   loader      :: собрать Loader54
assembly.bat rebuild all         :: очистить и собрать оба
assembly.bat build load device   :: собрать и загрузить через программатор Keil
assembly.bat load    all
```

Открыть workspace: `sources\scripts\keil\edit.bat` (или `sources\S8-54.uvmpw`).
Результат Device54: `sources/Device54/Objects/Device.axf`, hex и `S8-54.bin`. `S8-54.bin` создаётся post-build-командой `fromelf` и является файлом обновления для загрузчика (в `.uvprojx` путь к `fromelf.exe` может быть привязан к конкретной машине).

### Windows-сборки (без железа)

CMake-проекты (wxWidgets, эмулятор, `vs_keil`) — Win32/x86, собираются через CMake + Visual Studio 2022 из bat-скриптов.

```bat
:: 1. Один раз (или после обновления wxWidgets) — собрать wxWidgets 3.3.1
cd sources\scripts\ThirdParty
assembly.bat full                :: -> sources\generated\ThirdParty

:: 2. Эмулятор прибора
cd ..\vs_gui
assembly.bat full                :: -> sources\generated\GUI
run.bat                          :: запускает generated\GUI\Device\Debug\S8-54.exe

:: 3. Быстрая проверка компиляции прошивочного кода силами MSVC (без запуска)
cd ..\vs_keil
assembly.bat full                :: Device54 + Loader54 как static lib -> sources\generated\Keil
```

Пульт управления: `sources\scripts\control_panel\edit.bat` открывает `sources\VS\ControlPanel\ControlPanel.sln`; собирается в Visual Studio/MSBuild.

### PIC-прошивки

Отдельных CLI-скриптов нет:

- `sources\Display\Display.mcp` — MPLAB IDE 8.92 + XC16 1.31;
- `sources\Panel\Sev_Relf.mcp` — MPLAB IDE 8.92 + CCS C v5.112.

`Display/Makefile` сгенерирован MPLAB и содержит жёсткие пути к старой версии XC16, для обычной сборки используйте `.mcp`.

### Тесты и документация

Автоматические тесты Device54 встроены в эмулятор: `Инструменты → Тесты`, исходники — `sources/VS/Device/src/Tests`. При ошибке отчёт пишется в `%TEMP%\S8-54_tests.txt` и открывается в Блокноте. `sources/libs/common/Test/tests.txt` — ручной чек-лист; проверка изменений выполняется в эмуляторе и на приборе.

Doxygen-документация (подробные статьи об алгоритмах и форматах хранения):

```bat
cd doc\doxygen
doxygen S8-54.doxy               :: вход: sources/Device54/src + sources/doxy, кодировка CP1251
```

## Архитектура

### Общий слой и варианты сборки

`sources/libs/common` компилируется в Device54, Loader54 и оба Windows-варианта: движок меню, абстракция рисования (`Display/Painter.*`, сетка, цвета, примитивы), таймеры, звук, контролы панели, математика FPGA, утилиты. Каждый проект подключает своё подмножество — списки заданы в `sources/Device54/CMakeLists.txt`, `sources/Loader54/CMakeLists.txt` и `.uvprojx`.

Один и тот же код собирается в четырёх вариантах, различающихся макросами:

- `DEVICE` + `STM32F437xx` + `USE_HAL_DRIVER` — реальная прошивка;
- `GUI` + `DEVICE` — эмулятор: `sources/VS/Device` компилирует исходники Device54 вместе с `sources/libs/VS_GUI/stm32f4xx_hal.*` и заглушками `sources/VS/Device/src/**/*_win.cpp`;
- `VS_KEIL` — нативная MSVC-сборка прошивочного кода для проверки компиляции;
- Keil-варианты: Device54 на ARMCC 5.06 (в `defines.h` есть shim `#define nullptr 0`), Loader54 на ARMCLANG 6.23.

При правке общего кода учитывайте все варианты. Новые файлы в CMake-проектах подхватываются через `file(GLOB ...)` только после повторного `assembly.bat make`; в Keil-проект файл нужно добавить вручную в uVision.

### Запуск и главный цикл

`sources/Device54/src/main.cpp`: `Hardware::Init` → `VCP::Init` → `Settings::Load(false)` → `FPGA::Init`/`OnPressStartStop` → `Display::Init` → `LAN::Init` → `Menu::Init`, далее бесконечный кооперативный цикл: `Timer::StartMultiMeasurement`, `LAN::Update`, `FDrive::Update`, `FPGA::Update`, `Panel::Update`, `Menu::UpdateInput`, `Display::Update`, `SCPI::Update`, `Panel::DisableIfNessessary`.

Эмулятор повторяет ту же последовательность в `sources/VS/Device/src/GUI/Application.cpp`. Общие глобальные флаги и состояния (`gBF`, `gMemory`, `gStateFPGA`) вынесены в `sources/Device54/src/Globals.h` и используются всеми подсистемами через макросы (`FPGA_NEED_AUTO_FIND`, `MENU_IS_SHOWN`, `RECORDING_TO_RAM` и т.п.).

### Меню

Меню табличное. Иерархия классов (`Control`, `Page`, `Button`, `SButton`, `Governor`, `Choice`, ...) — в `sources/libs/common/Menu/MenuItems.h`, исполнение — `Menu.cpp`, `MenuItemsLogic.cpp`, `MenuItemsGraphics.cpp`.

Страницы описаны константными объектами `PageBase` в `sources/Device54/src/Menu/Pages/*.cpp`. Элементы создаются макросами из `sources/libs/common/Menu/MenuItemsDefs.h`: `DEF_PAGE_N`, `DEF_PAGE_SB`, `DEF_BUTTON`, `DEF_CHOICE_N`, `DEF_GOVERNOR`, `DEF_TIME`, `DEF_IP_ADDRESS`, `DEF_MAC_ADDRESS` и др. Каждая страница хранит массив указателей `items`, по которому движок обходит пункты.

Имена `NamePage` (`sources/Device54/src/Menu/MenuPagesNames.h`) индексируют сохраняемые в настройках массивы `menu_PosActItem`/`menu_CurrentSubPage`, поэтому новые страницы добавляйте до `Page_NumPages`, не меняя порядок существующих. Принятые префиксы имён: `b` — Button/SButton, `c` — Choice, `p`/`pp`/`ppp` — Page соответствующего уровня; функции — `Draw`, `IsActive`, `OnChanged`, `OnPress`, `OnRegSet`, `OnDraw` (подробности в `sources/doxy/Page54_05 Меню.h`).

### Настройки и энергонезависимая память

Все настройки — один упакованный класс `Settings` (`#pragma pack(1)`) в `sources/Device54/src/Settings/Settings.h`; значения по умолчанию — `defaultSettings` в `Settings.cpp`. Первый член — `uint16 size`, по нему при загрузке определяется версия структуры.

`FLASHmem` (`sources/Device54/src/Hardware/FLASH.cpp`) хранит структуру в секторе `0x080E0000` ячейками по 1024 байта; после заполнения 128 ячеек сектор стирается и запись начинается заново. Для совместимости со старыми прошивками новые поля можно только дописывать в конец класса (и обновлять `defaultSettings` в том же порядке); переставлять и удалять поля нельзя. «Сброс настроек» вызывает `Settings::Load(true)` и сохраняет калибровочные поля `nrst_*` через `WriteNonResetSettings`.

### Карта flash и загрузчик

| Адрес | Содержимое |
| --- | --- |
| `0x08000000` | загрузчик (сектора 0–4) |
| `0x08020000` | основная программа Device54 (сектора 5–7 по 128 КБ) |
| `0x080E0000` | настройки (сектор 11) |
| `0x08110000` | `ArrayDatas` — таблица адресов сохранённых осциллограмм |
| `0x08120000`–`0x081E0000` | сохранённые осциллограммы |

Загрузчик (`sources/Loader54/src/main.cpp`) ищет на FAT32-флешке `S8-54.bin`, спрашивает подтверждение, стирает сектора 5–7, пишет файл с `0x08020000` и передаёт управление по вектору из `0x08020000 + 4`. Серийный номер хранится в OTP по `0x1FFF7800` (`FLASHmem::OTPmem`). Смещения секторов заданы в `FLASH.cpp`; при изменении размера прошивки проверяйте и `Device54.sct`, и `Loader54.sct`.

### Шина FSMC, сбор данных и отрисовка

STM32 обращается к трём внешним устройствам через FSMC (`sources/Device54/src/Hardware/FSMC.h`):

- `ADDR_CDISPLAY = 0x60080000` — 8-битный мультиплексный порт контроллера дисплея;
- `ADDR_RAM = 0x60200000` — внешнее ОЗУ;
- `ADDR_FPGA = 0x60300000` — регистры/данные ПЛИС.

Поток данных: ПЛИС снимает сигнал → `FPGA::Update` читает данные → `DataStorage`/`Reader` (буферы CCM `inA/inB/outA/outB`, внешнее ОЗУ) → `Utils/ProcessingSignal` (калибровка, масштабирование, измерения) → `Display`/`Painter` формирует команды рисования. Конфигурация аналоговой части и ПЛИС — в `Device54/src/FPGA/*`, математика — `libs/common/FPGA/FPGAMath.*`.

### Протокол дисплея

Проводной протокол — перечисление `Command` в `sources/Device54/src/Display/DisplayTypes.h` и его копии в `sources/Loader54/src/Display/DisplayTypes.h` (копии должны совпадать). Коды: `SET_PALETTE_COLOR`, `SET_COLOR`, `SET_FONT`, `DRAW_TEXT`, `DRAW_LINE`, `FILL_REGION`, `DRAW_SIGNAL_LINES/POINTS`, `RUN_BUFFER`, `LOAD_FONT` и т.д.

Один и тот же поток команд обрабатывают:

- `libs/common/Display/PainterPIC24.cpp` — сериализация в порт дисплея через FSMC (и зеркалирование в USB VCP/TCP для пульта при `DEVICE`);
- `sources/Display/MainDemo.c` — прошивка PIC24, таблица `comArray[]` ставит в соответствие коду команды обработчик и длину;
- `sources/VS/Device/src/GUI/Painter_win.cpp` — отрисовка в `wxMemoryDC` в эмуляторе;
- `sources/VS/ControlPanel/ControlPanel/src/MainForm.cs` — декодирование того же потока в C#-пульте.

Новая или изменённая команда требует синхронной правки всех этих мест, иначе дисплей/эмулятор/пульт разойдутся.

### SCPI

Движок — `sources/Device54/src/SCPI/SCPI.cpp`. Верхнеуровневые команды (`*IDN?`, `*RST`, `RUN`, `STOP`, `KEY`, `GOVERNOR`, `CHANNEL1`, `TIMEBASE`, `TRIGGER`, `DISPLAY`, ...) регистрируются в таблице `SCPI::ParseNewCommand`; команды подсистем — в таблицах внутри `SCPI/Functions/*.cpp`, которые строятся макросами `ENTER_PARSE_FUNC`/`LEAVE_PARSE_FUNC`. Ответы уходят одновременно в USB CDC (`VCP`) и TCP через макрос `SCPI_SEND`. Справочник команд — `Device54/src/SCPI/SCPI.txt`.

### Модель и версия

Версия ПО — `VERSION_SOFTWARE` в `sources/Device54/src/defines.h` (сейчас `"1.3.2"`). Сборки определяют `S8_54`, что даёт надписи «С8-54»; при дополнительно определённом `S8_55` они меняются на «С8-55». `defines.h` требует наличия `S8_54` или `KORNET`, иначе выдаёт `#error`.

## Кодировки и сгенерированные файлы

- Большинство `.h/.cpp/.c` и статей в `sources/doxy` — **Windows-1251**. `Read` показывает русский текст как mojibake и отказывается редактировать такие файлы. Для просмотра используйте `iconv -f cp1251 -t utf-8 <file>`; не перекодируйте файлы целиком в UTF-8 в рамках посторонних правок. Doxygen настроен на `INPUT_ENCODING = CP1251`.
- Файлы C# (`VS/ControlPanel`) — UTF-8 (с BOM).
- `sources/generated/`, `**/Objects*/`, `**/Listings*/`, `**/RTE/`, `**/Debug*/`, `**/bin/`, `**/obj/` — результаты сборки (см. `.gitignore`); не редактировать.
- Шрифты: проекты `.sgfnt` и готовые `.inc` лежат в `sources/fonts`, `sources/Device54/src/Display/Font`, `sources/Loader54/src/Display/font`, `sources/Display/fonts`. `.inc` генерируются Python-конвертерами из `.bin`-экспортов редактора SG Bitmap Font Editor.