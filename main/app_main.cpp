#include "Arduino.h"

#include "esp_check.h"
#include "esp_err.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lvgl.h"
#include "bsp/display.h"
#include "bsp/esp32_p4_function_ev_board.h"
#include "nvs_flash.h"

static const char *TAG = "app_main";

static void create_ui() {
  // <View style={{ "background-color": "blue" }}>
  lv_obj_t *view = lv_obj_create(lv_scr_act());
  lv_obj_remove_style_all(view);
  lv_obj_set_size(view, LV_PCT(100), LV_PCT(100));
  lv_obj_set_style_bg_color(view, lv_color_hex(0x0000FF), 0);
  lv_obj_set_style_bg_opa(view, LV_OPA_COVER, 0);
  // </View>

  // <Button style={{ "background-color": "red" }}
  lv_obj_t *btn = lv_btn_create(view);
  lv_obj_set_style_bg_color(btn, lv_color_hex(0xFF0000), 0);
  lv_obj_center(btn);
  // </Button>

  // <Text>Hello</Text>
  lv_obj_t *label = lv_label_create(btn);
  lv_label_set_text(label, "Hello");
  lv_obj_center(label);
  // </Text>
}

extern "C" void app_main(void) {
  esp_err_t ret = ESP_OK;
  initArduino();

  ret = nvs_flash_init();
  if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
    ESP_ERROR_CHECK(nvs_flash_erase());
    ret = nvs_flash_init();
  }
  ESP_ERROR_CHECK(ret);

  ESP_LOGI(TAG, "heap internal free: %u", (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL));
  ESP_LOGI(TAG, "heap spiram free : %u", (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM));

  lv_display_t *disp = bsp_display_start();
  if (disp == nullptr) {
    ESP_LOGE(TAG, "bsp_display_start failed");
    while (true) {
      vTaskDelay(pdMS_TO_TICKS(1000));
    }
  }

  esp_err_t bl_ret = bsp_display_backlight_on();
  if (bl_ret != ESP_OK) {
    ESP_LOGW(TAG, "bsp_display_backlight_on failed: %s", esp_err_to_name(bl_ret));
  }

  bsp_display_lock(portMAX_DELAY);
  create_ui();
  bsp_display_unlock();

  while (true) {
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}

