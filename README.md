This is the code for a Light pollution sensor. The sensor is a TSL2591 Lux sensor, and the microcontroller is an ESP32

For sensing, the TSL2591 chip sends a low and high lux reading, which I will convert to Mag/arcsec 
using this formula: mag/arcsec^2 = -2.5*log(lux)=12.6
Then I will convert that to a Bortle scale, which is on this website:https://www.researchgate.net/figure/Levels-of-the-Bortles-dark-skies-scale-with-the-corresponding-sky-brightness-magnitude_fig1_337547281
