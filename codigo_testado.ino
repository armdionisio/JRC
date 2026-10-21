#include <EEPROM.h> 

int LED_1_ROUGE = 2;             
int LED_1_VERT  = 4;              
int LED_1_BLEU  = 3;              
int led_1[] = {LED_1_ROUGE, LED_1_VERT, LED_1_BLEU};

int LED_2_ROUGE = 5;              
int LED_2_VERT  = 7;              
int LED_2_BLEU  = 6;              
int led_2[] = {LED_2_ROUGE, LED_2_VERT, LED_2_BLEU};

int LED_3_ROUGE = 11;             
int LED_3_VERT  = 10;             
int LED_3_BLEU  = 8;   
int led_3[] = {LED_3_ROUGE, LED_3_VERT, LED_3_BLEU};

int LED_4_ROUGE = 12;             
int LED_4_VERT  = 13;
int LED_4_BLEU  = A1; 
int led_4[]= {LED_4_ROUGE, LED_4_VERT, LED_4_BLEU};

int BROCHE_LED_ETAT = A5;          
int BROCHE_BUZZER = 9;           

int appui_correct_global = 0;
int appui_incorrect_global = 0;
float temps_moyen_global = 0;

int BP_1 = A1;
int BP_2 = A2;
int BP_3 = A3;
int BP_4 = A4;


uint16_t dernier_temps;
uint16_t temps_moyen;
uint16_t nb_appui_valide, nb_appui_incorrect;
uint8_t AcquerirBoutonJeu(uint8_t numero_bouton);
/*uint8_t RecevoirTrame(char trame[])*/
void DemarrerChronometre(void);
uint32_t LireChronometre(void);
uint16_t LireNumeroSerie(void);
void Algorithme(void);
void AlgorithmeReset(void);
void AlgorithmeJeuA(uint8_t n, uint8_t c1, uint8_t c2);
void AlgorithmeJeuB(uint8_t c1, uint8_t c2);
void AlgorithmeInformation(uint8_t i);
uint8_t TirerAuSort(uint8_t precedent);
void PiloterLedJeu(uint8_t numero_led, uint8_t couleur);
void PiloterLedEtat(uint8_t etat);
void PiloterBuzzer(uint16_t frequence);
void EnvoyerTrame(char message[]);


void PiloterLedJeu(int nombre_led, String nom_couleur) {
  int* led_used;
  
  if (nombre_led == 1) {
    led_used = led_1;
  }
  else if (nombre_led == 2) {
    led_used = led_2;
  }
  else if (nombre_led == 3) {
    led_used = led_3;
  }
  else if (nombre_led == 4) {
    led_used = led_4;
  }
  else { 
    return;
  }
  
  int pin_rouge = led_used[0];
  int pin_vert = led_used[1];
  int pin_bleue = led_used[2];
  
  if (nom_couleur == "rouge") {
    digitalWrite(pin_rouge, HIGH);
    digitalWrite(pin_vert, LOW);
    digitalWrite(pin_bleue, LOW);
  } 
  else if (nom_couleur == "verte") {
    digitalWrite(pin_rouge, LOW);
    digitalWrite(pin_vert, HIGH);
    digitalWrite(pin_bleue, LOW);
  } 
  else if (nom_couleur == "bleue") {
    digitalWrite(pin_rouge, LOW);
    digitalWrite(pin_vert, LOW);
    digitalWrite(pin_bleue, HIGH); 
  } 
  else if (nom_couleur == "jaune") {
    digitalWrite(pin_rouge, HIGH);
    digitalWrite(pin_vert, HIGH);
    digitalWrite(pin_bleue, LOW);
  } 
  else if (nom_couleur == "cyan") {
    digitalWrite(pin_rouge, LOW);
    digitalWrite(pin_vert, HIGH);
    digitalWrite(pin_bleue, HIGH);
  } 
  else if (nom_couleur == "magenta") {
    digitalWrite(pin_rouge, HIGH);
    digitalWrite(pin_vert, LOW);
    digitalWrite(pin_bleue, HIGH);
  } 
  else if (nom_couleur == "blanc") {
    digitalWrite(pin_rouge, HIGH);
    digitalWrite(pin_vert, HIGH);
    digitalWrite(pin_bleue, HIGH);
  } 
  else if (nom_couleur == "eteint" || nom_couleur == "") {
    digitalWrite(pin_rouge, LOW);
    digitalWrite(pin_vert, LOW);
    digitalWrite(pin_bleue, LOW);
  } 
  else {
    digitalWrite(pin_rouge, LOW);
    digitalWrite(pin_vert, LOW); 
    digitalWrite(pin_bleue, LOW);
  }
}


void PiloterLedEtat(int etat)
{
  if (etat == 1) {                          
    digitalWrite(BROCHE_LED_ETAT, HIGH);     
  } else {                                  
    digitalWrite(BROCHE_LED_ETAT, LOW);    
  }
}


void PiloterBuzzer(int frequence) {
  if (frequence == 0) {
    noTone(3);
    digitalWrite(3,HIGH);
  } else {
    tone(3, frequence);
  }
}



