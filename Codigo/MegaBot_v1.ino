/*
Robot: MEGABOT [V1.1]
Equipa: IEEE Águeda                                       //ESTE CABEÇALHO TEM QUE SER MELHORADO
Autor: Gonçalo Figueira, mec:109438
*/

/*MAZE SOLVER
1) Conectar o sensor e ler as junções
2) Gravar o caminho e fazer o robot mover se
3) Identificar se chegou ao final
4) Otimizar o caminho
5) Indicar o utilizador que está pronto para seguir o caminho otimizado
*/

#include <AFMotor.h>
AF_DCMotor motor1(1); //Define motor1 como estando na entrada 1 do microcontrolador
AF_DCMotor motor2(2); //Define motor2 como estando na entrada 2 do microcontrolador
AF_DCMotor motor3(3); //Define motor3 como estando na entrada 3 do microcontrolador

/* ============================ V A R I Á V E I S ============================ */
String CAMINHO; // Variável que guarda o caminho percorrido

/*BOTAO START;
 Quando este botão for pressionado o robot muda a face, e a seguir segue a "Left Hand Wall Strategy" e grava os dados na variavel CAMINHO*/

/*BOTAO CAMINHOOTIMIZADO
  Quando este botão for pressionado significa que o robot está no inicio do caminho, logo ele muda a face e a seguir segue o caminho otimizado, já aprendido antes*/

void setup(){

  //SENSORES PARA IDENTIFICAR A LINHA
  sensor1 = 15; //Define que o sensor 1 está ligado no pino digital 15
  sensor2 = 14; //Define que o sensor 2 está ligado no pino digital 14
  sensor3 = 13; //Define que o sensor 3 está ligado no pino digital 13
  sensor4 = 12; //Define que o sensor 4 está ligado no pino digital 12
  sensor5 = 11; //Define que o sensor 5 está ligado no pino digital 11
  sensor6 = 10; //Define que o sensor 6 está ligado no pino digital 10
  sensor7 = 9;  //Define que o sensor 7 está ligado no pino digital 9
  for(int i = 9; i < 16; i++){
    pinMode(i, INPUT); 
    //Define que os pinos 9, 10, 11, 12, 13, 14 e 15 utilizados nos sensores são todos entradas

    //Percorre os pinos 9 a 15 com um for e define-os como um input
  }
  Serial.begin(9600); //ISTO VAI SER UTIL MAIS TARDE
}

