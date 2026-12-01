#include "LCD.h"
#include <Arduino.h>

// definimos los pines ocupados de la LCD
const int PIN_RS = 16; // selecciona si es un comando (0) o dato (1)
const int PIN_RW = 26; // defina si es lectura (1) o escritura (0)
const int PIN_EN = 22; // pin Enable: permite que la LCD lea los datos

// pines de datos de la lcd
const int PIN_D4 = 18;
const int PIN_D5 = 19;
const int PIN_D6 = 23;
const int PIN_D7 = 25;

// Generamos un pulso de Enable para que la pantalla
// lea los datos en los pines D4-D7.
void lcd_enable() {
    digitalWrite(PIN_EN, LOW);
    delayMicroseconds(1); //espera a que la señal se estabilice, la dejamos en bajo mientras
    digitalWrite(PIN_EN, HIGH);
    delayMicroseconds(2); //lo seteamos en alto para que el enable habilite la señal
    digitalWrite(PIN_EN, LOW);
    delayMicroseconds(2); //lo baja para terminar la lectura
}

//envia 4 bits por cada uno de los pines d4 d5 d6 y d7
void lcd_send(byte dato){
    //separamos los bits
    digitalWrite(PIN_D4, bitRead(dato,0));
    digitalWrite(PIN_D5, bitRead(dato,1));
    digitalWrite(PIN_D6, bitRead(dato,2));
    digitalWrite(PIN_D7, bitRead(dato,3));
    //generamos el pulso enable que necesita para que la lcd lea los bits
    lcd_enable(); //debe esperar a estabilizarse, lee y lo apaga para indicar que ya leyó
}

//funcion para enviar comando a la lacd
void lcd_cmd(byte comando){
    digitalWrite(PIN_RS, LOW);//RS = 0 es un comando
    digitalWrite(PIN_RW, LOW); //RW = 0 es escritura

    //enviamos los primeros 4 bist altos, pues se utiliza mode 4 pin del display
    lcd_send(comando >>4);
    //enviamos los 4 bits altos
    lcd_send(comando & 0x0F);

    delayMicroseconds(60);

    //para limpiar y retornar al inicio ocupamos un delay mas grande
    if (comando == 0x01 || comando == 0x02){
        delay(2);
    }
}

//funcion para enviar un caracter a la pantalla lcd
void lcd_dat(byte dato){
    digitalWrite(PIN_RS, HIGH); // RS = 1 indica un dato
    digitalWrite(PIN_RW, LOW); //con RW = = indicamos escritura en el displat
    
    //enviamos los primeros 4 bist altos, pues se utiliza mode 4 pin del display
    lcd_send(comando >>4);
    //enviamos los 4 bits altos
    lcd_send(comando & 0x0F);

    delayMicroseconds(60);

}

//funcion para inicializar la LCD en modo 4 bits
void lcd_init(){
    //configuramos los pines como salidas
    pinMode(PIN_RS, OUTPUT);
    pinMode(PIN_RW, OUTPUT);
    pinMode(PIN_EN, OUTPUT);

    pinMode(PIN_D4, OUTPUT);
    pinMode(PIN_D5, OUTPUT);
    pinMode(PIN_D6, OUTPUT);
    pinMode(PIN_D7, OUTPUT);
    
    //LA siguiente es una secuencia de inicialización del display
    digitalWrite(PIN_RS, LOW);
    digitalWrite(PIN_RW, LOW);
    digitalWrite(PIN_EN, LOW);
    // delay para esperar que la pantalla encienda
    delay(50);

    // Secuencia de inicializacion HD44780
    // Permite pasar del modo inicial al modo de 4 bits
    lcd_send(0x03);
    delay(5);

    lcd_send(0x03);
    delayMicroseconds(100);

    lcd_send(0x03);
    delayMicroseconds(100);

    lcd_send(0x02);
    delayMicroseconds(100);

    // configuracion de la pantalla
    lcd_cmd(0x28); // 4 bits, 2 filas, 5x8
    lcd_cmd(0x08); // display off
    lcd_cmd(0x01); // se limpia la pantalla
    lcd_cmd(0x06); // aumentar cursor
    lcd_cmd(0x0C); // display on, cursor off
}

//funcion para escribir en pantalla, ubicando el cursor en posicion fila y columna
void lcd_set_cursor(int fila, int columna){
    //revisamos que sea una posicon valida en la matriz del display
    if (fila > 1 || fila < 0 ||
        columna > 15 || columna < 0) {
        return;
    }
    // 1ra fila comienza en 0x80
    if (fila == 0) {
        lcd_cmd(0x80 + columna);
    }
    // 2da fila comienza en 0xC0
    else {
        lcd_cmd(0xC0 + columna);
    }
}

//funcion para escribir un string en pantalla
void lcd_print(String texto){
    //recorrimos el texto caracter por caracter y se lo vamos entregando
    for (int i = 0; i < texto.length(); i++){
        lcd_dat(texto[i]);
    }
}

//funcion para escribir una fila, de 16 caracteres rellenando los espacios
void lcd_print_line(int fila, String texto){
    if (fila <0 || fila >1){
        return;
    }
    //ponemos el cursor al inicio, fila 0
    lcd_set_cursor(fila,0);
    //escribimos el texto (en formato 16 caracteres)
    int i = 0
    while (i <texto.length() && i <16){
        lcd_dat(texto[i]);
        i++;
    }
    //rellenamos los espacios vacios como ' ' para borrar lo printeado nates ( y los cuadrador)
    while (i <16){
        lcd_dat(' ');
        i++;
    }
}

// actualizamos los parametros que le damos de T, R y P
void lcd_update(float temperatura, float referencia, float potencia){
    //se sigue la disposicion/orden dada en la guia
    // 1ra fila, temperatura y referencia
    //String fila1 = "T:" + String(temperatura, 0)
                 + "C R:" + String(referencia, 0) + "C";

    // 2da fila, potencia del ventilador
    String fila2 = "P:" + String(potencia, 1) + "W";

    //printeamos en la lcd los valores
    lcd_print_line(0,fila1);
    lcd_print_line(1,fila2);
}