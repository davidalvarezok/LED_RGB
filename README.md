# Usando el ADC del ATmega328P
El proyecto consiste en usar el ADC del MCU ATmega328P para la lectura de un Sensor de luz. 
Los datos leidos son numeros de 0 - 1023 que es la escala de luz leida por el sensor, esos
datos se tranformaran en intensidad de los leds del RGB 
## Configuracion del ADC
Tomamos como tension de referencia el AVCC, la tension del MCU (5V), el ADLAR = 0 por defecto
lo que significa que leeremos con las dos partes del registro ADC (ADCL y ADCH)
