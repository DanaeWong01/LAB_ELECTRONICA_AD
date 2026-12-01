#ifndef pwm_H
#define pwm_H

void pwm_init(); //para inicializar la pwm

//para actualizar el duty entre 0  y 100%
void pwm_set_duty(int porcentaje);

//para aumentar o disminuir duty (esto era sol para los botones)
void aumentarDuty();
void disminuirDuty();

//recuperar el porcentaje de duty actual
int pwm_get_duty();

#endif
