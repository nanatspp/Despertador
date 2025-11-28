#include <WiFi.h>
#include <time.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "handlewifi.h" 

const long  gmtOffset_sec = -3 * 3600;
const int   daylightOffset_sec = 0; 

#define LED_PIN 2      
#define BUTTON_PIN 4   

LiquidCrystal_I2C lcd(0x27, 16, 4); 

int alarmeHora = 0;
int alarmeMinuto = 0;
bool alarmeAtivo = false;       
bool alarmeDisparado = false;   
int ultimoSegundo = -1;         

const char* meses[] = {
  "Janeiro", "Fevereiro", "Marco", "Abril", "Maio", "Junho",
  "Julho", "Agosto", "Setembro", "Outubro", "Novembro", "Dezembro"
};

void configurarAlarmeUsuario();
void verificarAlarme(struct tm t);
void mostrarDataHoraLCD(struct tm t);

void setup() {
  Serial.begin(115200);
  
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  digitalWrite(LED_PIN, LOW);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Iniciando...");

  lcd.setCursor(0, 1);
  lcd.print("Conectando WiFi");
  
  connectionWifi();

  lcd.clear();
  if (WiFi.status() == WL_CONNECTED) {
    lcd.print("WiFi OK!");
  } else {
    lcd.print("WiFi Falhou :(");
    delay(2000);
  }
  delay(1000);

  lcd.setCursor(0, 1);
  lcd.print("Buscando Hora...");
  configTime(gmtOffset_sec, daylightOffset_sec, "pool.ntp.org", "time.nist.gov");
  
  struct tm timeinfo;
  
  int tentativas = 0;
  while(!getLocalTime(&timeinfo) && tentativas < 5){
    Serial.println("Tentando obter hora...");
    delay(1000);
    tentativas++;
  }
  
  if (tentativas >= 5) {
     lcd.clear();
     lcd.print("Erro NTP");
     delay(2000);
  }

  // --- Pedir horário ---
  configurarAlarmeUsuario();

  lcd.clear();
}

void loop() {
 
  reconnectionWifi(); 

  struct tm timeinfo;
  if(!getLocalTime(&timeinfo)){

    return;
  }

  verificarAlarme(timeinfo);

  if (timeinfo.tm_sec != ultimoSegundo) {
    mostrarDataHoraLCD(timeinfo);
    ultimoSegundo = timeinfo.tm_sec;
  }

  delay(10); 
}

// ---  Auxiliares ---

void configurarAlarmeUsuario() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Abra o Serial");
  lcd.setCursor(0, 1);
  lcd.print("p/ configurar");
  
  Serial.println("\n--- CONFIGURAÇÃO DO ALARME ---");
  Serial.println("Digite a HORA do alarme (0-23):");
  
  while (Serial.available() == 0) { delay(100); }
  alarmeHora = Serial.parseInt();
  while(Serial.available()) Serial.read();
  
  Serial.print("Hora: ");
  Serial.println(alarmeHora);

  Serial.println("Digite os MINUTOS do alarme (0-59):");
  while (Serial.available() == 0) { delay(100); }
  alarmeMinuto = Serial.parseInt();
  while(Serial.available()) Serial.read();

  Serial.print("Minuto: ");
  Serial.println(alarmeMinuto);
  
  alarmeAtivo = true;
  Serial.println("Alarme Configurado!");
}

void verificarAlarme(struct tm t) {

  if (digitalRead(BUTTON_PIN) == LOW) {
    if (alarmeDisparado) {
      alarmeDisparado = false;
      alarmeAtivo = false; 
      lcd.backlight();     
      digitalWrite(LED_PIN, LOW);
      Serial.println("Alarme parado.");
    }
  }

  if (alarmeAtivo && !alarmeDisparado) {
    if (t.tm_hour == alarmeHora && t.tm_min == alarmeMinuto && t.tm_sec == 0) {
      alarmeDisparado = true;
    }
  }

  if (alarmeDisparado) {
    unsigned long currentMillis = millis();
    if ((currentMillis / 500) % 2 == 0) {
      lcd.noBacklight();
      digitalWrite(LED_PIN, HIGH);
    } else {
      lcd.backlight();
      digitalWrite(LED_PIN, LOW);
    }
  }
}

void mostrarDataHoraLCD(struct tm t) {

  lcd.setCursor(0, 0);
  if(t.tm_mday < 10) lcd.print("0");
  lcd.print(t.tm_mday);
  lcd.print(" ");
  lcd.print(meses[t.tm_mon]);

  for(int i=0; i < (16 - (3 + strlen(meses[t.tm_mon]))); i++) lcd.print(" ");
  
  lcd.setCursor(0, 1);
  if(t.tm_hour < 10) lcd.print("0");
  lcd.print(t.tm_hour);
  lcd.print(":");
  if(t.tm_min < 10) lcd.print("0");
  lcd.print(t.tm_min);
  lcd.print(":");
  if(t.tm_sec < 10) lcd.print("0");
  lcd.print(t.tm_sec);
  
  lcd.print(" ");
  lcd.print(alarmeAtivo ? "A" : "D");
  
  lcd.print(alarmeHora < 10 ? "0" : "");
  lcd.print(alarmeHora);
  lcd.print(alarmeMinuto < 10 ? "0" : "");
  lcd.print(alarmeMinuto);
}

// #include <Arduino.h>
// #include <WiFi.h> 
// #include <handlewifi.h>
// #include <ezTime.h>

// const unsigned long intervalForConnection = 5000;
// const unsigned long intervalForReconnection = 5000;
// Timezone sp;

// void setup() {
//   Serial.begin(115200);

//   connectionWifi(); 
  
//   waitForSync();

//   sp.setLocation("America/Sao_Paulo");
//   Serial.print("\n");
// 	Serial.println(sp.dateTime("\\H\\o\\j\\e \\é l, d \\d\\e F \\d\\e Y, \\a\\g\\o\\r\\a \\s\\ã\\o h:i:s - A \\(\\B\\R\\T\\)\\"));  
// }

// void loop() {
//   reconnectionWifi(); 

//   if (minuteChanged()) {
// 	  Serial.println(sp.dateTime("\\H\\o\\j\\e \\é l, d \\d\\e F \\d\\e Y, \\a\\g\\o\\r\\a \\s\\ã\\o h:i:s - A \\(\\B\\R\\T\\)\\"));  
//   }
// }
