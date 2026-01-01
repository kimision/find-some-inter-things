#include "TFT_UI.h"
#include "FontAndIcon.h"


TFT_UI::TFT_UI(): spr(&tft){ 

}

void TFT_UI::begin(){
    tft.init();
    tft.setRotation(3);
    tft.fillScreen(TFT_BLACK);
}


void TFT_UI::SetDeviceInfo(const DeviceInfo &s){
    status=s;
}

//绘制相关界面
void TFT_UI::DrawLoadScreen(){}
void TFT_UI::DrawMainScreen(){}
void TFT_UI::DrawNetInfoScreen(){}
void TFT_UI::DrawCalibScreen(){}


//绘制电池图标
void TFT_UI::drawBatteryIcon(uint16_t x, uint16_t y, uint16_t iconWidth, uint16_t iconHeight, uint8_t batteryLevel){
    spr.createSprite(iconWidth + 5, iconHeight); 
    spr.fillSprite(0x2124); // 你的背景色

    // 2. 计算颜色和电量条宽度
    uint16_t fillColor;
    if (batteryLevel > 50) fillColor = TFT_GREEN;
    else if (batteryLevel > 20) fillColor = TFT_WHITE;
    else fillColor = TFT_RED;

    int fillWidth = map(batteryLevel, 0, 100, 0, iconWidth - 4);

    // 3. 绘制电池外壳 (在 Sprite 坐标系下，起始点是 0,0)
    spr.drawRoundRect(0, 0, iconWidth, iconHeight, iconHeight / 4, TFT_WHITE);
    spr.fillRect(iconWidth, iconHeight / 3, 3, iconHeight / 3, TFT_WHITE); // 电池头

    // 4. 绘制电量填充条
    if (fillWidth > 0) {
        spr.fillRect(2, 2, fillWidth, iconHeight - 4, fillColor);
    }

    // 5. 【核心步骤】绘制百分比文字
    spr.setTextDatum(MC_DATUM); 
    spr.setTextColor(TFT_WHITE); // 统一使用白色字体，或者根据需要调整
    spr.setFreeFont(&FreeSansBold9pt7b); // 使用一个稍清晰的内置字体

    String pctStr = String(batteryLevel) + "%";
    spr.drawString(pctStr, iconWidth / 2, iconHeight / 2);
    spr.pushSprite(x, y);
    spr.deleteSprite();
}

//绘制Wifi图标
void TFT_UI::drawWifiIcon(uint16_t x, uint16_t y , bool wifistate) {
  if(wifistate){
    tft.drawBitmap(x, y, wifi_connected, 40, 40, TFT_WHITE,TFT_BLACK );  // x, y, 图像数据, 宽, 高
  } else {
    tft.drawBitmap(x, y, wifi_noconnected, 40, 40, TFT_WHITE,TFT_BLACK );  // x, y, 图像数据, 宽, 高
  }
}

//绘制设备ID
void TFT_UI::drawDeviceID(uint16_t x, uint16_t y, uint16_t textColor, uint16_t bgColor, const char* deviceID){

  tft.setFreeFont(&FreeMono18pt7b);
  tft.setTextColor(textColor,bgColor);
  tft.setTextDatum(MC_DATUM);
  String Label="设备编号：";
  Label+=deviceID;
  tft.drawString(Label, x, y);
}

//绘制时间图标
void TFT_UI::drawClock(uint16_t x, uint16_t y, uint16_t textColor, uint16_t bgColor, uint8_t nowHour, uint8_t nowMinute){
  tft.setFreeFont(&FreeMono18pt7b);
  tft.setTextColor(textColor,bgColor);
  tft.setTextDatum(MC_DATUM);
  snprintf(clockBuf, sizeof(clockBuf), "%02d:%02d", nowHour, nowMinute);
  tft.drawString(clockBuf, x, y);
}

//绘制温湿度
void TFT_UI::drawTempAndHum(const float *temperature, const float *humidity){
  tft.loadFont(simhei24);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString("温度:", 25, 85);
  tft.unloadFont();

  tft.loadFont(simhei64);
  tft.setTextColor(TFT_ORANGE, TFT_BLACK);
  tft.drawFloat(*temperature, 1, 95, 70);
  tft.drawString("℃", 230, 70); // 160是320的一半
  tft.unloadFont();

  // --- 绘制湿度区 (中心点约在 y=170) ---
  tft.loadFont(simhei24);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString("湿度:", 25, 160);
  tft.unloadFont();
 
  tft.loadFont(simhei64);
  tft.setTextColor(0x035F, TFT_BLACK); // 浅蓝色
  tft.drawFloat(*humidity, 1, 95, 145);
  tft.drawString("%", 230, 145);
  tft.unloadFont();
}



