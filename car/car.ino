#include "esp_camera.h"
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"
#include <WiFi.h>
#include <WebSocketsClient.h>
#include <ArduinoJson.h>
#include <cstdint>
#include "camera_pins.h"

#define FREQ 2000
#define LEFT_M0 13
#define LEFT_M1 12
#define RIGHT_M0 14
#define RIGHT_M1 15

#define WIFI_SSID    "PEDRO"
#define WIFI_PSSWD   "cavalos123"
#define WS_SERVER    "192.168.0.104"
#define PORT         8080
#define WS_PATH      "/ws"

WebSocketsClient webSocket;
String carId = "Mr.Car";
String json;
int16_t olderSpeedX = 0;

using ArduinoJson::JsonDocument;

inline void wifiSetup() {
  WiFi.begin(WIFI_SSID, WIFI_PSSWD);
  WiFi.setSleep(false);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  Serial.println(WiFi.localIP());
  webSocket.begin(WS_SERVER, PORT, WS_PATH);
  webSocket.onEvent(handleEvent);
  webSocket.setReconnectInterval(5000);
}

void setup() {
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);  // previne brownouts
  Serial.begin(115200);
  robotSetup();

  wifiSetup();  
}

void loop() {
  webSocket.loop();
  delay(1);
}

inline void robotSetup() {
  ledcAttach(RIGHT_M0, FREQ, 8);
  ledcAttach(RIGHT_M1, FREQ, 8);
  ledcAttach(LEFT_M0, FREQ, 8);
  ledcAttach(LEFT_M1, FREQ, 8);

  pinMode(33, OUTPUT);
  moveRobot(0, 0);

  ledcWrite(8, 255);
}

void moveRobot(int16_t speedX, int16_t speedY) {
  int16_t rightSpeed = speedY - speedX;
  uint8_t rightPlus  = static_cast<uint8_t>(max((int16_t) 0, rightSpeed));
  uint8_t rightNeq   = static_cast<uint8_t>(max(0, -rightSpeed));

  int16_t leftSpeed  = speedY + speedX;
  uint8_t leftPlus   = static_cast<uint8_t>(max((int16_t) 0, leftSpeed));
  uint8_t leftNeq    = static_cast<uint8_t>(max(0, -leftSpeed));

  // Aplica PWM nos 2 motores
  ledcWrite(RIGHT_M0, rightPlus);
  ledcWrite(RIGHT_M1, rightNeq);

  ledcWrite(LEFT_M0,  leftPlus);
  ledcWrite(LEFT_M1,  leftNeq);
}

void handleEvent(WStype_t type, uint8_t * payload, size_t length) {
  JsonDocument doc;
  JsonDocument msg;
  switch(type) {
    case WStype_CONNECTED: {
      doc["type"] = "register_car";
      doc["carId"] = carId;
      serializeJson(doc, json);
      webSocket.sendTXT(json.c_str());
      break;
    }

    case WStype_TEXT: {
      DeserializationError error = deserializeJson(msg, payload);
      if (error) {
        Serial.println("Erro ao interpretar JSON");
        return;
      }
      
        String cmd = msg["cmd"] | "";
        Serial.println(cmd);
        if(cmd == "forward") {
          olderSpeedX = 15;
          moveRobot(0, 180);
          delay(45);
          moveRobot(0, 0);
          return;
        }

        if(cmd == "backward") {
          olderSpeedX = -15;
          moveRobot(0, -180);
          delay(45);
          moveRobot(0, 0);
          return;
        }

        if(cmd == "left") {
          moveRobot(200, olderSpeedX);
          delay(30);
          moveRobot(0, 0);
          return;
        }

        if(cmd == "right") {
          moveRobot(-200, olderSpeedX);
          delay(30);
          moveRobot(0, 0);
          return;
        }
        return;
    }
    default:
    break;
  }
}