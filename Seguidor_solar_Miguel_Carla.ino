#include <Servo.h>

//Definiendo Servomotor base
Servo servo_base; 
int servo_base_pos = 0; 
int servo_base_lim_sup = 170;
int servo_base_lim_inf = 10;

//Definiendo Servomotor lateral
Servo servo_lateral; 
int servo_lateral_pos = 0; 
int servo_lateral_lim_sup = 170;
int servo_lateral_lim_inf = 10;

//Asigando fotoresisenticas
int superior_dch = A0;
int inferior_dch = A1;
int superior_izq = A3;
int inferior_izq = A4;

//Definicion y inicialización de los valores de las fotoresistencias
int valor_sup_dch;
int valor_sup_izq;
int valor_inf_dch;
int valor_inf_izq;

 void setup (){
  Serial.begin(9600);
  //Inicialización del servo de la base
  servo_base.attach(3);
  servo_base.write(servo_base_lim_inf);
   
  //Inicialización del servo lateral
  servo_lateral.attach(5);
  servo_lateral.write(servo_lateral_lim_inf);
   
  delay(5);
 }

void loop(){
  //Leer la posición de los servomotores
  servo_base_pos = servo_base.read();
  servo_lateral_pos = servo_lateral.read();
  
  //Entradas de valores de las fotoresistencias
  valor_sup_dch = analogRead(superior_dch);
  valor_sup_izq = analogRead(superior_izq);
  valor_inf_dch = analogRead(inferior_dch);
  valor_inf_izq = analogRead(inferior_izq);

  delay(1);

  //Si el valor de la fotoresistencia superior derecha es menor 
  //que el de la inferior derecha o el valor de la fotoresistencia
  //superior izquierda es menor que el de la inferior izquierda
  //disminuimos la inclinación del panel solar
  if (valor_sup_dch > valor_inf_dch || valor_sup_izq > valor_inf_izq){
    if (servo_lateral_pos > servo_lateral_lim_inf){
      servo_lateral_pos = servo_lateral_pos - 1;
      servo_lateral.write(servo_lateral_pos);
    }
    delay(10);
  }
  //Si el valor de la fotoresistencia inferior derecha es menor 
  //que el de la superior derecha o el valor de la fotoresistencia
  //inferior izquierda es menor que el de la superior izquierda
  //aumentamos la inclinación del panel solar
  else if (valor_inf_dch > valor_sup_dch || valor_inf_izq > valor_sup_izq){
    if (servo_lateral_pos < servo_lateral_lim_sup){
      servo_lateral_pos = servo_lateral_pos + 1;
      servo_lateral.write(servo_lateral_pos);
    }
    delay(10);
  }

  //Si el valor de la fotoresistencia superior derecha es menor 
  //que el de la superior izquierda o el valor de la fotoresistencia
  //inferior izquierda es menor que el de la inferior derecha
  //giramos el panel hacia la izquierda
  if (valor_sup_dch > valor_sup_izq || valor_inf_dch > valor_inf_izq){
    if (servo_base_pos > servo_base_lim_inf){
      servo_base_pos = servo_base_pos - 1;
      servo_base.write(servo_base_pos);
    }
    delay(10);
  }
  //Si el valor de la fotoresistencia superior izquierda es menor 
  //que el de la superior derecha o el valor de la fotoresistencia
  //inferior izquierda es menor que el de la inferior derecha
  //giramos el panel hacia la derecha
  else if (valor_sup_izq > valor_sup_dch || valor_inf_izq > valor_inf_dch){
    if (servo_base_pos < servo_base_lim_sup){
      servo_base_pos = servo_base_pos + 1;
      servo_base.write(servo_base_pos);
    }
    delay(10);
  }
  delay(100);
}