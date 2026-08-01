This is a light pollution sensor using an ESP32 as an MCU (other MCUs can be used). it uses a TSL2591 Lux sensor through I2C to gather IR and Visible light it then converts lux to an SQM value measure in mag/arc^2, using this formula: 15 - 2.5log(lux). the SQM or sky quality meter is then scaled on the bortle scale (a scale for night sky darkness). the sensor is controlled through UART commands. The commands syntax goes as follows


Sensing to enable the sesnor
SENSE n
n: number of iterations
it will output an average of ir,visible,full,lux, and SQM

GAIN (level)

will set the GAIN of the sensor to different levels (LOW,MED,HIGH,MAX)

INTTIME (time)

Will set the Integration time of the sesnor (shutter speed) can only be these values(100,200,300,400,500,600)

STATUS

Simple device check it will print
Device OK
