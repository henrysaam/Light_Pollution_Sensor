#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_TSL2591.h>


#define LEDPIN 2
// Create sensor object
Adafruit_TSL2591 tsl = Adafruit_TSL2591(2591);

void configureSensor()
{
    // Gain settings:
    // TSL2591_GAIN_LOW
    // TSL2591_GAIN_MED
    // TSL2591_GAIN_HIGH
    // TSL2591_GAIN_MAX
    tsl.setGain(TSL2591_GAIN_MED);

    // Integration times:
    // TSL2591_INTEGRATIONTIME_100MS
    // TSL2591_INTEGRATIONTIME_200MS
    // TSL2591_INTEGRATIONTIME_300MS
    // TSL2591_INTEGRATIONTIME_400MS
    // TSL2591_INTEGRATIONTIME_500MS
    // TSL2591_INTEGRATIONTIME_600MS
    tsl.setTiming(TSL2591_INTEGRATIONTIME_400MS);
}
void EnableSensor(int num)
{
    uint32_t avgir = 0; //declaration of averages
    uint32_t avgfull = 0;
    uint32_t avgvisible = 0;
    float avglux = 0;
    float avgSQM = 0;
    for(int i=0;i<num;i++){

    
    // Get a full luminosity reading
    uint32_t lum = tsl.getFullLuminosity();

    // Split into channels
    
    uint16_t ir = lum >> 16;
    avgir += ir;
    uint16_t full = lum & 0xFFFF;
    avgfull += full;
    uint16_t visible = full - ir;
    avgvisible += visible;

    // Calculate lux
    float lux = tsl.calculateLux(full, ir);
    avglux += lux;
    float SQM = 15 - 2.5*log10(lux);
    avgSQM += SQM;
    
    }
    avgir /= num; //average IR
    avgfull /= num;
    avgvisible /=num;
    avglux /= num;
    avgSQM /= num;
    
    Serial.println("------------------------");
    Serial.print("SENSE ");
    Serial.println(num);
    Serial.print("Average Visible: ");
    Serial.println(avgvisible);

    Serial.print("Average IR: ");
    Serial.println(avgir);

    Serial.print("Average Full Spectrum: ");
    Serial.println(avgfull);

    Serial.print("Avergae Lux: ");
    Serial.print(avglux, 6);
    Serial.println(" lx");

    Serial.print("Average SQM: ");
    Serial.print(avgSQM, 6);
    Serial.println(" mag/arcsec^2");
    if(avgSQM >= 21.9){
        Serial.println("Bortle class: 1 ");
    }
    else if(avgSQM >= 21.7){
        Serial.println("Bortle class: 2 ");
    }
    else if(avgSQM >= 21.3){
        Serial.println("Bortle class: 3 ");
    }
    else if(avgSQM >= 20.8){
        Serial.println("Bortle class: 4 ");
    }
    else if(avgSQM >= 20.3){
        Serial.println("Bortle class: 5 ");
    }
    else if(avgSQM >= 19.5){
        Serial.println("Bortle class: 6 ");
    }
    else if(avgSQM >= 18.8){
        Serial.println("Bortle class: 7 ");
    }
    else if(avgSQM >= 18.0){
        Serial.println("Bortle class: 8 ");
    }
    else {
        Serial.println("Bortle class: 9 ");
    }
    
}
void setup()
{
    pinMode(LEDPIN , OUTPUT);
    digitalWrite(LEDPIN, LOW);
    Serial.begin(115200);
    delay(1000);
    

    Wire.begin();    // SDA = GPIO21, SCL = GPIO22

    if (!tsl.begin())
    {
        Serial.println("TSL2591 not found.");
        while (1);
    }

    Serial.println("TSL2591 Found!");

    configureSensor();
}

void loop()
{
    
    
    if (Serial.available()>0){

        String command = Serial.readStringUntil('\n');
        if(command.startsWith("SENSE")){
            int num = command.substring(6).toInt();
            EnableSensor(num);
        }
        else if(command.startsWith("GAIN")){
            String level = command.substring(5,7);
            
            if(level == "LOW"){
                tsl.setGain(TSL2591_GAIN_LOW);
                Serial.println("Set Gain to LOW");
            }
            else if(level == "MED"){
                tsl.setGain(TSL2591_GAIN_MED);
                Serial.println("Set Gain to MED");
            }
            else if(level == "HIGH"){
                tsl.setGain(TSL2591_GAIN_HIGH);
                Serial.println("Set Gain to HIGH");
            }
            else if(level == "MAX"){
                tsl.setGain(TSL2591_GAIN_MAX);
                Serial.println("Set Gain to MAX");
            }
        }
        
        else if(command.startsWith("STATUS")){
            Serial.println("Device OK");
        }
        else if(command.startsWith("INTTIME")){
             uint16_t inttime = command.substring(8,11).toInt();
            if (inttime == 100){
                tsl.setTiming(TSL2591_INTEGRATIONTIME_100MS);
                Serial.println("Integration time set to 100ms");
            }
            else if (inttime == 200){
                tsl.setTiming(TSL2591_INTEGRATIONTIME_200MS);
                Serial.println("Integration time set to 200ms");
            }
            else if (inttime == 300){
                tsl.setTiming(TSL2591_INTEGRATIONTIME_300MS);
                Serial.println("Integration time set to 300ms");
            }
            else if (inttime == 400){
                tsl.setTiming(TSL2591_INTEGRATIONTIME_400MS);
                Serial.println("Integration time set to 400ms");
            }
            else if (inttime == 500){
                tsl.setTiming(TSL2591_INTEGRATIONTIME_500MS);
                Serial.println("Integration time set to 500ms");
            }
            else if (inttime == 600){
                tsl.setTiming(TSL2591_INTEGRATIONTIME_600MS);
                Serial.println("Integration time set to 600ms");
            }
           
        }
        else {
            Serial.print("Invalid format: ");
            Serial.println(command);
            }
            
            }

        }

    