#include "Select.h"
static MjpegClass mjpeg[10];
SPIClass MySPI(SPI);
bool video_file_ok = 0;
uint8_t *mjpeg_buf = NULL;
int frame_count = 0;
File vFile;


//建立一个变量用来保存上次调用中断处理程序的时间，如果这个时间小于250毫秒则不再确认按下按钮。
unsigned long button_time = 0;  
unsigned long last_button_time = 0;

char file_name[10][64] = {0}; 
int count = 1;

struct Button 
{
    const uint8_t PIN;
    uint32_t numberKeyPresses;
    bool pressed;
}; 


Button button1 = {0, 6, false};

/*********************************************************/
/********************* 初始化LED与按键管脚 *****************/
/*********************************************************/
void key_init()
{
	//nMode(LED_PIN,OUTPUT);
//	设置KEY引脚为上拉输入
	pinMode(KEY,INPUT_PULLUP);
	pinMode(KEY_0,INPUT_PULLUP);
}

/*********************************************************/
/********************* 按键扫描函数 ***********************/
/*********************************************************/
void key_scan()
{
	if(digitalRead(KEY) == LOW)
	{
		//延时消抖
		delay(5);
		//如果仍为低电平，按键按下
		if(digitalRead(KEY) == LOW)
		{		
			Serial.println("Botton pressed！");
			//SD_uninit();
			//SD_init();
			mjpeg[count].Replay();
			frame_count = 0;

			//等待按键松开
			while(digitalRead(KEY) == LOW);
		}
  }

	if(digitalRead(KEY_0) == LOW)
	{
		//延时消抖
		delay(5);
		//如果仍为低电平，按键按下
		if(digitalRead(KEY_0) == LOW)
		{		
			Serial.println("Botton 0 pressed！");
					
			Serial.printf("Free heap: %d\n", esp_get_free_heap_size());
//			//mjpeg[count].Replay();
//			frame_count = 0;
//			//			SD_uninit();	
//			//			SD_init();
//			
//			if (video_file_ok) 
//			{
//				//mjpeg.close();		// 关闭MJPEG解码器（如果有）
//				if (mjpeg_buf) 
//				{
//					free(mjpeg_buf);  // 释放视频缓冲区
//					mjpeg_buf = NULL;
//				}
//				video_file_ok = 0;
//			}
//			
//			//mjpeg[count].unload();
//			vFile.close();
//			SD.end();
//			
//			count ++;
//			if (count > 2)
//			{
//				count = 0;
//			}
//			
//			vFile = SD.open(file_name[count]);
//			Serial.printf("openfile[%s] count[%d] \n\r", file_name[count], count);
//			if (!vFile || vFile.isDirectory())
//			{
//				char text[32] = {0};
//				snprintf(text, sizeof(text), "ERROR: Failed to open [%s] file for reading \n\r", file_name[count]);
//				Serial.println(F(text));
//			}
//			else
//			{
//				mjpeg_buf = (uint8_t *)malloc(MJPEG_BUFFER_SIZE);
//				if (!mjpeg_buf)
//				{
//					Serial.println(F("mjpeg_buf malloc failed!"));
//				}
//				else
//				{
//					mjpeg[count].setup(vFile, mjpeg_buf, gfx, false);
//					video_file_ok = 1;
//				}
//			}

			// ---- 关键修复：先卸载再切换 ----
			SD_uninit();  // 彻底清理旧资源
			delay(50);	  // 硬件复位间隙
			
			// 切换文件
			count = (count + 1) % 3;  // 循环切换 0/1/2
			SD_init();	  // 重新初始化新文件
			Serial.printf("Free heap: %d\n", esp_get_free_heap_size());


			//等待按键松开
			while(digitalRead(KEY_0) == LOW);
		}
	}
} 

/*********************************************************/
/********************* 后台运行任务 ************************/
/*********************************************************/
/* 暂时没用上 */
void backgroundTask(void *pvParams) 
{
	//BT_init();

	while (1) 
	{
        Serial.println("[Background Task] Running...");
        vTaskDelay(1500 / portTICK_PERIOD_MS);
    }
}

/*********************************************************/
/********************* SD卡读取文件初始化 ******************/
/*********************************************************/
//void SD_init()
//{
//	count ++;
//	if (count > 2)
//	{
//		count = 0;
//	}
//	
//	Serial.printf("SPI1默认引脚: MOSI=%d, MISO=%d, SCLK=%d\n", MOSI, MISO, SCK, SD_CS);
//	MySPI.begin(SCK, MISO, MOSI, SD_CS);
//	if( !SD.begin(SD_CS) )
//	{
//	  Serial.println(F("ERROR: SD card mount failed!"));
//	  gfx->println(F("ERROR: SD card mount failed!"));
//	}
//	else
//	{
//		vFile = SD.open(file_name[count]);
//		Serial.printf("openfile[%s] count[%d] \n\r", file_name[count], count);
//		if (!vFile || vFile.isDirectory())
//		{
//			char text[32] = {0};
//			snprintf(text, sizeof(text), "ERROR: Failed to open [%s] file for reading \n\r", file_name[count]);
//			Serial.println(F(text));
//			gfx->println(F(text));
//		}
//		else
//		{
//			mjpeg_buf = (uint8_t *)malloc(MJPEG_BUFFER_SIZE);
//			if (!mjpeg_buf)
//			{
//				Serial.println(F("mjpeg_buf malloc failed!"));
//			}
//			else
//			{
//				mjpeg[count].setup(vFile, mjpeg_buf, gfx, false);
//				video_file_ok = 1;
//			}
//	  }
//	}
//}


