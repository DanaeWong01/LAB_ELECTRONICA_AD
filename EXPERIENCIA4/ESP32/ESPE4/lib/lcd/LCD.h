#include <Arduino.h>
#ifndef _LCD_H_
#define _LCD_H_

//libreria para manejar el display LCD
//funciones solicitadas
void lcd_init();
void lcd_cmd(byte comando);
void lcd_dat(byte dato);

//funciones adicionales para escribir en la lcd
void lcd_set_cursor(int fila, int columna);
void lcd_print(String texto);
void lcd_print_line(int fila, String texto);

//funcion para actuailzar parametros
void lcd_update (float temperatura, float referencia, float potencia);

#endif