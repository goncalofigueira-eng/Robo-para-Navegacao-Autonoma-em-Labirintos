/*

Robot: MegaBot v3.0
Equipa: IEEE Águeda
Autor: Gonçalo Figueira, mec:109438

                                                    ESTE CABEÇALHO TEM QUE SER MELHORADO
/*

/* MELHORAR ESTAS INDICAÇÕES

CARACTERISTICAS:

Pinos analógicos: Nenhum
Picos A4(SDA) e A5(SCL) são utilizados num display "LCD 128x64"
Pinos digitais:
1 - Sensor IR 1
2 - Sensor IR 2
3 - Sensor IR 3
4 - Sensor IR 4
5 - Sensor IR 5
6 - Sensor IR 6
7 - Sensor IR 7
8 - Motor 1 GIRA À ESQUERDA
9 - Motor 1 GIRA À DIREITA
10 - Motor 2 GIRA À DIREITA
11 - Motor 2 GIRA À DIREITA
12 - Motor 3 GIRA À DIREITA
13 - Motor 3 GIRA À DIREITA


__

4x motores
1x lcd 128 x 64
1x arduino
1x Modulo c/ 5 sensores IR
2x Modulos sensor IR
1x Botão ON/OFF
2x Push Button (APRENDIZAGEM e OTIMIZADO)
2x Modulo L298N
 
*/

#include <AFMotor.h>
AF_DCMotor motor1(1);
AF_DCMotor motor2(2);
String caminho;
int modo = 0;


/* 
===== MOVIMENTOS BÁSICOS =====
*/

void frente() {
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  delay(100);
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  delay(1);
}

void tras() {
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  delay(100);
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  delay(1);
}

void direita() {
  motor1.run(FORWARD);
  motor2.run(BACKWARD);
  delay(100);
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  delay(1);
}

void esquerda() {
  motor1.run(BACKWARD);
  motor2.run(FORWARD);
  delay(100);
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  delay(1);
}

void parar() {
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  delay(10);
}

/* ===== DEFINIR ENTRADAS ===== */
void setup() {
  //Serial.begin(9600);
    for (int i = 14; i < 20; i++) {
    pinMode(i, INPUT);
    }
  
  pinMode(2, INPUT);
  motor1.setSpeed(255);
  motor2.setSpeed(255);
}


void loop() {
// modo-0 //modo-0 //modo-0 //modo-0 //modo-0 //modo-0 //modo-0 //modo-0 //modo-0 //modo-0 //modo-0 //modo-0
if(digitalRead(2) == 0)
{
    for (int i = 14; i < 20; i++) {
    Serial.print("pino");
    Serial.print("i");
    Serial.print(" ** ");
    Serial.println(digitalRead(i));
  }




  // Posição dos sensores
  //                       sensor3
  //sensor1     sensor2                               sensor5       sensor6
  //                       sensor4




  //ANDA EM FRENTE
  if (!digitalRead(sensor1) && !digitalRead(sensor2) && digitalRead(sensor3) && digitalRead(sensor4) && !digitalRead(sensor5) && !digitalRead(sensor6)) {
    //  Serial.println("Segue em frente ");
    caminho += 'F';
    front();
  }
  
  
  //GIRA 90 GRAUS
  if (!digitalRead(sensor2) && !digitalRead(sensor4) && !digitalRead(sensor5)) {
                motor1.run(FORWARD);
                motor2.run(FORWARD);
                delay(1000);
    
                if (digitalRead(sensor2) && !digitalRead(sensor4) && digitalRead(sensor5)) {
                caminho += 'G';
                back();
                } 
                  else {
                  motor1.run(BACKWARD);
                  motor2.run(BACKWARD);
                  delay(1000);
                  }
  }
 
 
  // ESQUERDA/CONDIÇÃO ESQUERDA-T 
  if (digitalRead(sensor1) && digitalRead(sensor2) && digitalRead(sensor3) && digitalRead(sensor4)) {
              if (caminho[0] == 'R'){ 
              direita();
              }
    
              if (caminho[0] == 'L'){ 
              esquerda();
              }
    
              if (caminho[0] == 'S'){ 
              frente();
              }
              
              // Serial.println("Check LEFT I &/ Move LEFT");
              // Serial.println("Move LEFT");
      caminho += 'L';
      left();
      }
  
  
  //RIGHT/RIGHT-T
  if (digitalRead(sensor3) && digitalRead(sensor4) && digitalRead(sensor5) && digitalRead(sensor6)) {
                                                                  // Serial.println("Check RIGHT T &/ Move RIGHT");
    caminho += 'R';
    right();
  }
  
  
  //Cross Condition
  if (digitalRead(sensor1) && digitalRead(sensor2) && digitalRead(sensor3) && digitalRead(sensor4) && digitalRead(sensor5) && digitalRead(sensor6)) {
    Serial.println("");
    left();
  }
  
  
  //Move slight left condition
  if (digitalRead(sensor1) || digitalRead(sensor2)) {
    Serial.println("move slight left");
    left();
  }
  
  
  //Move slight Right Condition
  if (digitalRead(sensor5) || digitalRead(sensor6)) {
    Serial.println("move slight right");
    right();
  }


// MODO: CAMINHO OTIMIZADO
  if(digitalRead(2) == 1)
  {
    Shortcaminho();
    go();
  }
}
}

String caminho() {
  String caminho = "LBLLLBSBLLBSLL";

  caminho.replace("LBL", "S"); 
  caminho.replace("LBS", "R");
  caminho.replace("RBL", "B");
  caminho.replace("SBS", "B");
  caminho.replace("SBL", "R");
  caminho.replace("LBR", "B");
  return caminho;
}

void go()
{
  unsigned int i=0;
  // Follow the outcaminho
  if (!digitalRead(sensor1) && !digitalRead(sensor2) && digitalRead(sensor3) && digitalRead(sensor4) && !digitalRead(sensor5) && !digitalRead(sensor6)) {
    if (caminho.charAt(i)== 'L') {
      // Update the caminho only if there is a change
      // take left turn
      esquerda();
      i++;
    }

    if (caminho.charAt(i)== 'R') {
      // Atualiza o caminho apenas se existir uma mudança
      // Vira à direita
      direita();
      i++;
    }

    if (caminho.charAt(i)== 'S') {
      // Atualiza o caminho apenas se existir uma mudança
      // Vai em frente
      /*
      moveForward();  SE EXISTIR NECESSIDADE COM OS TESTES
      */
      frente();
      i++;
    }
  }

  if (!digitalRead(sensor1) && !digitalRead(sensor2) && digitalRead(sensor3) && digitalRead(sensor4) && !digitalRead(sensor5) && !digitalRead(sensor6)) {
    //  Serial.println("move forward ");
    frente();
  } 

  if (!digitalRead(sensor1) && !digitalRead(sensor2) && !digitalRead(sensor3) && !digitalRead(sensor4) && !digitalRead(sensor5) && !digitalRead(sensor6)) {
    //  Serial.println("move forward ");
    parar();
  }
}