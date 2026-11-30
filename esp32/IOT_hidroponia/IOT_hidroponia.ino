#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// --- CONFIGURACIÓN RED Y BROKER ---
const char* ssid        = "RED";       
const char* password    = "CONTRASEÑA";     
const char* mqtt_server = "IP DEL BROKER"; 
// ----------------------------------

#define DHTPIN 19         
#define DHTTYPE DHT22     
#define ONE_WIRE_BUS 4    

WiFiClient espClient;
PubSubClient client(espClient);
DHT dht(DHTPIN, DHTTYPE);
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature ds18b20(&oneWire);

unsigned long lastMsg = 0;

void setup_wifi() {
  delay(10);
  WiFi.mode(WIFI_STA);                // Fuerza modo estación (evita reinicios en bucle)
  WiFi.setTxPower(WIFI_POWER_11dBm);  // Estabiliza el consumo de corriente
  
  Serial.print("\nConectando a Wi-Fi...");
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" ¡Conectado!");
  Serial.print("IP asignada: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Conectando a MQTT...");
    if (client.connect("ESP32Colmena")) {
      Serial.println(" ¡Conectado al broker!");
    } else {
      Serial.print(" Falló, rc=");
      Serial.print(client.state());
      Serial.println(" reintentando en 5s...");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  ds18b20.begin();
  setup_wifi();
  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  unsigned long now = millis();
  if (now - lastMsg > 10000) { // Transmite cada 10 segundos
    lastMsg = now;
    
    // --- 1. LECTURA Y ENVÍO DHT22 (Ambiente) ---
    float hum = dht.readHumidity();
    float tempAmbiente = dht.readTemperature();

    if (!isnan(hum) && !isnan(tempAmbiente)) {
      client.publish("colmena/ambiente/temp", String(tempAmbiente, 2).c_str());
      client.publish("colmena/ambiente/hum", String(hum, 2).c_str());
      Serial.print("Ambiente -> Temp: "); Serial.print(tempAmbiente);
      Serial.print(" °C | Humedad: "); Serial.print(hum); Serial.println(" % [ENVIADOS]");
    } else {
      Serial.println("Ambiente -> ERROR: No se pudo leer el sensor DHT22");
    }
    
    // --- 2. LECTURA Y ENVÍO DS18B20 (Cría) ---
    ds18b20.requestTemperatures();
    float tempCria = ds18b20.getTempCByIndex(0);

    Serial.print("Cría     -> Lectura DS18B20: ");
    Serial.print(tempCria);
    
    // Valida que no sea -127.00 (desconectado) ni 85.00 (error de conversión)
    if (tempCria != -127.00 && tempCria != 85.00 && tempCria > -50.0) {
      client.publish("colmena/cria/temp", String(tempCria, 2).c_str());
      Serial.println(" °C [ENVIADO A MQTT]");
    } else {
      Serial.println(" °C -> ERROR: Sensor desconectado o falta resistencia 4.7kΩ");
    }
    Serial.println("--------------------------------------------------");
  }
}