#include <EEPROM.h> 
#define DUREE_MAX_JEU_A 2000UL
#define TAILLE_TRAME 8
#define SANS_LIMITE     0xFFFFFFFFUL
#define ANTI_REBOND_MS  20            // un bouton est « relâché » après 20 ms sans contact

//Proto


char message[TAILLE_TRAME];
uint8_t RecevoirTrame(char trame[]) {
  static uint8_t index = 0;

  while (Serial.available() > 0) {
    char c = Serial.read();

    if (c == '\r') {
      continue;
    }

    if (c == '\n') {               
      uint8_t longueur = index;
      trame[index] = '\0';
      index = 0;
      return longueur;
    }

    if (index < TAILLE_TRAME - 1) {
      trame[index++] = c;
    } else {
      index = 0;
    }
  }
  return 0;
}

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
  /*if (RecevoirTrame(message) > 0) {
    switch (message[0]) {
      case 'A': AlgorithmeJeuA(message[1]-'0', message[2]-'0', message[3]-'0'); break;
      case 'B': AlgorithmeJeuB(message[1]-'0', message[2]-'0'); break;
      case 'I': AlgorithmeInformation(message[1]); break;
      case 'R': AlgorithmeReset(); break;
    }
  }*/
  if(digitalRead(BP_1) == HIGH){
    PiloterLedJeu(1, "blanc");
    PiloterLedJeu(2, "blanc");
    PiloterLedJeu(3, "blanc");
    PiloterLedJeu(4, "blanc");
    PiloterBuzzer(110);
  
   }
    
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

void AlgorithmeJeuA(uint8_t n, uint8_t c1, uint8_t c2) {
  uint32_t t;                               // temps mesuré, en ms

  // --- 1. Préparer le jeu ---
  PiloterLedEtat(0);                        // la carte est occupée
  nb_appui_incorrect = 0;                   // le jeu A compte ses erreurs depuis zéro
  for (uint8_t led = 1; led <= 4; led++) {
    if (led == n) PiloterLedJeu(led, c1);   // la LED à viser
    else          PiloterLedJeu(led, c2);   // les 3 autres
  }
  DemarrerChronometre();

  // --- 2. Attendre le bon appui, au plus 2 s ---
  while (true) {
    if (ResetDemande()) return;             // une trame R arrive : on sort, Algorithme() la traitera

    t = LireChronometre();
    if (t >= DUREE_MAX_JEU_A) {             // temps dépassé : chronomètre figé à 2000 ms
      t = DUREE_MAX_JEU_A;
      break;
    }

    if (AcquerirBoutonJeu(n)) {             // BON bouton : t est le temps de réaction
      PiloterBuzzer(880);
      AttendreRelachement(n, SANS_LIMITE);  // buzzer pendant toute la durée de l'appui
      PiloterBuzzer(0);
      break;
    }

    for (uint8_t b = 1; b <= 4; b++) {      // MAUVAIS bouton ?
      if (b != n && AcquerirBoutonJeu(b)) {
        nb_appui_incorrect++;
        PiloterBuzzer(110);
        AttendreRelachement(b, DUREE_MAX_JEU_A);  // on sort aussi si les 2 s passent
        PiloterBuzzer(0);
      }
    }
  }

  // --- 3. Fin du jeu ---
  dernier_temps = t;
  for (uint8_t led = 1; led <= 4; led++) PiloterLedJeu(led, 0);
  PiloterLedEtat(1);                        // la carte est prête
}
void AttendreRelachement(uint8_t numero_bouton, uint32_t limite) {
  unsigned long relache_depuis = millis();
  while (millis() - relache_depuis < ANTI_REBOND_MS) {
    if (AcquerirBoutonJeu(numero_bouton)) relache_depuis = millis();  // encore appuyé : on repart
    if (LireChronometre() >= limite) return;
  }
}
uint8_t ResetDemande(void) {
  while (Serial.peek() == '\r' || Serial.peek() == '\n') Serial.read();  // fins de lignes restantes
  return Serial.peek() == 'R';
}
