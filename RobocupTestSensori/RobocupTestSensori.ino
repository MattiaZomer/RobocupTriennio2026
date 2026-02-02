/*---------------------LIBRERIE---------------------------*/
  #include <Adafruit_NeoPixel.h> // Includi la libreria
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
  #define PIN       44            // Pin di Arduino
  #define NUMPIXELS 12            // Numero di pixel
  Adafruit_NeoPixel ring(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800); // Crea l'oggetto ring
  #define velocitaMotore 20                //velocità base del motore
  #define CorreggiTraiettoria 50            //valore coefficiente correttivo traiettoria
  #define numeroStatoCorrente 0             //stato iniziale
  #define numeroStatoOld 0      //stato precedente iniziale

  
/*--------------------------------------------------------*/

/*------------------DICHIARAZIONI VARIABILI---------------*/
  enum Stato {          // definizione degli STATI DELL'AUTOMA
    TestSensori,         // 0
    Dritto,             // 1
    Curva,              // 2 
    IncrocioDritto,     // 3
    IncrocioDx,         // 4
    IncrocioSx,         // 5
    IncrocioU,          // 6
    GomitoDx,           // 7
    GomitoSx,           // 8
    Tratteggio,         // 9
    Ricerca,            //10
    Salita,             //11
    Discesa,            //12
    Ostacolo,           //13
    InizioArena,        //14
    CercaUscita,        //15
    FineArena,          //16
    Finish              //17
    };
  Stato statoCorrente = numeroStatoCorrente;  // variabile per controllare la situazione attuale
  Stato statoOld = numeroStatoOld;            // variabile per ricordare il vecchio stato

  // MOTORE
    int velBase = velocitaMotore;     // Velocità base motore
    float kp = CorreggiTraiettoria;   // Coefficiente correttivo traiettoria
    float correction;                 //correzione traiettorie
    float error = 0.0;                //errore traiettori
    int pwmSX;                        //modulazione motore Sx
    int pwmDX;                        //modulazione motore Dx
    
  //TEMPO E GIROSCOPIO
    long time0,time;              // tempo iniziale e attuale
    MeGyro gyro;                  // variabile giroscopio
    float asseX0, asseY0, asseZ0; // posizione assi giroscopio all'accensione
    float asseX, asseY, asseZ;    // posizione assi giroscopio 
    float rollX, pitchY, yawZ;    // rotazioni lungo assi

  // SEGUILINEA
    int seguilinea;           // variabile per seguilinea (S1_IN_S2_IN / S1_IN_S2_OUT / S1_OUT_S2_IN / S1_OUT_S2_OUT)

  // SENSORI COLORE DX & SX
    uint8_t colorDX, colorSX;   //  Risultati sensori colore 
    uint16_t redvalueDX=0,greenvalueDX=0,bluevalueDX=0,colorvalueDX=0;
    uint16_t redvalueSX=0,greenvalueSX=0,bluevalueSX=0,colorvalueSX=0;
    long colorcodeDX=0,colorcodeSX=0;

  // ULTRASUONI
  float distFronte, distLato; // distanza sensori ultrasuoni

/*--------------------------------------------------------*/