void SD_init() {
    MySPI.begin(SCK, MISO, MOSI, SD_CS);
    if (!SD.begin(SD_CS)) {
        Serial.println("SD card mount failed!");
        return;
    }

    vFile = SD.open(file_name[count]);
    if (!vFile || vFile.isDirectory()) {
        Serial.printf("Failed to open: %s\n", file_name[count]);
        vFile.close();
        return;
    }

    // 分配缓冲前检查内存
    if (esp_get_free_heap_size() < MJPEG_BUFFER_SIZE + 4096) {
        Serial.println("Insufficient heap!");
        vFile.close();
        return;
    }

    mjpeg_buf = (uint8_t*)malloc(MJPEG_BUFFER_SIZE);
    if (!mjpeg_buf) {
        Serial.println("malloc failed!");
        vFile.close();
        return;
    }

    if (!mjpeg[count].setup(vFile, mjpeg_buf, gfx, false)) {
        Serial.println("MJPEG setup failed!");
        free(mjpeg_buf);
        mjpeg_buf = nullptr;
        vFile.close();
        return;
    }

    video_file_ok = 1;
    Serial.printf("Loaded: %s\n", file_name[count]);
}

/*********************************************************/
/********************* SD卡读取文件去初始化 *****************/
/*********************************************************/
//void SD_uninit()
//{
//    // 1. 关闭并释放视频文件相关资源
//    if (video_file_ok) 
//	{
//        //mjpeg.close();        // 关闭MJPEG解码器（如果有）
//        if (mjpeg_buf) 
//		{
//            free(mjpeg_buf);  // 释放视频缓冲区
//            mjpeg_buf = NULL;
//        }
//        video_file_ok = 0;
//    }
//	
//    // 2. 确保所有文件都已关闭
//    // SD库会自动关闭打开的文件，但显式关闭更安全
////    if (SD.exists(file_name[count])) 
////	{
////        File vFile = SD.open(file_name[count]);
////        if (vFile) 
////		{
////            vFile.close();
////        }
////    }
//
//	
//    // 3. 结束SD卡访问
//    SD.end();
//    // 4. 可选：重置SPI总线（针对某些特殊情况）
//    MySPI.end();
//
//	delay(100);      // 等待 SPI 完全释放
//    
//    Serial.println(F("SD card unmounted successfully"));
//    if(gfx) gfx->println(F("SD card unmounted successfully"));
//}

void SD_uninit() {
    // 1. 卸载当前 MJPEG 解码器
    if (video_file_ok) {
        mjpeg[count].unload();  // 调用新增的 unload()
        video_file_ok = 0;
    }

    // 2. 释放全局缓冲区
    if (mjpeg_buf) {
        free(mjpeg_buf);
        mjpeg_buf = nullptr;
    }

    // 3. 关闭文件
    if (vFile) {
        vFile.close();
    }

    // 4. 卸载 SD 卡
    SD.end();
    MySPI.end();

    delay(100);  // 确保硬件资源释放
    Serial.println("SD card fully uninitialized");
}


/*********************************************************/
/********************* 屏幕检测 ***************************/
/*********************************************************/
void Screen_Test()
{
	// Init Video
	gfx->begin();
	gfx->fillScreen(BLACK);
	delay(500);
	gfx->fillScreen(BLUE);
	delay(500);
	gfx->fillScreen(GREEN);
}

void setup()
{
	//pinMatrixOutDetach(14, false, false); // 释放 JTAG TMS (GPIO14)
	//pinMatrixOutDetach(12, false, false); // 释放 JTAG TDI (GPIO12)

	WiFi.mode(WIFI_OFF);
	Serial.begin(115200);
	//bus->beginTransaction(80000000); // 80MHz
	//bus->begin(80000000);
	//LED引脚初始化
	//pinMode(LED_PIN, OUTPUT);
	//digitalWrite(LED_PIN, 1);

    //xTaskCreate(backgroundTask, "BackgroundTask", 2048, NULL, 1, NULL);
	//蓝牙初始化
	//BT_init();

	//按键初始化
	key_init();

	// 设置 10 秒看门狗超时，暂时调试
	esp_task_wdt_init(10, false);  

	//测试屏幕
	Screen_Test();

	//SD卡读取视频文件初始化
	strcpy(file_name[0], "/new/CMZW_CENTER_10FPS.mjpeg");
	strcpy(file_name[1], "/new/CMZW_LEFT_10FPS.mjpeg");
	strcpy(file_name[2], "/new/CMZW_RIGHT_10FPS.mjpeg");
	SD_init();

}


  
void loop()
{
	int last_ms = millis();

	if (1 == video_file_ok)
	{
		frame_count = 0;
		Serial.println(F("MJPEG video start"));
		int start_ms = millis();

		//视频播放
		while (mjpeg[count].readMjpegBuf())
		{
			// Play video
			Serial.printf("frame No.[%d] fps[%d] \n\r", frame_count, (1000 / (millis() - last_ms)));
			last_ms = millis();

			//当前帧播放
			mjpeg[count].drawJpg();
			frame_count ++;
			key_scan();

			//while((millis() - last_ms) <= 200);
		}

		int time_used = millis() - start_ms;
		float fps = 1000.0 * frame_count / time_used;
		Serial.printf("Frame total count:[%d] \n\r", frame_count);
		Serial.printf("Average FPS: %0.1f\n", fps);
		
		Serial.println(F("MJPEG video end"));

		mjpeg[count].Replay();
		//vFile.close();
//		Serial.println(F("Reboot"));
//		esp_restart();
	}
	
//  gfx->displayOff();
//  esp_deep_sleep_start();
}
