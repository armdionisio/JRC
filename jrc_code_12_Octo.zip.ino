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

//definition des variables globales
int appui_correct_global = 0;
int appui_incorrect_global = 0;
float temps_moyen_global = 0;


int LED_RGB_1 = 2;
int LED_2 = 
int LED_3 = 
int LED_4 = 




uint16_t dernier_temps;
uint16_t temps_moyen;
uint16_t nb_appui_valide, nb_appui_incorrect;
uint8_t AcquerirBoutonJeu(uint8_t numero_bouton)
uint8_t RecevoirTrame(char trame[])
void DemarrerChronometre(void)
uint32_t LireChronometre(void)
uint16_t LireNumeroSerie(void)
void Algorithme(void)
void AlgorithmeReset(void)
void AlgorithmeJeuA(uint8_t n, uint8_t c1, uint8_t c2)
void AlgorithmeJeuB(uint8_t c1, uint8_t c2)
void AlgorithmeInformation(uint8_t i)
uint8_t TirerAuSort(uint8_t precedent)
void PiloterLedJeu(uint8_t numero_led, uint8_t couleur)
void PiloterLedEtat(uint8_t etat)
void PiloterBuzzer(uint16_t frequence)
void EnvoyerTrame(char message[])



// AlgorithmeReset()
void AlgorithmeReset(void){

PiloterBuzzer(0);

PiloterLEDJeu(LED_1,0);
PiloterLEDJeu(2,0);
PiloterLEDJeu(3,0);
PiloterLEDJeu(4,0);

dernier_temps = 0;
temps_moyen = 0;
nb_appui_valide = 0;
nb_appui_incorrect = 0;

PiloterLedEtat(1);
  
}


void AlgorithmeInformation(uint8_t i){



}



void setup() {
  Serial.begin(115200);
  pinMode(led_etat, OUTPUT);
   
   while(!Serial){
      
      ; // waiting for the connection  
   }
}

void loop() {

}



void AlgorithmeJeuB(uint8_t c1, uint8_t c2){
  int moyenne_temps = 0;
  float temps_moyen = 0;
  unsigned long start_time = millis();
  int i = 0;
  int appui_correct = 0;
  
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
    int bouton_appuye;
    switch bouton_appuye
    {
      case digitalRead(BP_1):
        bouton_appuye = 1;
        break;
      case digitalRead(BP_2):
        bouton_appuye = 2;
        break;
      case digitalRead(BP_3):
        bouton_appuye = 3;
        break;
      case digitalRead(BP_4):
        bouton_appuye = 4;
        break;
    }
    
    if(bouton_appuye == bouton_actuel){
      PiloterBuzzer(880);
      appui_correct++;
      moyenne_temps += (millis() - start_chrono);
      PiloterBuzzer(880);
    }
    else{
      appui_incorrect++;
      PiloterBuzzer(110);
    }
    temps_moyen = moyenne_temps / appui_correct;
    i++;  
  }
  unsigned long end_time = millis();
  //éteindre les leds de jeu
  digitalWrite(led_etat, LOW);
}


void AlgorithmeJeuA(uint8_t n, uint8_t c1, uint8_t c2)
  



