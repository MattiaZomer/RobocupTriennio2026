/*---------------------LIBRERIE---------------------------*/
  #include "MeAuriga.h"   //librerie Makeblock
  #include <Wire.h>
  //#include <cmath.h>
/*--------------------------------------------------------*/

/*-------------------VALORI DA IMPOSTARE------------------*/

  //HARDWARE
  MeEncoderOnBoard motorDx(SLOT1);        // motore sx
  MeEncoderOnBoard motorSx(SLOT2);        // motore dx
  MeLineFollower lineFinder(PORT_6);        // sensore di linea
  MeColorSensor colorsensorDX(PORT_7);      // sensore di colore dx
  MeColorSensor colorsensorSX(PORT_8);      // sensore di colore sx
  MeUltrasonicSensor ultraFront(PORT_9);   // sensore ultrasuoni frontale
  MeUltrasonicSensor ultraSide(PORT_10);   // sensore ultrasuoni laterale
  
  //SOFTWARE
  #define velocitaMotore 20                //velocità base del motore
  #define CorreggiTraiettoria 50            //valore coefficiente correttivo traiettoria
  #define numeroStatoCorrente 0             //stato iniziale
  #define numeroStatoOld 0                  //stato precedente iniziale

  // MOTORE
    int velBase = velocitaMotore;     // Velocità base motore
/*--------------------------------------------------------------------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------------------------FUNZIONI--------------------------------*/
/*--------------------------------------------------------------------------------------------------------------------------------------*/

  /*---------------------------------------------------------------------------------------------VAIDRITTO--------------------------------*/
  void vaidritto(int vel){
    motorDx.setMotorPwm(-vel);
    motorSx.setMotorPwm(vel);
  }


/*---------------------------------------------------------------------------------------------SETUP------------------------------------*/
void setup() {
  Serial.begin(115200);
  
  /*MAGIA NERA MOTORI*/
    //Set PWM 8KHz
    TCCR1A = _BV(WGM10);
    TCCR1B = _BV(CS11) | _BV(WGM12);
    TCCR2A = _BV(WGM21) | _BV(WGM20);
    TCCR2B = _BV(CS21);
    motorDx.setPulse(9);
    motorSx.setPulse(9);
  /*FINE MAGIA NERA MOTORI */
            


}
/*---------------------------------------------------------------------------------------------LOOP-------------------------------------*/
void loop() {
  vaidritto(100);
}
