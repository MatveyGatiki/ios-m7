# Работа с проектом на Windows

Практическое руководство: что на этой машине уже работает, что нельзя сделать на Windows в принципе, и как обойти то, что заблокировано песочницей.

Все пути ниже — от корня рабочей папки:

```
C:\Users\Matthew\Documents\deepseek-harness\default-workspace\
├─ .tools\                 инструменты (в git не попадают)
│  ├─ rust\cargo\bin\      Rust 1.100.1 (cargo.exe, rustc.exe)
│  ├─ arm\xpack-arm-none-eabi-gcc-15.2.1-1.1\bin\   ARM-кросс-компилятор
│  ├─ platform-tools\      adb.exe, fastboot.exe
│  └─ probe\               тестовые объекты
├─ ios-m7\                 сам репозиторий
└─ xda\                    сохранённые страницы форума (вне репозитория)
```

## 1. Что на Windows работает полностью

| Задача | Инструмент | Команда |
|---|---|---|
| Git-операции | git 2.52 | `git -C ios-m7 status` |
| Сборка `m7boot` (Rust) | Rust в `.tools` | см. §2 |
| ARM-пейлоады / проверка кода | arm-none-eabi-gcc | см. §3 |
| Телефон по USB | adb / fastboot | см. §4 |
| Загрузка файлов, GitHub API | Node 24 | `node .tools/get.mjs URL файл` |

## 2. Rust: сборка и запуск `m7boot`

В новом окне PowerShell переменные надо задать заново (они не сохраняются между сессиями):

```powershell
$t = "C:\Users\Matthew\Documents\deepseek-harness\default-workspace\.tools"
$env:RUSTUP_HOME = "$t\rust\rustup"
$env:CARGO_HOME  = "$t\rust\cargo"
$env:PATH = "$env:CARGO_HOME\bin;$env:PATH"

cd C:\Users\Matthew\Documents\deepseek-harness\default-workspace\ios-m7\tools\m7boot
cargo test --offline            # 2 теста: SHA-1 и pack→parse
cargo build --offline --release
.\target\release\m7boot.exe help
```

Примеры:

```powershell
# посмотреть реальный boot.img, снятый с телефона
.\target\release\m7boot.exe info C:\temp\boot-stock.img

# собрать образ с нашим kernel и командной строкой
.\target\release\m7boot.exe pack payload.bin boot.img --cmdline "console=ttyHSL0,115200n8 androidboot.hardware=m7"

# распаковать
.\target\release\m7boot.exe unpack boot.img C:\temp\unpacked
```

Важно: `0x80200000` (база), `+0x8000` (kernel), `+0x100` (tags) — это соглашение msm8960, а **не измерение**. Перед любой прошивкой сверьте их с `info` реального `boot-stock.img`; при расхождении правьте константы в `src/main.rs`.

## 3. ARM-код (C, freestanding)

```powershell
$gcc = "C:\Users\Matthew\Documents\deepseek-harness\default-workspace\.tools\arm\xpack-arm-none-eabi-gcc-15.2.1-1.1\bin"
& "$gcc\arm-none-eabi-gcc.exe" -mcpu=cortex-a9 -marm -mfloat-abi=soft -O2 -ffreestanding -nostdlib -c probe.c -o probe.o
& "$gcc\arm-none-eabi-objdump.exe" -d probe.o
```

Проверка, что получился именно ARMv7: в ELF-заголовке `e_machine = 40` (EM_ARM), `e_flags = 0x05000000` (EABI5). Rust для ARMv7-A (`armv7a-none-eabi`) — tier 3, нужен nightly и `-Z build-std`; для пейлоада это отдельная задача.

## 4. Телефон: adb и fastboot

```powershell
$adb = "C:\Users\Matthew\Documents\deepseek-harness\default-workspace\.tools\platform-tools\adb.exe"
$fb  = "C:\Users\Matthew\Documents\deepseek-harness\default-workspace\.tools\platform-tools\fastboot.exe"

& $adb devices -l
& $adb shell getprop ro.product.model
& $adb shell getprop ro.product.device
& $adb shell getprop ro.soc.model
& $adb shell dmesg | Select-String -Pattern "panel"     # какой у вас дисплей из восьми
```

