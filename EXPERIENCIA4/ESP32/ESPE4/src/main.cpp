#include <Arduino.h>
#include "LCD.h"  // libreria para la pantalla LCD
#include "pgweb.h" // libreria para el servidor web
#include "adc.h" // libreria para leer el voltaje y calcular temperatura
#include "pwm.h" // libreria para manejar el pwm

#include <freertos/FreeRTOS.h>  // libreria de real time OS
#include <freertos/task.h>      // para tareas
#include <freertos/queue.h>     // para pasar info entre tasks

TaskHandle_t task_controlador;
TaskHandle_t task_interfaz;

//defino una estructura de datos para pasar igno del sistema de un task a otro
struct DatosSistema{
  float temp;
  float ref;
  float pot;
  float control;
};
struct DatosControl {
  float kp;
  float ki;
  float ref;
};
//Cola para los datos
QueueHandle_t colaDatos;
QueueHandle_t colaContr;

//defino la task para el control basado en el tutorial de
// https://randomnerdtutorials.com/esp32-dual-core-arduino-ide/
void tskControl(void *parameter){
  Serial.print("tskControl running on core");
  Serial.println(xPortGetCoreID());

  float err_now = 0.0;
  float err_acumul = 0.0;
  float max_acumul = 300.0;
  float u = 0.0;
  const unsigned u_max = 500;
  
  //parametros del controlador PI
  float kp = 4.0;
  float ki = 1.5;
  float temperatura = 25.0;
  float referencia = 35.0;
  float potencia = 2.4;
  float intervalo = 200.0;

  // la palabra de comunicacion entre los nucleos de la esp
  DatosSistema datos;
  DatosControl datoscontrol; // para recibir kp, ki, ref
  
  //tomamos la cantidad de ticks que ha pasado
  TickType_t tiempo = xTaskGetTickCount();
  while(true) {
    // si recibimos nuevos parametros desde la web, cambiamos los locales
    if (xQueueReceive(colaContr, &datoscontrol, 0) == pdTRUE) { //con delay 0 para no esperar el mensaje
        // Reiniciar integral si cambia la referencia
        if (datoscontrol.ref != referencia) {
            err_acumul = 0.0;
        }
        kp = datoscontrol.kp;
        ki = datoscontrol.ki;
        referencia = datoscontrol.ref;
    }
  
  // Leemos el voltaje desde el adc
  float voltajeMedido = voltaje();
  //convertimos el voltaje a temperatura
  temperatura = temperatura_adc(voltajeMedido);

  //hacemos el lazo de control
  err_now = referencia - temperatura;
  err_acumul+= err_now*(intervalo/1000.0f); // para que ki sea menos sensible expresamos el intervalo en seg
  err_acumul = constrain(err_acumul, -max_acumul, max_acumul);

  u = kp*err_now + ki*err_acumul;
  u = constrain(u,0,0.90*u_max); // preguntar si esto queria decir el profe de hacer constraint a 25% de duty para no apagar ventilador
  u /= u_max;

  //actualizamos la PWM
  pwm_set_duty((1-u)*100.0);

  //hago datos para enviar al otro nucleo
  datos.temp = temperatura;
  datos.ref = referencia;
  datos.pot = 12*0.2*(1-u); //asumimos V_BE = 0v
  datos.control = u;

  //actualizo el Queue
  xQueueOverwrite(colaDatos, &datos);

  //esperemos que pase el intervalo de tiempo
  vTaskDelayUntil(
    &tiempo,
    pdMS_TO_TICKS(intervalo)
  );
  }
}

void tskGUI(void *parameters){
  Serial.print("tskGUI running on core ");
  Serial.println(xPortGetCoreID());

  DatosSistema datos;
  DatosControl datoscontrol;

  //valores iniciales
  datoscontrol.kp = 4.0;
  datoscontrol.ki = 1.5;
  datoscontrol.ref = 35.0;
  //loop
  while(true){
    //tomamos los datos que envia la web
    web_parametros(datoscontrol.kp, datoscontrol.ki, datoscontrol.ref);
    
    //envio al controlador
    xQueueOverwrite(colaContr, &datoscontrol);

    //espero si hay info de la cola(del otro nucleo)
    if (xQueueReceive(colaDatos, &datos, pdMS_TO_TICKS(50)) == pdTRUE){//si no recibo en 50ms paso de largo y leo la web de nuevo
        // actualizamos la pantalla LCd
        lcd_update(datos.temp, datos.ref, datos.pot);

        //enviamos los datos del controlados a la interfaz de la web
        web_mediciones(
          datos.temp, datos.pot
        );
        //mostramos los valores en el monitor serial
        Serial.print("Temperatura: ");
        Serial.print(datos.temp, 1);

        Serial.print(" C | Referencia: ");
        Serial.print(datos.ref);

        Serial.print(" | u: ");
        Serial.println(datos.control);

    
    }
    vTaskDelay(pdMS_TO_TICKS(10));

  }
}

void setup(){
  //inicializacion del sistema comprleto
  Serial.begin(115200);
  delay(500);
  
  //inicializamos el display LCd
  lcd_init();
  lcd_print_line(0, "Iniciando...");
  lcd_print_line(1, "Espe ESP32");

  //inicializamos el adc
  adc_init();
  //inicializamos el servidor web
  web_init();
  //inicializamos el controlador pwm
  pwm_init();
  delay(1000);

  //especifico la cola, el tamaño
  colaDatos = xQueueCreate(1, sizeof(DatosSistema));
  colaContr = xQueueCreate(1, sizeof(DatosControl));

  BaseType_t controlador = xTaskCreatePinnedToCore(
             tskControl,            /* Task function. */
             "Control",             /* name of task. */
             4096,                  /* Stack size of task */
             NULL,                  /* parameter of the task */
             3,                     /* priority of the task */
             &task_controlador,     /* Task handle to keep track of created task */
             1);                    /* pin task to core 0 */
    
    BaseType_t interfaz = xTaskCreatePinnedToCore(
             tskGUI,                /* Task function. */
             "Vision",              /* name of task. */
             4096,                  /* Stack size of task */
             NULL,                  /* parameter of the task */
             1,                     /* priority of the task */
             &task_interfaz,        /* Task handle to keep track of created task */
             0);                    /* pin task to core 0 */
    Serial.println("Sistema inicializado");

}
void loop(){
  //no hacemos nada en el loop, todo esta en las tareas
  vTaskDelay(pdMS_TO_TICKS(1000));
}