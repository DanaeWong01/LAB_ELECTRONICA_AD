#ifndef adc_h
#define adc_h

void adc_init(); //funcion para inicializar el adc
float voltaje(); //para recuperar el voltaje medidio desde el adc
float temperatura_adc(float voltaje); //para sacar la temperatura a partir del voltaje

#endif