/*--------------------------------------------------------------------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------------------------TEST SENSORI----------------------------*/
/*--------------------------------------------------------------------------------------------------------------------------------------*/


  /*---------------------------------------------------------------------------------------TEST GIROSCOPIO--------------------------------*/
  void testgyro()
  {
    time = millis() - time0;             //tempo attuale
    
    asseX0 = asseX;               //posizione asse X precedente
    asseY0 = asseY;               //posizione asse Y precedente
    asseZ0 = asseZ;               //posizione asse Z precedente
    
    gyro.update();
    asseX = gyro.getAngleX();   //posizione asse X iniziale
    asseY = gyro.getAngleY();   //posizione asse Y iniziale
    asseZ = gyro.getAngleZ();   //posizione asse Z iniziale
    rollX = asseX - asseX0;     // rotazione asse X
    pitchY = asseY - asseY0;    // rotazione asse Y
    yawZ = asseZ - asseZ0;      // rotazione asse Z

    Serial.print(time);
    Serial.println("  -------GIROSCOPIO--------");
    Serial.print("X:");
    Serial.print(asseX);
    Serial.print(" Y:");
    Serial.print(asseY);
    Serial.print(" Z:");
    Serial.println(asseZ);
    Serial.print("RollX:");
    Serial.print(rollX);
    Serial.print(" PitchY:");
    Serial.print(pitchY);
    Serial.print(" YawZ:");
    Serial.println(yawZ);
  }

  /*---------------------------------------------------------------------------------------TEST SEGUILINEA-----------------------------*/
  void testlinefollower()
  {
    time = millis() - time0;             //tempo attuale
    
    seguilinea = lineFinder.readSensors();
    Serial.print(time);
    Serial.println("  -------SEGUILINEA--------");
    switch(seguilinea)
    {
      case S1_IN_S2_IN: Serial.println("S1 IN; S2 IN"); break;
      case S1_IN_S2_OUT: Serial.println("S1 IN; S2 OUT"); break;
      case S1_OUT_S2_IN: Serial.println("S1 OUT; S2 IN"); break;
      case S1_OUT_S2_OUT: Serial.println("S1 OUT; S2 OUT"); break;
      default: break;
    }

  }

  /*---------------------------------------------------------------------------------------TEST SENSORI COLORE-----------------------------*/
  void testcolorsensors()
  {
    //DESTRO
      time = millis() - time0;             //tempo attuale
      colorDX = colorsensorDX.ColorIdentify();
      redvalueDX   = colorsensorDX.ReturnRedData();
      greenvalueDX = colorsensorDX.ReturnGreenData();
      bluevalueDX  = colorsensorDX.ReturnBlueData();
      colorvalueDX = colorsensorDX.ReturnColorData();
      colorcodeDX = colorsensorDX.ReturnColorCode();//RGB24code

      Serial.print(time);
      Serial.println("  -------SENSORE COLORE DESTRO--------");
      Serial.print("RedDX:");
      Serial.print(redvalueDX);
      Serial.print("\t");
      Serial.print("Green:");
      Serial.print(greenvalueDX);
      Serial.print("\t");
      Serial.print("Blue:");
      Serial.print(bluevalueDX);
      Serial.print("\t");
      Serial.print("ColorValue:");
      Serial.print(colorvalueDX);
      Serial.print("\t");
      Serial.print("Color result:");
      switch(colorDX)
      {
        case BLACK:
        Serial.print("BLACK");
        break;
        case BLUE:
        Serial.print("BLUE");
        break;
        case YELLOW:
        Serial.print("YELLOW");
        break;
        case GREEN:
        Serial.print("GREEN");
        break;
        case RED:
        Serial.print("RED");
        break;
        case WHITE:
        Serial.print("WHITE");
        break;
        default:
        Serial.print("I don't know");
        break;    
      }
      Serial.print("\t");
      Serial.print("code:");
      Serial.println(colorcodeDX,HEX); 
      
    //SINISTRO
      time = millis() - time0;             //tempo attuale
      colorSX = colorsensorSX.ColorIdentify();
      redvalueSX   = colorsensorSX.ReturnRedData();
      greenvalueSX = colorsensorSX.ReturnGreenData();
      bluevalueSX  = colorsensorSX.ReturnBlueData();
      colorvalueSX = colorsensorSX.ReturnColorData();
      colorcodeSX = colorsensorSX.ReturnColorCode();//RGB24code
      
      Serial.print(time);
      Serial.println("  -------SENSORE COLORE SINISTRO--------");
      Serial.print("RedSX:");
      Serial.print(redvalueSX);
      Serial.print("\t");
      Serial.print("Green:");
      Serial.print(greenvalueSX);
      Serial.print("\t");
      Serial.print("Blue:");
      Serial.print(bluevalueSX);
      Serial.print("\t");
      Serial.print("ColorValue:");
      Serial.print(colorvalueSX);
      Serial.print("\t");
      Serial.print("colorResults:");
      switch(colorSX)
      {
        case BLACK:
        Serial.print("BLACK");
        break;
        case BLUE:
        Serial.print("BLUE");
        break;
        case YELLOW:
        Serial.print("YELLOW");
        break;
        case GREEN:
        Serial.print("GREEN");
        break;
        case RED:
        Serial.print("RED");
        break;
        case WHITE:
        Serial.print("WHITE");
        break;
        default:
        Serial.print("I don't know");
        break;    
      }
      Serial.print("\t");
      Serial.print("code:");
      Serial.println(colorcodeSX,HEX); 
  }

  /*---------------------------------------------------------------------------------------TEST ULTRASUONI-----------------------------*/
  void testultrasuoni()
  {
    time = millis() - time0;             //tempo attuale
    distFronte = ultraFront.distanceCm(); 
    Serial.print(time);
    Serial.println("  -------ULTRASUONI FRONTALE--------");
    Serial.print("Distance : ");
    Serial.print(distFronte);
    Serial.println(" cm");

    time = millis() - time0;             //tempo attuale
    distLato = ultraSide.distanceCm();
    Serial.print(time);
    Serial.println("  -------ULTRASUONI LATERALE--------");
    Serial.print("Distance : ");
    Serial.print(distLato);
    Serial.println(" cm");
  }


