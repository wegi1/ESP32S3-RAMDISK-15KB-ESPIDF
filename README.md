
### ⚡ 1-Click Web Flasher / Szybkie wgrywanie przez przeglądarkę

👉 **[Launch Web Flasher (Chrome / Edge)](https://wegi1.github.io/ESP32S3-RAMDISK-15KB-ESPIDF/)** — Flash your **ESP32-S3** board directly via USB without compiling!

👉 **[Otwórz Web Flasher (Chrome / Edge)](https://wegi1.github.io/ESP32S3-RAMDISK-15KB-ESPIDF/)** — Wgraj gotowy firmware na płytkę **ESP32-S3** bezpośrednio przez USB bez kompilacji!

### 📸 Screenshots


![Screenshot](/PICTURES/00.jpg)
![Screenshot](/PICTURES/01.jpg)
![Screenshot](/PICTURES/02.jpg)
![Screenshot](/PICTURES/03.jpg)
![Screenshot](/PICTURES/04.jpg)
![Screenshot](/PICTURES/05.jpg)
![Screenshot](/PICTURES/06.jpg)


# ESP32-S3 15KB FAT12 RAM Disk (ESP-IDF / TinyUSB)

[English](#-english) | [Polski](#-polski)

---

## 🇬🇧 English

A minimal, ultra-lightweight **15 KB USB Mass Storage (MSC) RAM Disk** implementation for **ESP32-S3** built natively on **ESP-IDF (v5.5.3)** and **TinyUSB**.

This project ports a custom-crafted, minimal **FAT12 BIOS Parameter Block (BPB)** layout (originally designed for low-RAM STM32F103 microcontrollers) to the ESP32-S3. By trimming the filesystem overhead down to just **3 sectors (1.5 KB)**—using a single FAT copy, 1-sector FAT table, and a 16-entry root directory—it leaves maximum space for data while remaining 100% compatible with Windows 11, Linux, and macOS.

### ✨ Features
* **Minimal Footprint:** Total disk capacity of **15 KB** (30 sectors × 512 bytes) allocated directly in fast internal SRAM.
* **Custom Minimal FAT12 Structure:**
  * `LBA 0`: Boot Sector (BPB) + `0x55AA` signature.
  * `LBA 1`: Single 1-sector FAT12 allocation table.
  * `LBA 2`: Root directory (volume label `S3_RAMDISK` + `INFO.TXT` entry).
  * `LBA 3+`: Data region (pre-populated with `INFO.TXT`).
* **Full SCSI Compliance:** Handles `INQUIRY`, `TEST UNIT READY`, `READ CAPACITY`, `READ(10)`, `WRITE(10)`, `MODE SENSE(6/10)`, `PREVENT ALLOW MEDIUM REMOVAL`, and `SYNCHRONIZE CACHE(10)` for rock-solid stability in Windows 11.
* **Live Sector Logging:** Prints real-time `LBA` write operations to the UART console whenever the host OS modifies files.
* **Browser Web Flasher:** Flash the pre-built binary directly from Chrome/Edge without installing any tools.

### 🚀 One-Click Web Flasher
Flash your ESP32-S3 directly from your browser via GitHub Pages:  
👉 **[Launch Web Flasher](https://wegi1.github.io/ESP32S3-RAMDISK-15KB-ESPIDF/)** *(connect to the `UART` USB-C port, 460800 baud)*

### 🔌 Hardware Setup (ESP32-S3-DevKitC-1)
1. **UART Port:** Connect to PC for flashing and monitoring live `LBA` write logs (`460800` baud).
2. **USB (OTG) Port (next to RGB LED):** Connect to PC after flashing—Windows/Linux will immediately mount the **`S3_RAMDISK`** removable drive containing `INFO.TXT`.

### 🛠️ Building from Source (ESP-IDF v5.5.3)
```bash
idf.py set-target esp32s3
idf.py build
idf.py -p COMx -b 460800 flash monitor
```


---

## 🇵🇱 Polski

Minimalistyczna, ultralekka implementacja **15-kilobajtowego dysku RAM (USB Mass Storage / MSC)** dla układu **ESP32-S3**, napisana w natywnym środowisku **ESP-IDF (v5.5.3)** z wykorzystaniem stosu **TinyUSB**.

Projekt przenosi autorską, ręcznie skrojoną strukturę **FAT12 BIOS Parameter Block (BPB)** (opracowaną pierwotnie dla mikrokontrolerów STM32F103 z małą ilością pamięci RAM) na układ ESP32-S3. Dzięki ograniczeniu narzutu systemu plików do zaledwie **3 sektorów (1,5 KB)** — poprzez zastosowanie pojedynczej kopii FAT, 1-sektorowej tablicy alokacji oraz katalogu głównego na 16 wpisów — dysk zachowuje pełną stabilność w Windows 11, Linuxie i macOS.

### ✨ Możliwości i cechy
* **Minimalne zużycie pamięci:** Całkowita pojemność **15 KB** (30 sektorów × 512 bajtów) alokowana bezpośrednio w szybkim wewnętrznym SRAM.
* **Odchudzona struktura FAT12:**
  * `LBA 0`: Boot Sector (BPB) + sygnatura `0x55AA`.
  * `LBA 1`: Pojedyncza, 1-sektorowa tablica alokacji FAT12.
  * `LBA 2`: Katalog główny (etykieta woluminu `S3_RAMDISK` + wpis pliku `INFO.TXT`).
  * `LBA 3+`: Obszar danych (zawierający startowy plik `INFO.TXT`).
* **Pełna obsługa komend SCSI:** Obsługuje `INQUIRY`, `TEST UNIT READY`, `READ CAPACITY`, `READ(10)`, `WRITE(10)`, `MODE SENSE(6/10)`, `PREVENT ALLOW MEDIUM REMOVAL` oraz `SYNCHRONIZE CACHE(10)`, zapewniając stabilną pracę w Windows 11.
* **Podgląd zapisów na żywo:** Wypisuje w konsoli UART numery zapisywanych sektorów `LBA` w czasie rzeczywistym podczas operacji na plikach z poziomu PC.
* **Web Flasher w przeglądarce:** Możliwość wgrania gotowego wsadu jednym kliknięciem bez kompilacji.

### 🚀 Web Flasher (wgrywanie z przeglądarki)
Wgraj gotowy wsad bezpośrednio z przeglądarki Chrome/Edge przez GitHub Pages:  
👉 **[Otwórz Web Flasher](https://wegi1.github.io/ESP32S3-RAMDISK-15KB-ESPIDF/)** *(podłącz kabel do portu `UART`, prędkość 460800 baud)*

### 🔌 Podłączenie (ESP32-S3-DevKitC-1)
1. **Gniazdo `UART`:** Służy do wgrywania programu i podglądu logów zapisu sektorów `LBA` (`460800` baud).
2. **Gniazdo `USB` (OTG, obok diody RGB):** Po podłączeniu do PC w systemie natychmiast pojawia się dysk wymienny **`S3_RAMDISK`** z plikiem `INFO.TXT`.

### 🛠️ Kompilacja ze źródeł (ESP-IDF v5.5.3)
```bash
idf.py set-target esp32s3
idf.py build
idf.py -p COMx -b 460800 flash monitor
```
