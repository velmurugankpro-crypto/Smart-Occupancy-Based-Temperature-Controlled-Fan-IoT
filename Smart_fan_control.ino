#include <SoftwareSerial.h>

SoftwareSerial esp8266(10,11);

String apiKey = "YOUR_WRITE_API_KEY";

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

int pirPin = 2;
int tempPin = A0;
int motorPin = 3;

float temperature;
int fanSpeed;

float fanPower = 60.0;
unsigned long runTime = 0;
float energyWh = 0;

void setup()
{
Serial.begin(9600);
esp8266.begin(115200);

pinMode(pirPin,INPUT);
pinMode(motorPin,OUTPUT);

connectWiFi();
}

void loop()
{

int pirState = digitalRead(pirPin);

int tempReading = analogRead(tempPin);
float voltage = tempReading*(5.0/1023.0);
temperature = (voltage-0.5)*100;

if(pirState == HIGH)
{
if(temperature < 28)
fanSpeed = 0;

else if(temperature < 30)
fanSpeed = 40;

else if(temperature < 33)
fanSpeed = 70;

else
fanSpeed = 100;
}
else
fanSpeed = 0;

int pwmValue = map(fanSpeed,0,100,0,255);
analogWrite(motorPin,pwmValue);

if(fanSpeed>0)
runTime++;

energyWh = (fanPower * runTime)/3600.0;

sendData();

delay(15000);
}

void connectWiFi()
{

sendCommand("AT",5,"OK");
sendCommand("AT+CWMODE=1",5,"OK");

String cmd="AT+CWJAP=\"";
cmd+=ssid;
cmd+="\",\"";
cmd+=password;
cmd+="\"";

sendCommand(cmd,20,"OK");
}

void sendData()
{

String data = "GET /update?api_key=" + apiKey;

data += "&field1=" + String(temperature);
data += "&field2=" + String(fanSpeed);
data += "&field3=" + String(energyWh);

sendCommand("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80",15,"OK");

String cmd="AT+CIPSEND=";
cmd+=data.length()+2;

sendCommand(cmd,4,">");

esp8266.println(data);

sendCommand("AT+CIPCLOSE",5,"OK");
}

void sendCommand(String command,int maxTime,char readReplay[])
{

Serial.print("Command: ");
Serial.println(command);

esp8266.println(command);

long int time=millis();

while((time+maxTime*1000)>millis())
{
while(esp8266.available())
{
Serial.write(esp8266.read());
}
}
}