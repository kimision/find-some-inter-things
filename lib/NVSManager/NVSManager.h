#ifndef NVS_MANAGER_H
#define NVS_MANAGER_H
#include <Preferences.h>
#include <Arduino.h>

class NVSManager {
public:
    // 构造函数，初始化命名空间
    NVSManager(const char* namespaceName);

    // 存储和读取字符串
    bool saveString(const char* key, const String& value);
    String readString(const char* key, const String& defaultValue = "");

    // 存储和读取 uint16_t
    bool saveU16(const char* key, uint16_t value);
    uint16_t readU16(const char* key, uint16_t defaultValue = 0);

        // 存储和读取 int
        bool saveint(const char* key, int value);
        int readint(const char* key, int defaultValue = 0);

    // 存储和读取 uint8_t
    bool saveU8(const char* key, uint8_t value);
    uint8_t readU8(const char* key, uint8_t defaultValue = 0);

    // 清除指定键的值
    bool clearKey(const char* key);

    // 清除整个命名空间
    bool clearAll();

private:
    Preferences _prefs;
    const char* _namespaceName;
};


#endif