#include "NVSManager.h"

// 构造函数
NVSManager::NVSManager(const char* namespaceName) {
    _namespaceName = namespaceName;
}

// 存储字符串
bool NVSManager::saveString(const char* key, const String& value) {
    _prefs.begin(_namespaceName, false);
    bool result = _prefs.putString(key, value);
    _prefs.end();
    return result;
}

// 读取字符串
String NVSManager::readString(const char* key, const String& defaultValue) {
    _prefs.begin(_namespaceName, true);
    String value = _prefs.getString(key, defaultValue);
    _prefs.end();
    return value;
}

// 存储 int
bool NVSManager::saveint(const char* key, int value) {
    _prefs.begin(_namespaceName, false);
    bool result = _prefs.putInt(key, value);
    _prefs.end();
    return result;
}

// 读取
int NVSManager::readint(const char* key, int defaultValue) {
    _prefs.begin(_namespaceName, true);
    int value = _prefs.getInt(key, defaultValue);
    _prefs.end();
    return value;
}


// 存储 uint16_t
bool NVSManager::saveU16(const char* key, uint16_t value) {
    _prefs.begin(_namespaceName, false);
    bool result = _prefs.putUShort(key, value);
    _prefs.end();
    return result;
}

// 读取 uint16_t
uint16_t NVSManager::readU16(const char* key, uint16_t defaultValue) {
    _prefs.begin(_namespaceName, true);
    uint16_t value = _prefs.getUShort(key, defaultValue);
    _prefs.end();
    return value;
}

// 存储 uint8_t
bool NVSManager::saveU8(const char* key, uint8_t value) {
    _prefs.begin(_namespaceName, false);
    bool result = _prefs.putUChar(key, value);
    _prefs.end();
    return result;
}

// 读取 uint8_t
uint8_t NVSManager::readU8(const char* key, uint8_t defaultValue) {
    _prefs.begin(_namespaceName, true);
    uint8_t value = _prefs.getUChar(key, defaultValue);
    _prefs.end();
    return value;
}

// 清除指定键的值
bool NVSManager::clearKey(const char* key) {
    _prefs.begin(_namespaceName, false);
    bool result = _prefs.remove(key);
    _prefs.end();
    return result;
}

// 清除整个命名空间
bool NVSManager::clearAll() {
    _prefs.begin(_namespaceName, false);
    bool result = _prefs.clear();
    _prefs.end();
    return result;
}
