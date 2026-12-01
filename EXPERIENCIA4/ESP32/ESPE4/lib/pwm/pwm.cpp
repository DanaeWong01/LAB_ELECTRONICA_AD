#include "pwm.h"
#include <Arduino.h>
//pin de la pwm
const int PIN_PWM = 32;

// configuracion de la PWM
const int PWM_FREQ = 10000; // frecuencia de 10 kHz
const int BITS = 12; //resolucion para los 12 bit 
const int CANAL_PWM = 0; // canal de PWM de la ESP32

const int PWM_MAX = 4095; 

//duty inicial de 50% para que el ventilador encienda correctamente
int duty = 50;
//inicializacion de la pwm
void pwm_init(){
    //configuramos la frecuencia y resoliucion del canal usado
    ledcSetup(CANAL_PWM, PWM_FREQ, BITS);

    //asociamos el canal al pin de salida
    ledcAttachPin(PIN_PWM, CANAL_PWM);
    
    //iniciamos con el duty de 50
    pwm_set_duty(duty);
}

//funcion para actualizar el duty de la pwm
void pwm_set_duty(int porcentaje){
    //limitamos el duty entre 0 y 100
    duty = constrain(porcentaje, 0, 100);

    int valor = duty*PWM_MAX / 100; //para convertir a porcentaje
    //escribimos el nuevo duty en le canal PWM
    ledcWrite(CANAL_PWM, valor);

    Serial.print("Duty: ");
    Serial.print(duty);
    Serial.println("%");
}

// aumenta el duty cada 5
void aumentarDuty() {
    pwm_set_duty(duty + 5);
} //solo utilizada para aplicacion de botones 

// disminuye el duty cada 5
void disminuirDuty() {
    pwm_set_duty(duty - 5);
} //solo utilizada para aplicacion de botones

// obtenemos el duty actual
int pwm_get_duty() {
    return duty;
}