# FIXED

Исправленные дефекты. Номера соответствуют записям, которые были заведены в `BUGS.md`.

---

### BUG-10. Неограниченный `vsprintf` в VCP и TCP

**Файлы:**
- `sources/Device54/src/Hardware/VCP.cpp`;
- `sources/Device54/src/LAN/LTCP.cpp`;
- `sources/libs/VS/stdarg.h` (заглушка для VS_KEIL).

**Было:** `VCP::SendStringAsynch()`, `VCP::SendStringAsynchRAW()`, `TCP::SendString()` и `TCP::SendStringRAW()` форматировали данные через `vsprintf()` в статический `char buffer[200]` без ограничения длины. В вариантах с переводом строки дополнительно выполнялся `strcat(buffer, "\r\n")`.

**Исправление:**
- `vsprintf()` заменён на `vsnprintf()` с передачей размера буфера;
- перевод строки добавляется вручную только при наличии места, длина ограничивается `bufferSize - 3`;
- буфер завершается нулём, передаётся фактическая длина;
- в оба файла явно добавлен `#include <stdio.h>`;
- в заглушку `sources/libs/VS/stdarg.h` добавлен пустой макрос `vsnprintf` для сборки VS_KEIL.

**Проверка:** сборки Keil ARMCC 5.06 (`sources/scripts/keil/assembly.bat build device`) и VS_KEIL/MSVC (`sources/scripts/vs_keil/assembly.bat full`) проходят без ошибок и предупреждений.

---

### BUG-13. Нулевой `ds` в `RequestBytesForChannel`

**Файл:** `sources/Device54/src/Settings/SettingsMemory.cpp`.

**Было:** в ветке `ds == nullptr` вызывался `NUM_BYTES(ds)`, то есть `ds->BytesInChannel()` через нулевой указатель.

**Исправление:** используется `NUM_BYTES_SET`, который берёт размер из текущих настроек.

**Проверка:** эмулятор больше не падает в `DataSettings::BytesInChannel()` при старте.

---

### BUG-38. Неверная форма `TypeWave_Triangle`, частота `WarnBeepBad` и флаг предупреждений

**Файл:** `sources/libs/common/Hardware/Sound.cpp`.

**Было:** `CalculateTriangle()` выдавал пилу (`i / (POINTS_IN_PERIOD_SOUND - 1)`) с разрывом на границе периода. `WarnBeepBad()` использовал 5000 Гц — высокий резкий квадрат. `WarnBeepGood()` не выставлял `soundWarnIsBeep`, поэтому звук мог прерываться другими сигналами; `WarnBeepBad()` выставлял флаг безусловно, и при выключенном звуке он оставался установленным.

**Исправление:** треугольник формируется симметрично (0 → 1 → 0) через `fabsf()`; `WarnBeepBad()` возвращён на 500 Гц; оба предупреждения выставляют `soundWarnIsBeep` только если звук действительно запущен (`isBeep`).

**Проверка:** требует проверки звучания на приборе.

---

## Сборка VS_GUI и эмулятор

- `sources/scripts/vs_gui/assembly.bat` — MSBuild ищется через `vswhere.exe`, как в `vs_keil`.
- `sources/VS/Device/CMakeLists.txt` — имена wxWidgets обновлены с 3.2 на установленные 3.3.1.
- `sources/VS/Device/src/Hardware/VCP_win.cpp`, `sources/VS/Device/src/LAN/LTCP_win.cpp` — реализованы RAW-функции; SCPI-ответы форматируются и выводятся в окно `SCPI` (RAW-поток буферизуется до перевода строки).
- `sources/Device54/src/SCPI/SCPI.h` — в GUI-сборке `SCPI_SEND` использует один приёмник, чтобы ответы не дублировались через VCP и TCP.
- `sources/Device54/src/Hardware/FSMC.h`, `sources/VS/Device/src/Hardware/FSMC_win.cpp` — для GUI `ADDR_BANK` направлен на выделенный буфер внешнего ОЗУ (4 МБ) вместо недоступного `0x60000000`.
- `sources/VS/Device/src/GUI/Application.cpp` — `background.bmp` загружается из каталога рядом с exe; убрано неиспользуемое преобразование `ConvertToImage()`, которое роняло окно при первой отрисовке.
- `sources/VS/Device/src/GUI/Painter_win.cpp` — `bitmapScreen` создаётся лениво, после инициализации wxWidgets.
- `sources/VS/Device/CMakeLists.txt` — `background.bmp` копируется в каталог сборки после линковки.

**Проверка:** `sources/scripts/vs_gui/assembly.bat full` собирается; эмулятор запускается, фон отображается, SCPI-команда `*IDN?` возвращает ответ в консоль.

Дата: 2026-12-14.