void loop(){

/* POSIÇÃO DOS SENSORES
       ____________________
      |                    |
      |      9             |
      |         13         |
      | 15  14      11  10 |
      |         12         |
      |____________________|

/* ============================ I D E N T I F I C A Ç Ã O  D E  J U N Ç Õ E S ============================ */

/* 
      A técnica "Left-Hand Wall Strategy", consiste em virar sempre 
      primeiro à esquerda quando o robot encontrar uma junção.
*/


        //Condição para Seguir em Frente [ 0 0 1 1 0 0 0 ]
            if(!digitalRead(sensor2) && digitalRead(sensor4) && !digitalRead(sensor5)){
              Serial.println("Segue em Frente")
              CAMINHO += "F"; //Anexa F à String caminho para indicar que seguiu em frente                        /* https://www.arduino.cc/reference/pt/language/variables/data-types/stringobject/ > ISTO VAI SER UTIL*/
              //CAMINHO = CAMINHO + 'F';         ISTO NÃO DEVE SER REPETIDO PARA CADA VEZ QUE A FUNÇAO FRENTE FOR CHAMADA()
              FRENTE(); //Avança em Linha reta
            }

        //Condição para Curva em U [ 0 0 0 1 0 0 0]
            if(!digitalRead(sensor2) && !digitalRead(sensor4) && !digitalRead(sensor5))
            {
              motor1.run(FORWARD);  //       +M1
              motor2.run(BACKWARD); //       -M2
              delay(100);           // Avgança o que Corresponde a 1cm para verificar se não se trata de um CRUZAMENTO > CALIBRAR ISTO DEPOIS PARA QUE O TEMPO CORRESPONDA A 1CM

              if(digitalRead(sensor2) && !digitalRead(sensor4) && digitalRead(sensor5)){
              CAMINHO += 'U';  //Escreve U na string para indicar que voltou para trás / Ou usar variavel de sinalização
              ROTACAO_ESQUERDA();
              FRENTE();             
            }
            else {
              motor1.run(BACKWARD);  //       +M1
              motor2.run(FORWARD); //       -M2
              delay(100);
            }
            }

        //Condição para T ESQUERDA ou ESQUERDA [ 1 1 1 1 0 0 0 ]
            if(digitalRead(sensor1) && digitalRead(sensor2) && digitalRead(sensor3) && digitalRead(sensor4))
            {
              Serial.println("Verifica se é T esquerda &/ Vira a esquerda");
              Serial.println("Vira a esquerda");
              CAMINHO += 'E';   //Escreve E na string para indicar que virou à esquerda
              ESQUERDA();
            }

        //Condição para T à direita ou direita [ 0 0 1 1 1 1 0 ]
            if(digitalRead(sensor3) && digitalRead(sensor4) && digitalRead(sensor5) && !digitalRead(sensor6))
            {
              Serial.println("Verifica se é T DIREITA &/ Vira a direita");
              CAMINHO += 'D'; //Anexa F à String caminho para indicar que seguiu em frente
              DIREITA();
            }
        //Cruzamento [SENSORES = 1 1 1 1 1 1 0 ]
        if(digitalRead(sensor1) && digitalRead(sensor2) && digitalRead(sensor3) && digitalRead(sensor4) && digitalRead(sensor5) && digitalRead(sensor6) && !digitalRead(sensor7))
            {
             ESQUERDA();
             CAMINHO += 'E';   //Escreve E na string para indicar que virou à esquerda
            }



        //T vertical      [ 1 1 0 1 1 1 0 ]
                    if(digitalRead(sensor1) && digitalRead(sensor2) && !digitalRead(sensor3) && digitalRead(sensor4) && digitalRead(sensor5) && digitalRead(sensor6) && !digitalRead(sensor7))
                    {
                      ESQUERDA();
                      CAMINHO += 'E';   //Escreve E na string para indicar que virou à esquerda
                    }


        
        //L à esquerda [ 1 1 0 1 0 0 0 ]
        if(digitalRead(sensor1) && digitalRead(sensor2) && !digitalRead(sensor3) && digitalRead(sensor4) && !digitalRead(sensor5) && !digitalRead(sensor6) && !digitalRead(sensor7))
            {
              ESQUERDA();
              CAMINHO += 'E';   //Escreve E na string para indicar que virou à esquerda
            }

        //L à direita [ 0 0 0 1 1 1 0 ]
        if(!digitalRead(sensor1) && !digitalRead(sensor2) && !digitalRead(sensor3) && digitalRead(sensor4) && digitalRead(sensor5) && digitalRead(sensor6) && !digitalRead(sensor7))
            {
              DIREITA();
              CAMINHO += 'D';   //Escreve D na string para indicar que virou à direita
            }

       

        //Robot Perdido [ 0 0 0 0 0 0 0 ]
            if(!digitalRead(sensor1) && !digitalRead(sensor2) && !digitalRead(sensor3) && !digitalRead(sensor4) && !digitalRead(sensor5) && !digitalRead(sensor6) && !digitalRead(sensor7))
            {
              ROTACAO_ESQUERDA();
              //digitalWrite(BUZZER, HIGH);
              //delay(100);
              //digitalWrite(BUZZER, LOW);
              //delay(1);
              ROTACAO_DIREITA();
              //digitalWrite(BUZZER, HIGH);      //LIGA UM BUZZER - VAI SER UTIL MAIS TARDE
              //delay(100);
              //digitalWrite(BUZZER, LOW);
            }

        //Meta/Fim Fechada [ 1 1 1 1 1 1 1 ]
            if(digitalRead(sensor1) && digitalRead(sensor2) && digitalRead(sensor3) && digitalRead(sensor4) && digitalRead(sensor5) && digitalRead(sensor6) && digitalRead(sensor7))
            {
              PARAR();  //PARA no local onde está
              CAMINHO += 'P'; //Anexa P à String caminho para indicar que parou
            }
        
        /*
        //Meta/Fim Aberta  [ 1 0 0 0 0 1 1 ]
            if(digitalRead(sensor1) && !digitalRead(sensor2) && !digitalRead(sensor3) && !digitalRead(sensor4) && !digitalRead(sensor5) && digitalRead(sensor6) && digitalRead(sensor7))
            {
              PARAR();  //PARA no local onde está
              CAMINHO += 'P'; //Anexa P à String caminho para indicar que parou
            }
        */
}


