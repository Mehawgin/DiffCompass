#include <Arduino.h>
#include <TFT_eSPI.h>
#include <FS.h>
#include <SD.h>
#include <esp_private/esp_jpeg.h>  
#include <SPI.h>

#define SD_CS 38
#define JPEG_BUFFER_SIZE (32 * 1024) // 32KB 缓冲区（可调整）

#define PLANE_FILE "/Plane_HZ_Center.jpg"
#define INDEX_ALIGN 0
#define CMZW_FILE "/CMZW_CENTER/CMZW_CENTER.mp40%03d.jpg"
#define ROTATION 3

TFT_eSPI tft = TFT_eSPI();

// 硬件 JPEG 解码回调
bool jpeg_decode_to_tft(const uint8_t* jpeg_data, size_t jpeg_size) {
    esp_jpeg_image_cfg_t cfg = {
        .width = tft.width(),
        .height = tft.height(),
        .buf_color_format = JPEG_COLOR_FORMAT_RGB565,
        .buf_psram = true // 使用 PSRAM 存储解码后的图像
    };

    esp_jpeg_image_output_t out = {
        .buf = NULL,
        .format = JPEG_COLOR_FORMAT_RGB565
    };

    esp_jpeg_dec_handle_t decoder = esp_jpeg_dec_create(&cfg);
    if (!decoder) {
        Serial.println("JPEG decoder create failed!");
        return false;
    }

    esp_jpeg_dec_header_info_t header;
    esp_err_t ret = esp_jpeg_dec_process(decoder, jpeg_data, jpeg_size, &header);
    if (ret != ESP_OK) {
        Serial.printf("JPEG decode failed: 0x%x\n", ret);
        esp_jpeg_dec_delete(decoder);
        return false;
    }

    // 分配输出缓冲区（RGB565）
    uint16_t* rgb565 = (uint16_t*)ps_malloc(header.width * header.height * 2);
    if (!rgb565) {
        Serial.println("PSRAM alloc failed!");
        esp_jpeg_dec_delete(decoder);
        return false;
    }

    out.buf = rgb565;
    ret = esp_jpeg_dec_get_data(decoder, &out);
    esp_jpeg_dec_delete(decoder);

    if (ret == ESP_OK) {
        tft.pushImage(0, 0, header.width, header.height, rgb565);
    } else {
        Serial.printf("JPEG get data failed: 0x%x\n", ret);
    }

    free(rgb565);
    return (ret == ESP_OK);
}

void setup() {
    Serial.begin(115200);
    tft.begin();
    tft.setRotation(ROTATION);
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_WHITE);

    // 初始化 SD 卡
    if (!SD.begin(SD_CS)) {
        Serial.println("SD Card Mount Failed");
        while (1);
    }
    Serial.println("SD Card Initialized");
}

void loop() {
    const char* filename = "/test.jpg"; // 替换为你的文件名
    
    File file = SD.open(CMZW_FILE, FILE_READ);
    if (!file) {
        Serial.println("Failed to open file");
        delay(1000);
        return;
    }

    size_t jpeg_size = file.size();
    uint8_t* jpeg_data = (uint8_t*)ps_malloc(jpeg_size);
    if (!jpeg_data) {
        Serial.println("PSRAM alloc failed for JPEG data");
        file.close();
        return;
    }

    file.read(jpeg_data, jpeg_size);
    file.close();

    uint32_t t_start = millis();
    if (jpeg_decode_to_tft(jpeg_data, jpeg_size)) {
        Serial.printf("Decoded in %d ms\n", millis() - t_start);
    }

    free(jpeg_data);
    delay(1000); // 防止频繁刷新
}
