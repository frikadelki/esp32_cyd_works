#include "utils.h"

#include <esp_chip_info.h>
#include <esp_flash.h>
#include <esp_heap_caps.h>
#include <esp_log.h>

static const char* LOG_TAG = "app_utils";

void printChipInfo() {
  esp_chip_info_t chip_info;
  esp_chip_info(&chip_info);

  ESP_LOGI(LOG_TAG, "---- Chip Info");

  ESP_LOGI(LOG_TAG, "Device %s, model: %d", CONFIG_IDF_TARGET, chip_info.model);
  const uint16_t revisionMajor = chip_info.revision / 100;
  const uint16_t revisionMinor = chip_info.revision % 100;
  ESP_LOGI(LOG_TAG, "Silicon revision v%d.%d", revisionMajor, revisionMinor);

  ESP_LOGI(LOG_TAG, "CPUs: %d", chip_info.cores);

  const bool hasWiFi = (chip_info.features & CHIP_FEATURE_WIFI_BGN);
  const bool hasBt = (chip_info.features & CHIP_FEATURE_BT);
  const bool hasBle = (chip_info.features & CHIP_FEATURE_BLE);
  const bool hasIeee802154 = (chip_info.features & CHIP_FEATURE_IEEE802154);
  ESP_LOGI(LOG_TAG, "Networking:%s%s%s%s", hasWiFi ? " +WiFi" : "",
           hasBt ? " +BT" : "", hasBle ? " +BLE" : "",
           hasIeee802154 ? " +802.15.4(Zigbee/Thread)" : "");

  uint32_t flashSize;
  if (ESP_OK != esp_flash_get_size(NULL, &flashSize)) {
    ESP_LOGI(LOG_TAG, "Failed to get flash size.");
  } else {
    const uint32_t mb = flashSize / (uint32_t)(1024 * 1024);
    const char* type =
        (chip_info.features & CHIP_FEATURE_EMB_FLASH) ? "embedded" : "external";
    ESP_LOGI(LOG_TAG, "Flash size: %" PRIu32 " MB %s", mb, type);
  }
}

void printMemoryInfo(const char* subTag) {
  ESP_LOGI(LOG_TAG, "---- Memory Info (%s)", subTag);
  const size_t toKB = 1024;

  const auto defCaps = MALLOC_CAP_DEFAULT;
  const size_t defHeapTotal = heap_caps_get_total_size(defCaps) / toKB;
  const size_t defHeapFree = heap_caps_get_free_size(defCaps) / toKB;
  ESP_LOGI(LOG_TAG, "Def heap: %uKB free of %uKB", defHeapFree, defHeapTotal);

  const auto dmaCaps = MALLOC_CAP_DMA;
  const size_t dmaHeapTotal = heap_caps_get_total_size(dmaCaps) / toKB;
  const size_t dmaHeapFree = heap_caps_get_free_size(dmaCaps) / toKB;
  ESP_LOGI(LOG_TAG, "DMA heap: %uKB free of %uKB", dmaHeapFree, dmaHeapTotal);
}