//================ M O V I M E N T O S    B Á S I C O S ======================//
              
        //Movimento de PARAR
              void PARAR(){
                motor1.run(RELEASE);
                motor2.run(RELEASE);
                motor3.run(RELEASE);
                  delay(10);
                  //Desliga os motores 1, 2 e 3   
                
                /*
                Chama a função de otimização de caminho, porque parar significa que chegou ao fim.
                CAMINHO.indexOf
                */
              }


        //Movimento de ir para a FRENTE
              void FRENTE(){
                motor1.setSpeed(255);         
                  motor1.run(RELEASE);
                motor2.setSpeed(255);
                  motor2.run(RELEASE);
                    delay(1);
                //Define a velocidade dos motores 1 e 2 para a máxima

                motor1.run(FORWARD);  //       +M1
                motor2.run(BACKWARD); //       -M2
                  delay(100);         //       Movimenta os motores 1 e 2 durante 1/10 de segundo

                motor1.run(RELEASE);
                motor2.run(RELEASE);  //       Desliga os motores 1 e 2
                  delay(1);
                }


        //Movimento de ir para a FRENTE/ESQUERDA na diagonal
              void FRENTE_ESQUERDA(){
                motor1.setSpeed(255);         
                  motor1.run(RELEASE);
                motor3.setSpeed(255);
                  motor3.run(RELEASE);
                    delay(1);
                //Define a velocidade dos motores 1 e 3 para a máxima

                motor1.run(FORWARD);  //       +M1
                motor3.run(BACKWARD); //       -M3
                delay(100);          //       Movimenta os motores 1 e 3 durante 1/10 de segundo

                motor1.run(RELEASE);
                motor3.run(RELEASE);  //       Desliga os motores 1 e 3
                delay(1);
                }


        //Movimento de ir para a FRENTE/DIREITA na diagonal
              void FRENTE_DIREITA(){
                motor2.setSpeed(255);         
                  motor2.run(RELEASE);
                motor3.setSpeed(255);
                  motor3.run(RELEASE);
                    delay(1);
                //Define a velocidade dos motores 2 e 3 para a máxima

                motor2.run(BACKWARD); //        -M2
                motor3.run(FORWARD);  //        +M3
                  delay(100);         //        Movimenta os motores 2 e 3 durante 1/10 de segundo

                motor2.run(RELEASE);
                motor3.run(RELEASE);  //        Desliga os motores 2 e 3
                  delay(1);
                }


        //Movimento de ir para a ESQUERDA
              void ESQUERDA(){
                motor1.setSpeed(127);         
                  motor1.run(RELEASE);
                motor2.setSpeed(127);
                  motor2.run(RELEASE);
                motor3.setSpeed(255);
                  motor3.run(RELEASE);
                    delay(1);
                //Define a velocidade dos motores 1 e 2 para metade da máxima, e a do motor 3 para a máxima

                motor1.run(FORWARD);  //        +M1
                motor2.run(FORWARD);  //        +M2
                motor3.run(BACKWARD); //        -M3
                  delay(100);         //        Movimenta os motores 1, 2 e 3 durante 1/10 de segundo

                motor1.run(RELEASE);
                motor2.run(RELEASE);
                motor3.run(RELEASE);  //        Desliga os motores 1, 2 e 3
                  delay(1);
              }


        //Movimento de ir para a DIREITA
              void DIREITA(){
                motor1.setSpeed(127);         
                  motor1.run(RELEASE);
                motor2.setSpeed(127);
                  motor2.run(RELEASE);
                motor3.setSpeed(255);
                  motor3.run(RELEASE);
                    delay(1);
                //Define a velocidade dos motores 1 e 2 para metade da máxima, e a do motor 3 para a máxima

                motor1.run(BACKWARD);  //        -M1
                motor2.run(BACKWARD);  //        -M2
                motor3.run(FORWARD);   //        +M3
                  delay(100);          //        Movimenta os motores 1, 2 e 3 durante 1/10 de segundo

                motor1.run(RELEASE);
                motor2.run(RELEASE);
                motor3.run(RELEASE);   //        Desliga os motores 1, 2 e 3
                  delay(1);
              }


        //Movimento de ROTAÇÃO À ESQUERDA 180 graus sobre o próprio eixo
              void ROTACAO_ESQUERDA(){
                motor1.setSpeed(255);         
                  motor1.run(RELEASE);
                motor2.setSpeed(255);
                  motor2.run(RELEASE);
                motor3.setSpeed(255);
                  motor3.run(RELEASE);
                    delay(1);
                //Define a velocidade dos motores 1, 2 e 3 para a máxima

                motor1.run(BACKWARD);  //        -M1
                motor2.run(BACKWARD);  //        -M2
                motor3.run(BACKWARD);  //        -M3
                  delay(100);          //        Movimenta os motores 1, 2 e 3 durante 1/10 de segundo

                motor1.run(RELEASE);
                motor2.run(RELEASE);
                motor3.run(RELEASE);   //        Desliga os motores 1, 2 e 3
                  delay(1);
              }


        //Movimento de ROTAÇÃO À DIREITA 180 graus sobre o próprio eixo
              void ROTACAO_DIREITA(){
                motor1.setSpeed(255);         
                  motor1.run(RELEASE);
                motor2.setSpeed(255);
                  motor2.run(RELEASE);
                motor3.setSpeed(255);
                  motor3.run(RELEASE);
                    delay(1);
                //Define a velocidade dos motores 1, 2 e 3 para a máxima

                motor1.run(FORWARD);  //        +M1
                motor2.run(FORWARD);  //        +M2
                motor3.run(FORWARD);  //        +M3
                  delay(100);         //        Movimenta os motores 1, 2 e 3 durante 1/10 de segundo

                motor1.run(RELEASE);
                motor2.run(RELEASE);
                motor3.run(RELEASE);   //        Desliga os motores 1, 2 e 3
                  delay(1);
              }


        //Movimento de andar para TRÁS
              void TRAS(){
                motor1.setSpeed(255);         
                  motor1.run(RELEASE);
                motor2.setSpeed(255);
                  motor2.run(RELEASE);
                    delay(1);
                //Define a velocidade dos motores 1 e 2 para a máxima

                motor1.run(BACKWARD);  //       -M1
                motor2.run(FORWARD);   //        +M2
                  delay(100);          //        Movimenta os motores 1 e 2 durante 1/10 de segundo

                motor1.run(RELEASE);
                motor2.run(RELEASE);   //        Desliga os motores 1 e 2
                  delay(1);
              }

        //Movimento de andar para TRÁS/ESQUERDA na diagonal
              void TRAS_ESQUERDA(){
                motor2.setSpeed(255);         
                  motor2.run(RELEASE);
                motor3.setSpeed(255);
                  motor3.run(RELEASE);
                    delay(1);
                //Define a velocidade dos motores 2 e 3 para a máxima

                motor2.run(FORWARD);  //       +M1
                motor3.run(BACKWARD); //       -M2
                  delay(100);         //        Movimenta os motores 2 e 3 durante 1/10 de segundo

                motor2.run(RELEASE);
                motor3.run(RELEASE);   //        Desliga os motores 2 e 3
                  delay(1);
              }
        //Movimento de andar para TRÁS/DIREITA na diagonal
              void TRAS_DIREITA(){
                motor1.setSpeed(255);         
                  motor1.run(RELEASE);
                motor3.setSpeed(255);
                  motor3.run(RELEASE);
                    delay(1);
                //Define a velocidade dos motores 1 e 3 para a máxima

                motor1.run(BACKWARD);  //       -M1
                motor3.run(FORWARD); //         +M2
                  delay(100);         //        Movimenta os motores 1 e 3 durante 1/10 de segundo

                motor1.run(RELEASE);
                motor3.run(RELEASE);   //        Desliga os motores 1 e 3
                  delay(1);
              }

//==========================================================================//



/* ===================================== O T I M I Z A Ç Ã O  D O  C I R C U I T O ==============================================*/

String CAMINHO_OTIMIZADO(){
  CAMINHO.replace("FUF" , "U");
  CAMINHO.replace("EUD" , "U");
  CAMINHO.replace("EUF" , "D");
  CAMINHO.replace("DUE" , "U");
  CAMINHO.replace("FUE" , "D");
  CAMINHO.replace("EUE" , "F");
  return CAMINHO;
}












