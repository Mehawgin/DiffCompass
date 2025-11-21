#include <WiFi.h>
#include <FS.h>
#include <SD.h>
#include <SD_MMC.h>
#include <Arduino_GFX_Library.h>
#include <esp_task_wdt.h>
#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

/*********************************************************/
/********************* 选择要播放的舞美 ********************/
/*********************************************************/

//#define LotusPlane_L1
//#define LotusPlane_L2
//#define LotusPlane_C
//#define LotusPlane_R2
//#define LotusPlane_R1

#define CMZW_L1
//#define CMZW_C
//#define CMZW_R1

//#define TEST_L1
//#define TEST_L2
//#define TEST_R2
//#define TEST_R1

/*********************************************************/
/**************** 屏幕引进定义与舞美文件名 ******************/
/*********************************************************/
#ifdef TEST_L1
	#define MJPEG_FILENAME "/test/test_L1.mjpeg"
	#define ROTATION 3

	#define SD_CS		15
	#define MISO		2
	#define SCK 		4  //SCL
	#define MOSI		16	//SDA
	#define TFT_DC		17	// 屏幕DC引脚
	#define TFT_RST 	5  // 屏幕复位
	#define TFT_CS		18	// 屏幕片选
#endif

#ifdef TEST_L2
	#define MJPEG_FILENAME "/test/test_L2.mjpeg"
	#define ROTATION 3

	#define SD_CS		15
	#define MISO		2
	#define SCK 		4  //SCL
	#define MOSI		16	//SDA
	#define TFT_DC		17	// 屏幕DC引脚
	#define TFT_RST 	5  // 屏幕复位
	#define TFT_CS		18	// 屏幕片选
#endif

#ifdef TEST_R1
	#define MJPEG_FILENAME "/test/test_R1.mjpeg"
	#define ROTATION 1

	#define SD_CS		15
	#define MISO		2
	#define SCK 		4  //SCL
	#define MOSI		16	//SDA
	#define TFT_DC		17	// 屏幕DC引脚
	#define TFT_RST 	5  // 屏幕复位
	#define TFT_CS		18	// 屏幕片选
#endif

#ifdef TEST_R2
	#define MJPEG_FILENAME "/test/test_R2.mjpeg"
	#define ROTATION 1

//	#define SD_CS		15
//	#define MISO		2
//	#define SCK 		4  //SCL
//	#define MOSI		16	//SDA
//	#define TFT_DC		17	// 屏幕DC引脚
//	#define TFT_RST 	5  // 屏幕复位
//	#define TFT_CS		18	// 屏幕片选
	#define SD_CS		13
	#define MISO		12
	#define SCK 		14	//SCL
	#define MOSI		27	//SDA
	#define TFT_DC		26	// 屏幕DC引脚
	#define TFT_RST 	25	// 屏幕复位
	#define TFT_CS		33	// 屏幕片选

#endif

#ifdef CMZW_L1
	#define MJPEG_FILENAME "/new/CMZW_LEFT_10FPS.mjpeg"
	#define ROTATION 3

	#define SD_CS		15
	#define MISO		2
	#define SCK 		4  //SCL
	#define MOSI		16	//SDA
	#define TFT_DC		17	// 屏幕DC引脚
	#define TFT_RST 	5  // 屏幕复位
	#define TFT_CS		18	// 屏幕片选
#endif

#ifdef CMZW_C
	#define MJPEG_FILENAME "/new/CMZW_CENTER_10FPS.mjpeg"
	#define ROTATION 1

	#define SD_CS		15
	#define MISO		2
	#define SCK 		4  //SCL
	#define MOSI		16	//SDA
	#define TFT_DC		17	// 屏幕DC引脚
	#define TFT_RST 	5  // 屏幕复位
	#define TFT_CS		18	// 屏幕片选
#endif

#ifdef CMZW_R1
	#define MJPEG_FILENAME "/new/CMZW_RIGHT_10FPS.mjpeg"
	#define ROTATION 1

	#define SD_CS		15
	#define MISO		2
	#define SCK 		4  //SCL
	#define MOSI		16	//SDA
	#define TFT_DC		17	// 屏幕DC引脚
	#define TFT_RST 	5  // 屏幕复位
	#define TFT_CS		18	// 屏幕片选
#endif