Бэкап загрузочного раздела **до** любых экспериментов (путь раздела уточняется на месте):

```powershell
& $adb shell "ls -l /dev/block/platform/msm_sdcc.1/by-name/"
& $adb shell "su -c 'dd if=/dev/block/platform/msm_sdcc.1/by-name/boot of=/sdcard/boot-stock.img'"
& $adb pull /sdcard/boot-stock.img C:\temp\boot-stock.img
& .\target\release\m7boot.exe info C:\temp\boot-stock.img
```

Прошивка (только после бэкапа и проверки адресов; выключить телефон, зажать Vol-Down + Power → hboot → FASTBOOT):

```powershell
& $fb devices
& $fb flash boot boot.img
& $fb reboot
# откат:
& $fb flash boot C:\temp\boot-stock.img
```

`fastboot boot` на m7 не работает (hboot 1.54–1.61), поэтому каждая проверка — это прошивка и перезагрузка.

## 5. Сборка XNU: почему на Windows нельзя и как через WSL2

Windows не подходит: нет POSIX-окружения, нет `make`/clang в нужном виде, нет SDK Apple, а `xnu` собирается скриптами, которые оболочка Windows не исполняет. Поэтому:

**Вариант А — WSL2 (уже установлен, Ubuntu):**

```powershell
wsl -d Ubuntu -- whoami
wsl -d Ubuntu -- sh -lc "cd /mnt/c/Users/Matthew/Documents/deepseek-harness/default-workspace/ios-m7 && sh tools/spike/setup-wsl.sh 2>&1 | tee spike.log"
```

Лог окажется в `ios-m7\spike.log` (скрипт сам копирует и `spike-build.log`), откуда я его читаю. Каталоги Windows в WSL доступны как `/mnt/c/...`; сборку лучше вести в `~/xnu-spike` (быстрее), что скрипт и делает.

**Вариант Б — macOS**: см. `docs/spike-qemu.md`, `tools/spike/build-xnu-macos.sh` и `.github/workflows/spike-macos.yml`. На macOS SDK Apple уже есть, и вопрос про кернел решается напрямую.

## 6. Что заблокировано внутри этой сессии (и почему)

Песочница запрещает агенту: запуск `wsl.exe` (ошибка `Wsl/E_ACCESSDENIED`), именованные каналы (поэтому MSYS2 падает с `couldn't create signal pipe`), запись за пределы рабочей папки (поэтому CLI трекера лежит в `.tools`), прямой HTTPS для `curl`/`.NET` (работает только Node и встроенный fetch).

Практический обход: **вы запускаете команду, лог пишется в репозиторий, я читаю файл**. Именно так шли все итерации спайка.

## 7. Типичные грабли

| Симптом | Причина | Лечение |
|---|---|---|
| `cargo: command not found` | переменные окружения не заданы в новой сессии | повторить блок из §2 |
| `sh: 1: Syntax error: "(" unexpected` | сценарии XNU — bash, а `sh` в Ubuntu это dash | уже обходится в скрипте (`SHELL=/bin/bash`, правка shebang) |
| скрипт «не видит» правку заголовка | у make в XNU **нет** зависимостей по заголовкам | скрипт чистит `BUILD/obj/SETUP` каждый прогон |
| `fatal error: ... file not found` | заголовок из SDK Apple, а не из дерева | добавляется шим в `tools/spike/shims/include` |
| CRLF ломает shebang | файлы скачаны/скопированы с Windows | скрипт делает `sed -i 's/\r$//'` на шимах |
| `m7boot` неверный адрес | база не подтверждена по реальному `boot.img` | `m7boot info boot-stock.img` перед прошивкой |

## 8. Осторожно

Прошивка `boot` не стирает данные, но при неверном образе телефон не загрузится — восстановление через `fastboot flash boot boot-stock.img`. Разделы `hboot`, `radio`, `userdata` не трогаем. Любая операция, которая стирает или прошивает, — только с вашего явного согласия.
