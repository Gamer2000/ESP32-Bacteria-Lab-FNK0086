# ESP32 Bacteria Lab — FNK0086

Искусственная жизнь на ESP32-S3: бактерии ищут пищу, расходуют энергию,
размножаются, наследуют изменяемые параметры, взаимодействуют и оставляют
остаточную биомассу. Полное состояние мира записывается на SD-карту каждую
секунду и воспроизводится автономной HTML-смотрелкой.

**Стабильная версия:** v0.14.8 — Universe Recording  
**Целевая модель:** Freenove Development Kit for ESP32-S3, SKU **FNK0086**

![ESP32 Bacteria Lab на FNK0086](screenshots/fnk0086_hardware.jpg)

## Аппаратная платформа

- плата Freenove ESP32-S3 WROOM с PSRAM;
- комплект Freenove FNK0086;
- дисплей Freenove 2.8-inch, 240×320, ST7789V;
- сенсорный контроллер FT6336U (I²C);
- встроенный слот microSD, SDMMC 1-bit;
- профиль Arduino IDE: `ESP32S3 Dev Module`.

Официальная документация:  
https://docs.freenove.com/projects/fnk0086/en/latest/

## Возможности

- сотни бактерий в реальном времени с использованием PSRAM;
- энергия, возраст, метаболизм, размножение и уникальные ID;
- четыре исходных вида и наследуемые мутации;
- родитель, линия происхождения и поколение;
- хемотаксис к пище и остаточной биомассе;
- война, атаки, передача энергии и родственное распознавание;
- яд, устойчивость, обнаружение и избегание;
- остаточная биомасса с причиной гибели;
- тороидальный мир без стен;
- управление `RUN`, `PAUSE`, `RESET`, `REC/STOP` с дисплея;
- экспериментальные режимы через Serial Monitor;
- полный CSV-кадр вселенной каждую секунду;
- запись режимов `WAR`, `POISON`, `CARRION`, `MUTATION`, `FOOD AUTO`;
- автономная браузерная смотрелка с временной шкалой.

## Быстрый запуск

1. Установите Arduino IDE и пакет плат ESP32.
2. Установите официальные библиотеки из комплекта FNK0086.
3. Настройте TFT_eSPI для своего варианта экрана FNK0086.
4. Откройте `ESP32_Bacteria_Lab_v0_14_8_FNK0086_RECORD_TIME.ino`.
5. Выберите `ESP32S3 Dev Module`, правильный COM-порт и загрузите прошивку.
6. Установите microSD с FAT/FAT32 и единицей распределения 16 КБ.
7. Нажмите `REC` для начала записи и `STOP` для завершения.

Подробности: [docs/ARDUINO_SETUP_RU.md](docs/ARDUINO_SETUP_RU.md).

## Запись вселенной

Каждое нажатие `REC` создаёт новый файл `universe_NNN.csv`. Первый кадр
записывается сразу, следующие — каждую секунду времени симуляции. Кадр содержит
строку режимов, всех живых бактерий и всю активную остаточную биомассу.

Описание полей: [docs/CSV_FORMAT.md](docs/CSV_FORMAT.md).

## Просмотр логов

Откройте `viewer/Bacteria_Universe_Viewer_v0_4.html` в Chrome или Edge, затем
выберите `universe_NNN.csv`. Установка программ и интернет не нужны.

Смотрелка показывает время мира, режимы, состав популяции, параметры выбранной
бактерии и остаточную биомассу по причинам гибели.

![Режимы записанного кадра](screenshots/viewer_modes.png)

![Параметры выбранной бактерии](screenshots/viewer_selected_bacterium.png)

## Управление

Кнопки экрана: `PAUSE/RUN`, `RESET`, `REC/STOP`.

Основные команды Serial Monitor:

- `help`, `stats`, `list`, `show ID`, `next`;
- `war on/off`, `poison on/off`, `carrion on/off`;
- `systems`, `genes`, `biomass`, `deaths`, `predators`;
- `sd status`, `snapshot`, `pause`, `run`, `food`, `reset`.

## Материалы

- `examples/universe_example.csv` — проверенный пример секундной записи;
- `screenshots/arduino_ide.png` — проект в Arduino IDE;
- `screenshots/fnk0086_recording.jpg` — экран во время записи на SD;
- `video/simulation_demo.mp4` — демонстрация симуляции на всей плате;
- `video/universe_recording_demo.mp4` — запись вселенной с таймером `REC`;
- [RELEASE_NOTES_v0.14.8.md](RELEASE_NOTES_v0.14.8.md) — текст релиза.

### Видео

[Демонстрация симуляции](video/simulation_demo.mp4) ·
[Запись вселенной](video/universe_recording_demo.mp4)

## English summary

ESP32 Bacteria Lab is an artificial-life simulation developed specifically for
the **Freenove Development Kit for ESP32-S3 (FNK0086)** with a Freenove
2.8-inch 240×320 ST7789V display, FT6336U touch controller and microSD card.
Bacteria inherit mutable parameters, search for resources, reproduce, fight,
avoid toxins and leave residual biomass. Complete world states and experiment
modes are saved once per second and replayed in an offline HTML viewer.

## Лицензия

MIT License. См. [LICENSE](LICENSE).