// Algorithme Reset
void AlgorithmeReset(void){

PiloterBuzzer(0);

PiloterLedJeu(1, "");
PiloterLedJeu(2, "");
PiloterLedJeu(3, "");
PiloterLedJeu(4, "");

dernier_temps = 0;
temps_moyen = 0;
nb_appui_valide = 0;
nb_appui_incorrect = 0;

PiloterLedEtat(1);
  
}

//Algorithme Information
void AlgorithmeInformation(int i){

  PiloterLedEtat(0);                         

  if (i == '0') {                          
    EnvoyerTrame(LireNumeroSerie());         
  } else if (i == '1') {                   
    EnvoyerTrame(dernier_temps);             
  } else if (i == '2') {                   
    EnvoyerTrame(nb_appui_incorrect);       
  } else if (i == '3') {                    
    EnvoyerTrame(nb_appui_valide);          
  } else if (i == '4') {                    
    EnvoyerTrame(temps_moyen);               
  }                                          

  PiloterLedEtat(1);                       

}



void setup() {
  Serial.begin(115200);
  pinMode(LED_1_ROUGE, OUTPUT);              
  pinMode(LED_1_VERT,  OUTPUT);              
  pinMode(LED_1_BLEU,  OUTPUT);             
  pinMode(LED_2_ROUGE, OUTPUT);             
  pinMode(LED_2_VERT,  OUTPUT);             
  pinMode(LED_2_BLEU,  OUTPUT);             
  pinMode(LED_3_ROUGE, OUTPUT);             
  pinMode(LED_3_VERT,  OUTPUT);             
  pinMode(LED_3_BLEU,  OUTPUT);             
  pinMode(LED_4_ROUGE, OUTPUT);             
  pinMode(LED_4_VERT,  OUTPUT);             
  pinMode(LED_4_BLEU,  OUTPUT);             
  pinMode(BROCHE_LED_ETAT, OUTPUT);         
  pinMode(BROCHE_BUZZER, OUTPUT);    
  pinMode(3, OUTPUT);
  digitalWrite(3,HIGH);

  while(!Serial){
      
      ; 
   }
}

void loop() {
  AlgorithmeJeuB(1, 2);
}

//AlgorithmeJeuB()

void AlgorithmeJeuB(uint8_t c_correcte, uint8_t c_incorrecte){

  String couleur_correcte;
  switch (c_correcte){
    case 0:
      couleur_correcte = "eteint";
    break;
    case 1:
      couleur_correcte = "rouge";
    break;
    case 2:
      couleur_correcte = "verte";
    break;
    case 3:
      couleur_correcte = "jaune";
    break;
    case 4:
      couleur_correcte = "bleue";
    break;
    case 5:
      couleur_correcte = "magenta";
    break;
    case 6:
      couleur_correcte = "cyan";
    break;
    case 7:
      couleur_correcte = "blanc";
    break;
  }
  

  String couleur_incorrecte;
  switch (c_incorrecte){
    case 0:
      couleur_incorrecte = "eteint";
    break;
    case 1:
      couleur_incorrecte = "rouge";
    break;
    case 2:
      couleur_incorrecte = "verte";
    break;
    case 3:
      couleur_incorrecte = "jaune";
    break;
    case 4:
      couleur_incorrecte = "bleue";
    break;
    case 5:
      couleur_incorrecte = "magenta";
    break;
    case 6:
      couleur_incorrecte = "cyan";
    break;
    case 7:
      couleur_incorrecte = "blanc";
    break;
  }
  
  
  int bouton_precedent = 0;
  int bouton_actuel = 0;
  int list_leds[] = {1, 2, 3, 4};
  int moyenne_temps = 0;
  float temps_moyen = 0;
  unsigned long start_time = millis();
  int i = 0;
  int appui_correct = 0;
  int appui_incorrect = 0;
  digitalWrite(BROCHE_LED_ETAT, LOW);
  while(millis() - start_time < 15000 || i == 20){
    while(bouton_actuel == bouton_precedent){
      bouton_actuel = random(1, 5);
    }
    
    bouton_precedent = bouton_actuel;
    
    //allumer la led tirée au sort: done
    int led_correcte = bouton_actuel;
    PiloterLedJeu(led_correcte, couleur_correcte);
    
    //allumer les autres leds: done
    for(int i = 1; i <= 4; i++){
      if(i != led_correcte){
        PiloterLedJeu(i, couleur_incorrecte);
      }
    }

    
    unsigned long start_chrono = millis();  
    int bouton_appuye;
   if (digitalRead(BP_1) == HIGH){
    bouton_appuye = 1;
   }
   else if (digitalRead(BP_2) == HIGH){
    bouton_appuye = 2;
   }
   else if (digitalRead(BP_3) == HIGH){
    bouton_appuye = 3;
   }
   else if (digitalRead(BP_4) == HIGH){
    bouton_appuye = 4;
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
  //éteindre les leds de jeu: done
  PiloterLedJeu(1, "");
  PiloterLedJeu(2, "");
  PiloterLedJeu(3, "");
  PiloterLedJeu(4, "");
  
  PiloterLedEtat(1);
}


/*void AlgorithmeJeuA(uint8_t n, uint8_t c1, uint8_t c2)*/
