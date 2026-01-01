#include "TFT_UI.h"
#include "FontAndIcon.h"

void TFT_UI::DrawMainScreen(){

    tft.fillRect(0, 0, 320, 45, TFT_MYGREEN);
    drawDeviceID(45, 23, TFT_WHITE, TFT_MYGREEN, status.DeviceID);
    drawClock(160, 23, TFT_WHITE, TFT_MYGREEN, status.nowHour, status.nowMinute);
    drawWifiIcon(270, 5, 1);
    drawTempAndHum(&status.TemperatureData, &status.HumidityData);


}