/*--------------------------------------------------------------------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------------------------FUNZIONI--------------------------------*/
/*--------------------------------------------------------------------------------------------------------------------------------------*/

  /*---------------------------------------------------------------------------------------------VAIDRITTO--------------------------------*/
  void vaidritto() {

    redvalueDX   = colorsensorDX.ReturnRedData();
    greenvalueDX = colorsensorDX.ReturnGreenData();
    bluevalueDX  = colorsensorDX.ReturnBlueData();
    redvalueSX   = colorsensorSX.ReturnRedData();
    greenvalueSX = colorsensorSX.ReturnGreenData();
    bluevalueSX  = colorsensorSX.ReturnBlueData();

    switch (seguilinea) {
      case S1_IN_S2_IN: // IN se rileva nero, OUT se non lo rileva
        debugLED(255, 0, 0, 1, false); // s1 legge nero
        debugLED(255, 0, 0, 3, true); // s2 legge nero
        error = 0;
        break;
      case S1_IN_S2_OUT:
        debugLED(255, 0, 0, 1, false); //s1 legge nero
        debugLED(255, 255, 255, 3, true); //s2 legge bianco
        error = -1;
        break;
      case S1_OUT_S2_IN:
        debugLED(255, 255, 255, 1, false); //s1 legge bianco
        debugLED(255, 0, 0, 3, true); //s2 legge nero
        error = +1;
        break;
      case S1_OUT_S2_OUT:
        debugLED(255, 255, 255, 1, false); //s1 legge bianco
        debugLED(255, 255, 255, 3, true); //s2 legge bianco
        statoOld = statoCorrente;
        statoCorrente = Tratteggio;
        break;
      default: break;
    }
    correction = kp * error;
    pwmSX = constrain(int(velBase + correction), 0, 255);
    pwmDX = constrain(int(velBase - correction), 0, 255);
    motorDx.setMotorPwm(-pwmDX);
    motorSx.setMotorPwm(pwmSX);

    if (statoCorrente == Tratteggio) {
      debugLED(0, 0, 255, 1, true); // debug tratteggio (DA RIMUOVERE)
      pwmSX = constrain(int (velBase), 0, 255);
      pwmDX = constrain(int (velBase), 0, 255);
      motorDx.setMotorPwm(-pwmDX);
      motorSx.setMotorPwm(pwmSX);
      delay(750);
      statoCorrente = 0;
    }

    if (redvalueDX < 30 && bluevalueDX < 30 && greenvalueDX > 200) { // Caso verde dx
      if (redvalueSX < 30 && bluevalueSX < 30 && greenvalueSX > 200) { // Caso doppio verde
        pwmSX = constrain(int (-velBase), 0, 255);
        pwmDX = constrain(int (velBase), 0, 255);
        motorDx.setMotorPwm(-pwmDX);
        motorSx.setMotorPwm(pwmSX);
        delay(500);
      }
      pwmSX = constrain(int (velBase), 0, 255);
      pwmDX = constrain(0, 0, 255);
      motorDx.setMotorPwm(-pwmDX);
      motorSx.setMotorPwm(pwmSX);
      delay(500);
    }
    else if (redvalueSX < 30 && bluevalueSX < 30 && greenvalueSX > 200) { // Caso verde sx
      pwmSX = constrain(0, 0, 255);
        pwmDX = constrain(int (velBase), 0, 255);
        motorDx.setMotorPwm(-pwmDX);
        motorSx.setMotorPwm(pwmSX);
        delay(500);
    }

  }

