#include <string.h>
#include "esp_log.h"
#include "tinyusb.h"
#include "class/msc/msc_device.h"

static const char *TAG = "S3_RAMDISK";

#define DISK_BLOCK_SIZE 512
#define DISK_CAPACITY (1024 * 15) // 5 KB = 10 sektorów
#define DISK_BLOCK_NUM (DISK_CAPACITY / DISK_BLOCK_SIZE)

static uint8_t ram_disk[DISK_BLOCK_NUM * DISK_BLOCK_SIZE];

static const struct __attribute__((packed))
{
    uint8_t jmp[3];
    char oem[8];
    uint16_t bytes_per_sec;
    uint8_t sec_per_clus;
    uint16_t rsvd_sec;
    uint8_t num_fats;
    uint16_t root_entries;
    uint16_t total_sec16;
    uint8_t media;
    uint16_t fat_size16;
    uint16_t sec_per_track;
    uint16_t num_heads;
    uint32_t hidden_sec;
    uint32_t total_sec32;
    uint8_t drv_num;
    uint8_t reserved;
    uint8_t boot_sig;
    uint32_t vol_id;
    char vol_label[11];
    char fs_type[8];
} fat12_bpb = {
    .jmp = {0xEB, 0xFE, 0x90},
    .oem = "MSDOS5.0",
    .bytes_per_sec = DISK_BLOCK_SIZE,
    .sec_per_clus = 1,
    .rsvd_sec = 1,
    .num_fats = 1,
    .root_entries = DISK_BLOCK_SIZE / 32,
    .total_sec16 = DISK_BLOCK_NUM,
    .media = 0xF8,
    .fat_size16 = 1,
    .sec_per_track = 63,
    .num_heads = 255,
    .boot_sig = 0x29,
    .vol_id = 0xCAFECAFE,
    .vol_label = "S3_RAMDISK ",
    .fs_type = "FAT12   ",
};

static const char readme_txt[] = "ESP32-S3 15KB RAM Disk dziala!\r\n";

static void init_ram_disk(void)
{
    memset(ram_disk, 0, sizeof(ram_disk));

    // Sektor 0: Boot Sector + sygnatura 0x55AA
    memcpy(ram_disk, &fat12_bpb, sizeof(fat12_bpb));
    ram_disk[510] = 0x55;
    ram_disk[511] = 0xAA;

    // Sektor 1: Tablica FAT12 (klaster 2 = EOF)
    const uint8_t fat_entries[] = {0xF8, 0xFF, 0xFF, 0xFF, 0x0F};
    memcpy(ram_disk + DISK_BLOCK_SIZE, fat_entries, sizeof(fat_entries));

    // Sektor 2: Katalog główny (etykieta + wpis INFO.TXT)
    uint8_t *root_dir = ram_disk + (DISK_BLOCK_SIZE * 2);
    memcpy(root_dir, fat12_bpb.vol_label, 11);
    root_dir[11] = 0x08;

    uint8_t *file_entry = root_dir + 32;
    memcpy(file_entry, "INFO    TXT", 11);
    file_entry[11] = 0x20;
    file_entry[26] = 0x02; // pierwszy klaster = 2 (Sektor 3)
    uint32_t fsize = sizeof(readme_txt) - 1;
    memcpy(&file_entry[28], &fsize, sizeof(fsize));

    // Sektor 3: Zawartość pliku
    memcpy(ram_disk + (DISK_BLOCK_SIZE * 3), readme_txt, fsize);
}

// --- Callbacki TinyUSB MSC ---

void tud_msc_inquiry_cb(uint8_t lun, uint8_t vendor_id[8], uint8_t product_id[16], uint8_t product_rev[4])
{
    memcpy(vendor_id, "ESP32S3 ", 8);
    memcpy(product_id, "5KB RAM Disk    ", 16);
    memcpy(product_rev, "1.0 ", 4);
}

bool tud_msc_test_unit_ready_cb(uint8_t lun)
{
    return true;
}

void tud_msc_capacity_cb(uint8_t lun, uint32_t *block_count, uint16_t *block_size)
{
    *block_count = DISK_BLOCK_NUM;
    *block_size = DISK_BLOCK_SIZE;
}

bool tud_msc_start_stop_cb(uint8_t lun, uint8_t power_condition, bool start, bool load_eject)
{
    return true;
}

int32_t tud_msc_read10_cb(uint8_t lun, uint32_t lba, uint32_t offset, void *buffer, uint32_t bufsize)
{
    if ((lba * DISK_BLOCK_SIZE) + offset + bufsize > sizeof(ram_disk))
        return -1;

    memcpy(buffer, ram_disk + (lba * DISK_BLOCK_SIZE) + offset, bufsize);
    return (int32_t)bufsize;
}

int32_t tud_msc_write10_cb(uint8_t lun, uint32_t lba, uint32_t offset, uint8_t *buffer, uint32_t bufsize)
{
    if ((lba * DISK_BLOCK_SIZE) + offset + bufsize > sizeof(ram_disk))
        return -1;

    memcpy(ram_disk + (lba * DISK_BLOCK_SIZE) + offset, buffer, bufsize);
    ESP_LOGI(TAG, "Zapis LBA: %lu (%lu B)", lba, bufsize);
    return (int32_t)bufsize;
}

int32_t tud_msc_scsi_cb(uint8_t lun, uint8_t const scsi_cmd[16], void *buffer, uint16_t bufsize)
{
    void const *resp = NULL;
    uint16_t len = 0;

    switch (scsi_cmd[0])
    {
    case SCSI_CMD_PREVENT_ALLOW_MEDIUM_REMOVAL:
    case 0x35: // SYNCHRONIZE_CACHE_10
        return 0;

    case SCSI_CMD_MODE_SENSE_6:
    {
        static const uint8_t mode_sense6[4] = {0x03, 0x00, 0x00, 0x00};
        resp = mode_sense6;
        len = sizeof(mode_sense6);
        break;
    }
    case 90:
    {
        static const uint8_t mode_sense10[8] = {0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
        resp = mode_sense10;
        len = sizeof(mode_sense10);
        break;
    }
    default:
        ESP_LOGW(TAG, "Nieobsluzone SCSI: 0x%02X", scsi_cmd[0]);
        tud_msc_set_sense(lun, SCSI_SENSE_ILLEGAL_REQUEST, 0x20, 0x00);
        return -1;
    }

    if (len > bufsize)
        len = bufsize;
    if (resp && len > 0)
        memcpy(buffer, resp, len);
    return (int32_t)len;
}

void app_main(void)
{
    init_ram_disk();

    const tinyusb_config_t tusb_cfg = {
        .device_descriptor = NULL,
        .string_descriptor = NULL,
        .external_phy = false,
        .configuration_descriptor = NULL,
    };
    ESP_ERROR_CHECK(tinyusb_driver_install(&tusb_cfg));
    ESP_LOGI(TAG, "5KB RAM Disk gotowy - podepnij kabel do gniazda USB!");
}
