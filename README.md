# Space Invaders для UEFI x64

**[Скачать готовую игру для QEMU (.zip)](https://github.com/dassrm/SpaceInvaders-UEFI/raw/refs/heads/uefi/downloads/SpaceInvaders-Play.zip)**

[Инструкция в Word](https://github.com/dassrm/SpaceInvaders-UEFI/raw/refs/heads/uefi/downloads/SpaceInvaders-Start.docx) · [Код UEFI](https://github.com/dassrm/SpaceInvaders-UEFI/tree/uefi/GamePkg) · [Сравнение с исходной игрой](https://github.com/dassrm/SpaceInvaders-UEFI/compare/main...uefi)

## Как скачать и запустить игру

1. Нажмите зелёную кнопку **Code → Download ZIP** и распакуйте архив целиком. Вы можете оставаться в ветке `main`. Игра уже собрана для UEFI x64 и работает в QEMU до загрузки гостевой ОС.
2. Откройте папку **`SpaceInvaders-UEFI-main`**. Если скачали ветку `uefi`, папка называется `SpaceInvaders-UEFI-uefi`. В обеих папках файлы запуска лежат рядом с [START-HERE.txt](START-HERE.txt). Вложенные архивы распаковывать не нужно.
3. Выберите файл для своей системы из таблицы. Если [QEMU](https://www.qemu.org/download/) с прошивкой UEFI уже установлен, сразу запускайте игру. Git, EDK II и компилятор не нужны.
4. Щёлкните в окне QEMU, включите английскую раскладку и нажмите **Enter**.

По ссылке **«Скачать готовую игру для QEMU»** выше доступен маленький архив без исходников. В нём те же три файла запуска лежат в папке `SpaceInvaders-Play`. В любом варианте оставьте папку `disk` рядом с файлами запуска.

| Система | Что установить один раз | Как запустить из распакованной папки |
|---|---|---|
| Windows 10/11 x64 | Скачайте [установщик QEMU x64](https://qemu.weilnetz.de/w64/) с последней датой в имени `qemu-w64-setup-ГГГГММДД.exe`. Установите полный комплект с прошивкой в `C:\Program Files\qemu`. | Дважды щёлкните **Play-Windows.cmd**. |
| macOS, Apple Silicon или Intel | Если команды `brew` нет, установите [Homebrew](https://brew.sh/) и выполните подсказки Next steps. Затем в Терминале выполните `brew install qemu`. | В Finder дважды щёлкните **Play.command**. Можно также открыть Терминал в папке игры и выполнить `sh ./Play.command`. |
| Ubuntu или Debian с графическим интерфейсом | В терминале выполните `sudo apt update`, затем `sudo apt install qemu-system-x86 qemu-system-gui ovmf`. | Откройте терминал в папке игры и выполните `sh ./Play-Linux.sh`. |

**Проверка за минуту.** Передвиньте корабль стрелками, выстрелите пробелом и включите автоогонь клавишей **F**. Нажмите **X**, когда появятся бомбы. Для мини-игры нажмите **G**, затем пробел. После остановки барабанов нажмите **V**, чтобы вернуться в бой голубем. **Esc** завершает игру. После этого можно закрыть окно QEMU.

**Не видно расширений файлов?** В Finder файл `Play.command` может отображаться как `Play`, а в Проводнике Windows файл `Play-Windows.cmd` — как `Play-Windows`.

**Если игра не открывается**, проверьте наличие `disk/EFI/BOOT/BOOTX64.EFI` в распакованной папке и откройте `START-HERE.txt`. Запускайте файл для вашей системы из таблицы. Перезагружать компьютер и менять настройки его прошивки не требуется.

Запуск проверен в QEMU на macOS с Apple Silicon. На Windows и Linux запуск пока не проверялся.

## О проекте

[Ветка uefi](https://github.com/dassrm/SpaceInvaders-UEFI/tree/uefi) содержит порт игры, дополнения, инструкции по сборке и [отчёт EDK II](https://github.com/dassrm/SpaceInvaders-UEFI/blob/uefi/BuildReport.txt). В ветке `main` сохранён код исходной игры для Linux. Ниже приведена её документация.

## Space Invaders (C & SDL2) 👾

[![fr](https://img.shields.io/badge/lang-fr-red.svg)](README.fr.md)

A clone of the famous retro arcade game _Space Invaders_, developed in **C** using the **SDL2** graphics library.

![Screenshot](Pictures/img.png)

## Features

- Smooth ship movement (with collision detection and screen boundaries).
- Alien swarms with progression and animation systems.
- Shooting mechanics (player missiles and enemy bombs).
- Destructible shields.
- Damage and destruction animations.
- **Gamepad** (Plug & Play) and keyboard support.
- Victory and Game Over screens with an interactive menu.

## Prerequisites and Installation

This project is designed to be compiled in a Linux environment. It requires the `gcc` compiler, `make`, and the `SDL2` development libraries.

**Installing dependencies:**

_Arch Linux / Manjaro:_

```bash
sudo pacman -S base-devel sdl2 sdl2_ttf
```

_Debian / Ubuntu:_

```bash
sudo apt update
sudo apt install build-essential libsdl2-dev libsdl2-ttf-dev
```

## Compilation and Execution

From the root of the project directory, run:

```bash
make clean && make
```

## 🎮 Controls

The game is playable with both a keyboard and a controller (automatically detected at launch).

| Action         | Keyboard | Controller (feature) |
| -------------- | -------- | --------------------------- |
| **Move left**  | `Q`      | Left Joystick               |
| **Move right** | `D`      | Right Joystick              |
| **Shoot**      | `P`      | -                           |
| **Start game** | `S`      | -                           |
| **Main Menu**  | `M`      | -                           |
| **Quit**       | `W`      | -                           |

## Roadmap (Future Improvements)

This project is open to customization. Here are the planned improvements:

- [ ] Add support for popular controllers (PlayStation, Xbox, etc.).
- [ ] Add activatable power-ups via drops (e.g., falling from defeated invaders).
- [ ] Create an interactive menu with viewable game statistics.
- [x] Create a portable `.AppImage` for Linux.
- [x] Cross-compile a `.exe` version for Windows.
- [ ] Add sound effects and background music (via SDL_mixer).
- [ ] Add a scoring system with a saved High Score accessible from the menu.
- [ ] Add different enemy types and a final boss.

## 📝 License

This project was developed in an academic context. Feel free to fork the repository, explore the code, and submit Pull Requests for improvements.