/*---------------------------------------------------------------------------------------------DEBUGLED------------------------------------*/
void debugLED(int r, int g, int b, short led, bool clear) {
  /*
  r = variabile del rosso (0 - 255)
  g = variabile del verde (0 - 255)
  b = variabile del blu (0 - 255)
  led = numero led (0 - 11)
  clear = led reset if true
  */
    ring.setPixelColor(led, ring.Color(r, g, b));
    ring.show();
    delay(250);
 }
  if (clear) {
    ring.clear();
  }
}


/*---------------------------------------------------------------------------------------------SETUP------------------------------------*/
void setup() {
  Serial.begin(115200);
  time0 = millis();            //inizializzo tempo
  gyro.begin();                //giroscopio
  asseX0 = gyro.getAngleX();   //posizione asse X iniziale
  asseY0 = gyro.getAngleY();   //posizione asse Y iniziale
  asseZ0 = gyro.getAngleZ();   //posizione asse Z iniziale
  
  /*MAGIA NERA MOTORI*/
    //Set PWM 8KHz
    TCCR1A = _BV(WGM10);
    TCCR1B = _BV(CS11) | _BV(WGM12);
    TCCR2A = _BV(WGM21) | _BV(WGM20);
    TCCR2B = _BV(CS21);
    motorDx.setPulse(9);
    motorSx.setPulse(9);
  /*FINE MAGIA NERA MOTORI*/

  // IMPOSTAZIONI INIZIALI SENSORI COLORI
  colorsensorDX.SensorInit();
  colorsensorSX.SensorInit();
            


}
/*---------------------------------------------------------------------------------------------LOOP-------------------------------------*/
void loop() {
   switch (statoCorrente) {
    case TestSensori:
      motorDx.setMotorPwm(-velBase);
      motorSx.setMotorPwm(velBase);
      testgyro();
      testlinefollower();
      testcolorsensors();
      testultrasuoni();
    break;
    
    case Dritto:
    break;

    case IncrocioDritto:
    break;
    
    case IncrocioDx:
    break; 
    
    case IncrocioSx:
    break; 
    
    case IncrocioU:
    break;

    case GomitoDx:
    break; 
    
    case GomitoSx:
    break; 
    
    case Tratteggio:
    break; 
    
    case Ricerca:
    break; 
   
    case Salita:
    break; 
   
    case Discesa:
    break; 
   
    case Ostacolo:
    break; 
   
    case InizioArena:
    break; 
   
    case CercaUscita:
    break; 
   
    case FineArena:
    break; 
   
    case Finish:
    break; 
  }
}