#ifdef LotusPlane_L1
	#define MJPEG_FILENAME "/OAOA/LotusPlane_L1.mjpeg"
	#define ROTATION 3

	#define SD_CS   	13
	#define MISO     	12
	#define SCK    		14  //SCL
	#define MOSI    	27  //SDA
	#define TFT_DC    	26  // 屏幕DC引脚
	#define TFT_RST   	25  // 屏幕复位
	#define TFT_CS    	33  // 屏幕片选
#endif
#ifdef LotusPlane_L2
	#define MJPEG_FILENAME "/OAOA/LotusPlane_L2.mjpeg"
	#define ROTATION 3

	#define SD_CS   	15
	#define MISO     	2
	#define SCK    		4  //SCL
	#define MOSI    	16  //SDA
	#define TFT_DC    	17  // 屏幕DC引脚
	#define TFT_RST   	5  // 屏幕复位
	#define TFT_CS    	18  // 屏幕片选
#endif
#ifdef LotusPlane_C
	#define MJPEG_FILENAME "/OAOA/LotusPlane_C.mjpeg"
	#define ROTATION 1

//	#define SD_CS   	15
//	#define MISO     	2
//	#define SCK    		4  //SCL
//	#define MOSI    	16  //SDA
//	#define TFT_DC    	17  // 屏幕DC引脚
//	#define TFT_RST   	5  // 屏幕复位
//	#define TFT_CS    	18  // 屏幕片选
#endif
#ifdef LotusPlane_R1
	#define MJPEG_FILENAME "/OAOA/LotusPlane_R1.mjpeg"
	#define ROTATION 1

	#define SD_CS   	13
	#define MISO     	12
	#define SCK    		14  //SCL
	#define MOSI    	27  //SDA
	#define TFT_DC    	26  // 屏幕DC引脚
	#define TFT_RST   	25  // 屏幕复位
	#define TFT_CS    	33  // 屏幕片选
#endif
#ifdef LotusPlane_R2
	#define MJPEG_FILENAME "/OAOA/LotusPlane_R2.mjpeg"
	#define ROTATION 1

	#define SD_CS   	13
	#define MISO     	12
	#define SCK    		14  //SCL
	#define MOSI    	27  //SDA
	#define TFT_DC    	26  // 屏幕DC引脚
	#define TFT_RST   	25  // 屏幕复位
	#define TFT_CS    	33  // 屏幕片选
#endif

#define MJPEG_BUFFER_SIZE (240 * 240 * 2 / 8)


// ESP32引脚（非S3）
//#define SD_CS   	15
//#define MISO     	2
//#define SCK    		4  //SCL
//#define MOSI    	16  //SDA
//#define TFT_DC    17  // 屏幕DC引脚
//#define TFT_RST   5  // 屏幕复位
//#define TFT_CS    18  // 屏幕片选

// ESP32引脚（microUSB）
//#define SD_CS   	13
//#define MISO     	12
//#define SCK    		14  //SCL
//#define MOSI    	27  //SDA
//#define TFT_DC    26  // 屏幕DC引脚
//#define TFT_RST   25  // 屏幕复位
//#define TFT_CS    33  // 屏幕片选


// ESP32-S3引脚
//#define SD_CS   	38
//#define MISO     	37
//#define SCK    		36  		//SCL
//#define MOSI    	35  		//SDA
//#define TFT_DC    	42  		// 屏幕DC引脚
//#define TFT_RST   	2			// 屏幕复位
//#define TFT_CS    	1  			// 屏幕片选

//#define SD_CS   	38
//#define MISO     	13
//#define SCK    		12  		//SCL
//#define MOSI    	11  		//SDA
//#define TFT_DC    	40  		// 屏幕DC引脚
//#define TFT_RST   	2			// 屏幕复位
//#define TFT_CS    	10  		// 屏幕片选

Arduino_DataBus *bus = new Arduino_ESP32SPI(TFT_DC, TFT_CS, SCK, MOSI, MISO); 
//Arduino_DataBus *bus = new Arduino_HWSPI(TFT_DC, TFT_CS); 
//Arduino_DataBus *bus = new Arduino_SWSPI(TFT_DC, TFT_CS, SCK, MOSI, MISO); 
Arduino_ST7796  *gfx = new Arduino_ST7796(bus, TFT_RST, ROTATION, false);
#include "MjpegClass.h"

#define TFT_BRIGHTNESS 		128
#define LED_PIN     		1  			// LED引脚
#define KEY 				23			//按键引脚
#define KEY_9 				9			//按键引脚
#define KEY_0 				0			//按键引脚
#define SPI_DMA_CHANNEL 	1








