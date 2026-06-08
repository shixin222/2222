#include "temp.h"
#include "relay.h"

#include <OneWire.h>
#include <DallasTemperature.h>

#define TEMP_PIN 10

// 温度阈值
#define FAN_ON_TEMP   31.0
#define FAN_OFF_TEMP  30.0
float current_temp = 0;
bool fan_state = false;
OneWire oneWire(TEMP_PIN);
DallasTemperature sensors(&oneWire);


void temp_init()
{
    sensors.begin();

    Serial.print("DS18B20 Count = ");
    Serial.println(sensors.getDeviceCount());
}

void temp_update()
{
    static unsigned long lastRead = 0;

if(millis() - lastRead < 500)
{
    return;
}

    lastRead = millis();

    sensors.requestTemperatures();

    float temp =
    sensors.getTempCByIndex(0);

static float last_temp = -100;

if(abs(temp - last_temp) > 0.1)
{
current_temp = temp;
    Serial.print(temp);
    Serial.println(" C");

    last_temp = temp;
}



if(!fan_state && temp > FAN_ON_TEMP)
    {
        fan_state = true;

        digitalWrite(relay2_pin, HIGH);

        Serial.println("FAN ON");
    }

if(fan_state && temp < FAN_OFF_TEMP)
    {
        fan_state = false;

        digitalWrite(relay2_pin, LOW);

        Serial.println("FAN OFF");
    }
}
void temp_reset()
{
    fan_state = false;
}