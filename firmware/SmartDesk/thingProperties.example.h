/*
 * Safe template for the Arduino IoT Cloud generated configuration.
 *
 * Copy this file to thingProperties.h and replace the placeholders with
 * values from your own Arduino IoT Cloud device and Wi-Fi network.
 * Do not commit thingProperties.h or real device credentials.
 */

#include <ArduinoIoTCloud.h>
#include <Arduino_ConnectionHandler.h>

const char DEVICE_LOGIN_NAME[] = "YOUR_DEVICE_LOGIN_NAME";
const char SSID[] = "YOUR_WIFI_SSID";
const char PASS[] = "YOUR_WIFI_PASSWORD";
const char DEVICE_KEY[] = "YOUR_ARDUINO_IOT_CLOUD_DEVICE_KEY";

String lightStatus;
float luxLevel;
int sessionMinutes;
bool breakReminder;
bool occupied;

void initProperties() {
    ArduinoCloud.setBoardId(DEVICE_LOGIN_NAME);
    ArduinoCloud.setSecretDeviceKey(DEVICE_KEY);
    ArduinoCloud.addProperty(lightStatus, READ, ON_CHANGE, NULL);
    ArduinoCloud.addProperty(luxLevel, READ, 10 * SECONDS, NULL);
    ArduinoCloud.addProperty(sessionMinutes, READ, 10 * SECONDS, NULL);
    ArduinoCloud.addProperty(breakReminder, READ, ON_CHANGE, NULL);
    ArduinoCloud.addProperty(occupied, READ, ON_CHANGE, NULL);
}

WiFiConnectionHandler ArduinoIoTPreferredConnection(SSID, PASS);
