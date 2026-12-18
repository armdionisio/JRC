#define BP_1
#define led_b1
#define led_g1
#define led_r1

#define BP_2
#define led_b2
#define led_g2
#define led_r2

#define BP_3
#define led_b3
#define led_g3
#define led_r3

#define BP_4
#define led_b4
#define led_g4
#define led_r4

#define pin_buzzer
#define led_etat 13


void setup() {
  Serial.begin(115200);
  pinMode(led_etat, OUTPUT);
   
   while(!Serial){
      
      ; // waiting for the connection  
   }
}

void loop() {

}


void led_selected(int pin, int etat){
  digital
}
void jeu_b(){
  unsigned long start_time = millis();
  int i = 0;
  int bouton_precedent = 0;
  int bouton_actuel = 0;
  digitalWrite(led_etat, LOW);
  while(millis() - start_time < 15000 || i == 20){
    while(bouton_actuel == bouton_precedent){
      bouton_actuel = random(1, 5);
    }
  bouton_precedent = bouton_actuel;
  //allumer la led tirée au sort
  //allumer les autres leds
  unsigned long start_chrono = millis();  
  
    
    
  }
  
}
