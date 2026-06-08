#include "version.h"
#include "key.h"
#include "relay.h"
#include "exti.h"
#include "light.h"
#include "temp.h"

void setup()
{
    Serial.begin(115200);

    delay(1000);

    key_init();

    relay_init();

    exti_init();

    Serial.println("System Start");

    Serial.println("AUTO MODE");

    light_init();

    temp_init();
}

void loop()
{
    key2_scan();

    bool key1_state =
    digitalRead(key1_pin);

    // 总开关关闭
if(!key1_state)
{
    relay_mode = 0;

    auto_mode = true;

    temp_reset();

    relay_all_off();

    delay(100);

    return;
}

    // 自动模式
if(auto_mode)
{
    light_update();

    temp_update();
}
else
{
    relay_update(
        key1_state,
        relay_mode
    );
}

    static bool last_auto_mode =
    auto_mode;

    if(last_auto_mode != auto_mode)
    {
        last_auto_mode = auto_mode;

        if(auto_mode)
        {
            Serial.println(
            "AUTO MODE");
        }
        else
        {
            Serial.println(
            "MANUAL MODE");
        }
    }
static unsigned long lastPrint = 0;

if(millis() - lastPrint > 1000)
{
    lastPrint = millis();

    Serial.println();

    Serial.println(
    "========================");

    Serial.print("MODE : ");
    Serial.println(
    auto_mode ?
    "AUTO" :
    "MANUAL");

    Serial.print("KEY1 : ");
    Serial.println(
    key1_state ?
    "ON" :
    "OFF");

    Serial.print("ADC  : ");
    Serial.println(light_adc);

    Serial.print("VOLT : ");
    Serial.println(light_voltage);

    Serial.print("TEMP : ");
    Serial.print(current_temp);
    Serial.println(" C");

    Serial.println(
    "========================");
}

    delay(20);

}