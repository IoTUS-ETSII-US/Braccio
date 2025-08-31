//USA las librearias de bracooROBot de Stefan Stromberg
#include <SPI.h>
#include <WiFiNINA.h>

#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <BraccioRobot.h>
#include <Servo.h>
#include <Position.h>
// iniicialización del wifi
const char WIFI_SSID[] = "YOUR_WIFI_SSID";          // CHANGE TO YOUR WIFI SSID
const char WIFI_PASSWORD[] = "YOUR_WIFI_PASSWORD";  // CHANGE TO YOUR WIFI PASSWORD
//inicializacion del mqtt
const char MQTT_BROKER_ADRRESS[] = "mqttserver.local";  // CHANGE TO MQTT BROKER'S ADDRESS
const int MQTT_PORT = 1883;
const char MQTT_CLIENT_ID[] = "Braccio";  // CHANGE IT AS YOU DESIRE
const char MQTT_USERNAME[] = "";          // CHANGE IT IF REQUIRED, empty if not required
const char MQTT_PASSWORD[] = "";          // CHANGE IT IF REQUIRED, empty if not required

const char PUBLISH_TOPIC[] = "braccio-0/responses";    // peticion de movimiento
const char SUBSCRIBE_TOPIC[] = "braccio-0/petitions";  // respuesta

int status = WL_IDLE_STATUS;
WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);
Position pos;

void connectWifi() {
  if (WiFi.status() == WL_NO_MODULE) {
    Serial.println("Communication with WiFi module failed!");
    // don't continue
    while (true)
      ;
  }
  while (status != WL_CONNECTED) {
    Serial.print("Attempting to connect to WPA SSID: ");
    Serial.println(WIFI_SSID);
    // Connect to WPA/WPA2 network:
    status = WiFi.begin(WIFI_SSID,WIFI_PASSWORD);
    // wait 10 seconds for connection:
    delay(10000);
  }
}
void callback(char *topic, byte *payload, unsigned int length) {
  // primero que esea el topic correcto
  if (topic == topic) {
    // enviamos a una funcion especifica
    String content = "";
    for (size_t i = 0; i < length; i++) {
      content.concat((char)payload[i]);
    }
    decodeMessage(content);
  }
}
void decodeMessage(String content) {

  StaticJsonDocument<300> doc;
  DeserializationError error = deserializeJson(doc,content);
  if (error) { return; }
  //sacamos los parametros de posición y demas
  // por ahora asumo que no se envia una posicion con nombre ej posicion de inicio
  int m1 = doc["M1"];
  int m2 = doc["M2"];
  int m3 = doc["M3"];
  int m4 = doc["M4"];
  int m5 = doc["M5"];

  int m6 = int(doc["gripper"]) == 0 ? GRIPPER_OPEN : GRIPPER_CLOSED;  // 0 abierta,1 cerrad
                                                                      // creamos la posicion
  pos.set(m1, m2, m3, m4, m5, m6);
  BraccioRobot.moveToPosition(pos, 100);
}
void configureMQTT() {
  mqttClient.setServer(MQTT_BROKER_ADRRESS, MQTT_PORT);
  
  mqttClient.setCallback(callback);
}
void connectMqtt(){
  Serial.print("Starting MQTT connection...");
    if (mqttClient.connect(MQTT_CLIENT_ID))
    {
        mqttClient.subscribe(SUBSCRIBE_TOPIC);
        
    }
    else
    {
        Serial.print("Failed MQTT connection, rc=");
        Serial.print(mqttClient.state());
        Serial.println(" try again in 5 seconds");

        delay(5000);
    }
}
void HandleMqtt() {
  if (!mqttClient.connected()) {
    connectMqtt();
  }
  mqttClient.loop();
}

void setup() {
  BraccioRobot.init();
  connectWifi();
  configureMQTT();
}

void loop() {
  // put your main code here, to run repeatedly:
  HandleMqtt();
}




// recursos utilizados 
//https://www.luisllamas.es/enviar-y-recibir-mensajes-por-mqtt-con-arduino-y-la-libreria-pubsubclient/
