# Настройка Arduino IDE для FNK0086

Скачайте полный набор ресурсов **Freenove Development Kit for ESP32-S3
(FNK0086)**: https://docs.freenove.com/projects/fnk0086/en/latest/

## Библиотеки

Установите официальный пакет библиотек FNK0086, включая TFT_eSPI и
TFT_eSPI_Setups. В `TFT_eSPI/User_Setup_Select.h` включите только один вариант:

- `FNK0086A_2P8_CFG1_240x320_ST7789` — нормальные цвета;
- `FNK0086A_2P8_CFG2_240x320_ST7789` — инвертированный экран.

После обновления TFT_eSPI настройку может понадобиться повторить.

## Arduino IDE

- Board: `ESP32S3 Dev Module`;
- USB CDC On Boot: `Enabled`;
- PSRAM: включена;
- Serial Monitor: `115200 baud`.

Если экран чёрный, сначала запустите официальный пример экрана FNK0086 и
проверьте выбранную конфигурацию TFT_eSPI.

## microSD

Используйте FAT/FAT32 с единицей распределения 16 КБ. Проект использует SDMMC
1-bit с фиксированными выводами FNK0086: CMD 38, CLK 39, D0 40.

## Проверка

После загрузки на экране должна появиться версия `v0.14.8`, а Serial Monitor
должен сообщить о найденной PSRAM и состоянии SD-карты.
