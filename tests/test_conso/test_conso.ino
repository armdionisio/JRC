// Definição dos pinos dos LEDs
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
int LED_4_BLEU  = A0; // Alterado de A1 para A0 para não dar conflito com BP_1
int led_4[] = {LED_4_ROUGE, LED_4_VERT, LED_4_BLEU};

// Buzzer e Botão
int BROCHE_BUZZER = 9;           
int BP_1 = A1;

void setup() {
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

  pinMode(BROCHE_BUZZER, OUTPUT);    
  pinMode(BP_1, INPUT);
}

void loop() {
  if (digitalRead(BP_1) == HIGH) {
    PiloterLedJeu(1, "blanc");
    PiloterLedJeu(2, "blanc");
    PiloterLedJeu(3, "blanc");
    PiloterLedJeu(4, "blanc");
    PiloterBuzzer(110);
  } 
  else {
    PiloterLedJeu(1, "eteint");
    PiloterLedJeu(2, "eteint");
    PiloterLedJeu(3, "eteint");
    PiloterLedJeu(4, "eteint");
    PiloterBuzzer(0);
  }
}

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
  else {
    digitalWrite(pin_rouge, LOW);
    digitalWrite(pin_vert, LOW); 
    digitalWrite(pin_bleue, LOW);
  }
}

void PiloterBuzzer(int frequence) {
  if (frequence == 0) {
    noTone(BROCHE_BUZZER);
  } else {
    tone(BROCHE_BUZZER, frequence);
  }
}
