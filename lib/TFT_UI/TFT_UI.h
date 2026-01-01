#ifndef __TFT_UI__
#define __TFT_UI__

#include <TFT_eSPI.h>

typedef struct {
    float TemperatureData;
    float HumidityData;
    uint8_t batteryLevel;
    bool WifiStatus;
    char DeviceID[30];
    uint8_t nowHour;
    uint8_t nowMinute;
} DeviceInfo;



class TFT_UI {
public:
    TFT_UI();
    void begin();
    void SetDeviceInfo(const DeviceInfo &DeviceInfo);
   
    void DrawLoadScreen();
    void DrawMainScreen();
    void DrawNetInfoScreen();
    void DrawCalibScreen();

private:

    TFT_eSPI tft;
    TFT_eSprite spr;
    DeviceInfo status;
    char clockBuf[8]={0};
    void drawBatteryIcon(uint16_t x, uint16_t y, uint16_t iconWidth, uint16_t iconHeight, uint8_t batteryLevel);
    void drawWifiIcon(uint16_t x , uint16_t y , bool wifistate);
    void drawDeviceID(uint16_t x, uint16_t y, uint16_t textColor, uint16_t bgColor, const char* deviceID);
    void drawClock(uint16_t x, uint16_t y, uint16_t textColor, uint16_t bgColor, uint8_t nowHour, uint8_t nowMinute);
    void drawTempAndHum(const float *temperature, const float *humidity);
};




#endif