#include <TFT_UI.h>


TFT_UI ui;
DeviceInfo info;

void setup() {
    
    ui.begin();

    info.TemperatureData = 26.3;
    info.HumidityData = 58.7;
    info.batteryLevel = 80;
    info.WifiStatus = true;
    strcpy(info.DeviceID, "NO123456");
    info.nowHour = 12; 
    info.nowMinute = 45;

    ui.SetDeviceInfo(info);
    ui.DrawMainScreen();
}

void loop() {


}


/*
#include <SystemSet.h>






float temperature = 0.0f;
float humidity = 0.0f;





void setup(){
  tft.init();
  tft.setRotation(3);
  
  NVS_Init(); // 首次启动进行参量的初始化设置
  delay(1000);
  get_systeminfo(); // 从NVS中获得系统的存储状态
  systemclockInit();
  SystemState_Init(); // 初始化系统状态
  
  createSystemTask();
  //SoftTicker.attach_ms(1000, onTimer);
  

  Serial.begin(115200);
  
}
void loop(){

}



void TaskGetSensorData(void *pvParameters) // This is a task.
{
  (void)pvParameters;

  Wire.begin(18, 19);  // SDA=GPIO6, SCL=GPIO7
  Wire.setClock(100000);

  sht40.begin(Wire,SHT40_I2C_ADDR_44);
  SensorData data;
  
  uint16_t error;
  char errorMessage[256];

  char TempStr[10];
  char HumdStr[10];

  while (1)
  {
    error = sht40.measureLowestPrecision(temperature, humidity);
    

    if (!error) {
      // 更新全局变量并进行校准
      systemstate.time = getsystemtime(); // 获取网络同步后的时间
      temp = temperature; 
      humd = humidity;
      
      SensorData data;
      data.Temp = Correcttemp(temp); // 需在其他文件中定义校准逻辑
      data.Humd = Correcthumd(humd);
      data.Time = systemstate.time;

      // 范围检查与日志逻辑
/*      bool is_out = data_judge(data);
      if (systemstate.data_is_out_range != is_out) {
          systemstate.savelog_state = true;
          systemstate.data_is_out_range = is_out;
          Log_content = is_out ? "Sensor data out of range" : "Sensor data normal";
      }

      // 如果屏幕开启，则触发刷新
      if (systemstate.is_LCD_Work) {
          // 发送信号给显示任务或直接在此更新数据字符串
          dtostrf(data.Temp, 4, 1, TempStr);
          dtostrf(data.Humd, 4, 1, HumdStr);
      }

    }
    Serial.printf("temperature: %f\n", temperature);
    vTaskDelay(pdMS_TO_TICKS(100)); // 100ms 检查一次计数器
  }

}


void TaskDisplayCtr(void *pvParameters) {
    // 1. 仅绘制一次背景静态元素
    (void)pvParameters;
    while (1) {
        
      if (systemstate.is_LCD_Work) {
            // 2. 局部刷新：只更新变化的区域（时间、数值、电池）
            // 这样即使每秒刷新多次，屏幕也不会闪烁
            //updateTimeDisplay();    // 只刷新时钟区域
            //updateBatteryDisplay(); // 只刷新右上角
            
            // 传感器数值更新
            // if (!systemstate.sensor_error) {
            //     drawData(&current_temp, &current_humd);
            // } else {
            //     tft.setTextColor(TFT_RED);
            //     tft.drawString("SENSOR ERROR", 160, 120, 4);
            // }
        }
        drawScreen1(&temperature,&humidity);
        vTaskDelay(pdMS_TO_TICKS(1000)); // 精准每秒刷新一次，保证时钟准确
    }
}




if 0
#ifdef NO_ERROR
#undef NO_ERROR
#endif
#define NO_ERROR 0
#define BUTTON_PIN 9  // ESP32-C3 BOOT按钮在GPIO9，按下为LOW

TFT_eSPI tft = TFT_eSPI();
SensirionI2cSht4x sensor;

float aTemperature = 0.0;
float aHumidity = 0.0;
uint8_t currentScreen = 0;
uint8_t lastScreen = 255;  // 初始值设为不可能的值
static char errorMessage[64];
static int16_t error;

// 按钮状态机
enum ButtonState {
  BUTTON_IDLE,
  BUTTON_PRESSED,
  BUTTON_RELEASED
};
ButtonState btnState = BUTTON_IDLE;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;
bool lastButtonReading = HIGH;  // 默认高电平（未按下）

// 传感器更新计时
unsigned long lastSensorUpdate = 0;
const unsigned long sensorUpdateInterval = 2000;  // 2秒更新一次

// 显示优化：存储上一次显示的值，避免不必要的刷新
float lastDisplayedTemp = -999.0;
float lastDisplayedHumidity = -999.0;

// ==================== 读取传感器数据 ====================
void readSensorData() {
  if (millis() - lastSensorUpdate >= sensorUpdateInterval) {
    error = sensor.measureLowestPrecision(aTemperature, aHumidity);
    if (error != NO_ERROR) {
      Serial.print("传感器错误: ");
      errorToString(error, errorMessage, sizeof errorMessage);
      Serial.println(errorMessage);
    } else {
      Serial.printf("温度: %.1f°C, 湿度: %.1f%%\n", aTemperature, aHumidity);
    }
    lastSensorUpdate = millis();
  }
}




// ==================== 绘制当前屏幕 ====================
void drawCurrentScreen() {
  switch (currentScreen) {
    case 0:
      drawScreen1();
      break;
    case 1:
      drawScreen2();
      break;
    case 2:
      drawScreen3();
      break;
  }
  lastScreen = currentScreen;
}

// ==================== 按钮检测函数（带防抖） ====================
bool checkButtonPress() {
  bool currentReading = digitalRead(BUTTON_PIN);
  unsigned long currentTime = millis();
  
  switch (btnState) {
    case BUTTON_IDLE:
      if (currentReading == LOW && lastButtonReading == HIGH) {
        // 检测到下降沿（按下）
        lastDebounceTime = currentTime;
        btnState = BUTTON_PRESSED;
      }
      break;
      
    case BUTTON_PRESSED:
      if (currentTime - lastDebounceTime > debounceDelay) {
        if (currentReading == LOW) {
          // 确认按下
          btnState = BUTTON_RELEASED;
          return true;
        } else {
          // 误触发，返回空闲
          btnState = BUTTON_IDLE;
        }
      }
      break;
      
    case BUTTON_RELEASED:
      if (currentReading == HIGH) {
        // 按钮释放
        btnState = BUTTON_IDLE;
      }
      break;
  }
  
  lastButtonReading = currentReading;
  return false;
}

// ==================== 初始化 ====================
void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println("\nESP32-C3 温湿度显示器启动");
  
  // 初始化I2C（ESP32-C3常用引脚）
  Wire.begin(18, 19);  // SDA=GPIO6, SCL=GPIO7
  Wire.setClock(100000);
  
  // 初始化传感器
  sensor.begin(Wire, SHT40_I2C_ADDR_44);
  delay(100);
  
  // 传感器自检
  uint32_t serialNumber = 0;
  error = sensor.serialNumber(serialNumber);
  if (error != NO_ERROR) {
    Serial.print("传感器初始化错误: ");
    errorToString(error, errorMessage, sizeof errorMessage);
    Serial.println(errorMessage);
  } else {
    Serial.print("传感器序列号: ");
    Serial.println(serialNumber);
  }
  
  // 初始化显示屏
  tft.init();
  tft.setRotation(1);  // 根据你的屏幕方向调整
  tft.fillScreen(TFT_BLACK);
  tft.setTextWrap(false);
  
  // 初始化按钮（内部上拉，按下时为LOW）
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  
  // 初始读取传感器数据
  readSensorData();
  
  // 绘制初始屏幕
  drawCurrentScreen();
  
  Serial.println("系统就绪,按BOOT按钮切换屏幕");
}

// ==================== 主循环 ====================
void loop() {
  // 1. 按钮检测和屏幕切换
  if (checkButtonPress()) {
    currentScreen = (currentScreen + 1) % 3;  // 0->1->2->0
    Serial.print("切换到屏幕: ");
    Serial.println(currentScreen + 1);
    
    // 切换屏幕时重绘
    drawCurrentScreen();
  }
  
  // 2. 屏幕切换检测（备用机制）
  if (currentScreen != lastScreen) {
    drawCurrentScreen();
  }
  
  // 3. 传感器数据更新
  readSensorData();
  
  // 4. 当前屏幕的更新逻辑
  switch (currentScreen) {
    case 0:  // 屏幕1：温湿度，需要实时更新
      updateScreen1Data();
      break;
      
    case 2:  // 屏幕3：图表，可添加简单动画
      {
        static unsigned long lastGraphUpdate = 0;
        if (millis() - lastGraphUpdate > 1000) {
          // 这里可以添加图表更新逻辑
          lastGraphUpdate = millis();
        }
      }
      break;
  }
  
  // 5. 系统状态监控（可选）
  static unsigned long lastStatusCheck = 0;
  if (millis() - lastStatusCheck > 10000) {  // 每10秒检查一次
    Serial.printf("内存状态 - 空闲堆: %d bytes\n", ESP.getFreeHeap());
    lastStatusCheck = millis();
  }
  
  delay(10);  // 主循环延迟
}


#endif


*/