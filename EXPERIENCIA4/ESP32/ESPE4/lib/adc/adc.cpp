#include "adc.h"
#include <Arduino.h>

// recordar acondicionar la senal entre 0.3 y 3V (con acondicionador)
// 0 grados son 0.3V y 100 grados son 3V
// remapeamos para el adc, considerando que se recibe
// V_adc = 0.3 + (3-0.3)*T/100, con T siendo la temperatura

const int PIN_ADC = 34; //pin de lectura del adc de la ESP
const float V_min = 0.3;
const float V_max = 3.0;
const float T_min = 0.0; //rango del sensor
const float T_max = 100.0; //rango del sensor

//inicializacion del adc de la esp
void adc_init() {
    pinMode(PIN_ADC, INPUT); 
    analogReadResolution(12); //adc resolucion de 12 bits (para 4095)
    analogSetPinAttenuation(PIN_ADC, ADC_11db); //configuramos atenuacion
}

//leemos el voltaje del adc
float voltaje(){
    float vt = 0;
    int muestras = 20; //recogemos cada 20 muestras

    //tomamos varias mediciones para reducir el ruido de la medicion
    for (int i = 0; i <muestras; i++) {
        //ocupamos analogreadmillivolts para recuperar medidas en milivotls
        vt += analogReadMilliVolts(PIN_ADC);

    }
    //calculamos el promedio y convertimos a volts
    //asi tenemos una medicion mas limpia del voltaje del adc (del sensor)
    float voltaje = (vt/muestras)/1000.0;

    return voltaje;
}

//pasamos de voltaje a temperatura en celsius
float temperatura_adc(float voltaje){
    //usamos la relacion lineal del acondicionador de senal
    float temperatura = T_min+ (voltaje-V_min)*(T_max-T_min)/(V_max-V_min);
    //este if es para no printear temperaturas negativas que salgan del rango
    //de medicion del adc, fijando el minimo en 0
    if (temperatura < T_min){
        temperatura = T_min;
    }
    return temperatura;
}