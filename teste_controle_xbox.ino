//#include <arduino.h> //biblioteca padrão do arduino
#include <BleGamepadClient.h>
//#include <analogWrite.h>  //biblioteca para utilizar a função analogWrite() no esp32, pois no esp há apenas a função ledcwrite que é mais complexa
#include <math.h> //biblioteca para fazer operações matemáticas



//pinos da ponte h
#define AIN1 18///*27*/19 //configura o pino 19 do esp32 para o IN1 da roda direita
#define AIN2 5//32/*rc*/ //12//23/*auto*/ //configura o pino 32 do esp32 para o IN2 da roda direita
#define BIN1 15//22/*rc*/ //25//5/*auto*/ //configura o pino 22 do esp32 para o IN1 da roda esquerda
#define BIN2 16//23/*rc*/ //32//17/*auto*/ //configura o pino 23 do esp32 para o IN2 da roda esquerda
#define STBY 21/*rc*/ //26//18/*auto*/ //configura o pino 21 do esp32 para ligar a ponte H(enable)

//#define AIN1 32 //configura o pino 19 do esp32 para o IN1 da roda direita
//#define AIN2 33 //configura o pino 32 do esp32 para o IN2 da roda direita
//#define BIN1 26 //configura o pino 22 do esp32 para o IN1 da roda esquerda
//#define BIN2 27 //configura o pino 23 do esp32 para o IN2 da roda esquerda
//#define STBY 25 //configura o pino 21 do esp32 para ligar a ponte H(enable)


int LED_BUILTIN = 2;  //led do esp para status da conexão do controle
//unsigned long boost;
//unsigned long cooldown;


void onConnect()  //função de conexão do controle de ps3
{
  digitalWrite(LED_BUILTIN, HIGH);  //acende o led do esp para sabermos que o controle está conectado
  Serial.println("Connected!.");  //printa(escreve) no monitor serial que está conectado
}

void onDisConnect()
{
  digitalWrite(LED_BUILTIN, LOW); //apaga o led do esp para sabermos que o controle está desconectado
  Serial.println("Disconnected!."); //printa(escreve) no monitor serial que está desconectado
}

int thl(){
  int r2 = gamepad.getAxis(AXIS_RT);
  int l2 = gamepad.getAxis(AXIS_LT);

  return r2 - l2;
}

int stg(){
  int lAxisValue = gamepad.getAxis(AXIS_LX);

  int left = map(lAxisValue, -32768, 32767, -255, 255);

  if(left >= -15 && left <= 15){
    return 0;
  }

  return left;
}


int dif(int par1, int par2){
  int res=abs(par1)-abs(par2);
  if(res>0){
    return res;
  }
  else{
    return 0;
    
  }
}

BleGamepadClient gamepad;

void setup() {
  Serial.begin(115200);

  gamepad.begin();  // <-- inicia BLE

  pinMode (LED_BUILTIN, OUTPUT);
  pinMode(AIN1,OUTPUT);
  pinMode(AIN2,OUTPUT);
  pinMode(BIN1,OUTPUT);
  pinMode(BIN2,OUTPUT);
  pinMode(STBY,OUTPUT);

  digitalWrite(STBY,HIGH);
}

void loop() { //loop principal do código
/*if(boost==millis()+3000){
  cooldown=millis();
}
if(Ps3.event.button_down.cross || cooldown>=(millis()+3000)){
  boost = millis();
}*/
gamepad.update();
bool conectado = gamepad.isConnected();

if (conectado) {
  digitalWrite(LED_BUILTIN, HIGH);
} else {
  digitalWrite(LED_BUILTIN, LOW);
  return;
}



int THL=thl();
int STG=stg();
if(THL>15 && STG<-15){//curva esquerda
    //Serial.println("ce");
    analogWrite(AIN1, (255));//frente direita
    analogWrite(AIN2, (255-abs(THL)));

    analogWrite(BIN1, (255-abs(STG)));//frente esquerda    
    analogWrite(BIN2, (255-abs(THL)));
  }

    else if(THL>15 && STG>15){//curva direita
      //Serial.println("cd");
      analogWrite(AIN1, (255-abs(STG)));
      analogWrite(AIN2, (255-abs(THL)));//frente direita   

      analogWrite(BIN1, 255);//frente esquerda
      analogWrite(BIN2, (255-abs(THL)));
    }
    else if(THL<-15 && STG<-15){//re esquerda
      //Serial.println("re");
      analogWrite(AIN1, (255-abs(THL)));
      analogWrite(AIN2, 255);//trás direita

      analogWrite(BIN1, (255-abs(THL)));
      analogWrite(BIN2, (255-abs(STG)));//tras esquerda    
    }
    else if(THL<-15 && STG>15){//re direita     
      //Serial.println("rd"); 
      analogWrite(AIN1, (255-abs(THL)));
      analogWrite(AIN2, (255-abs(STG)));//trás direita    

      analogWrite(BIN1, (255-abs(THL)));
      analogWrite(BIN2, (255));//trás esquerda
    }
    else if(STG>15){//giro direita
      //Serial.println("gd");
      analogWrite(AIN1, (255-abs(STG)));
      analogWrite(AIN2, 255);//trás direita

      analogWrite(BIN1, 255);//frente esquerda
      analogWrite(BIN2, (255-abs(STG)));
    }
    else if(STG<-15){//giro esquerda
      //Serial.println("ge");
      analogWrite(AIN1, 255);//frente direita
      analogWrite(AIN2, (255-abs(STG)));

      analogWrite(BIN1, (255-abs(STG)));
      analogWrite(BIN2, 255);//trás esquerda      
    }
    else if(THL>15){//frente
      //Serial.println("f");
      analogWrite(AIN1,255);//frente direita
      analogWrite(AIN2, (255-abs(THL)));

      analogWrite(BIN1,255);//frente esquerda             
      analogWrite(BIN2, (255-abs(THL)));
    }
    else if(THL<-15){//trás
      //Serial.println("r");
      analogWrite(AIN1,(255-abs(THL)));//trás direita
      analogWrite(AIN2, 255);

      analogWrite(BIN1,(255-abs(THL)));//trás esquerda
      analogWrite(BIN2, 255);
    }
    else{
      //Serial.println("stp");
      analogWrite(AIN1, 255);
      analogWrite(AIN2, 255);

      analogWrite(BIN1, 255);      
      analogWrite(BIN2, 255);
    }

  Serial.println(STG); //para debug, escreve os valores mapeados do controle de ps3 no monitor serial
  Serial.println(THL); //para debug, escreve os valores mapeados do controle de ps3 no monitor serial
    Serial.println(gamepad.getLeftX());
    Serial.println(gamepad.getRightTrigger());
    for(int i = 0; i < 10; i++){
  Serial.print("Axis ");
  Serial.print(i);
  Serial.print(": ");
  Serial.println(gamepad.getAxis(i));
}
Serial.println("------");
delay(500);
}