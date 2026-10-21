#define BP_1
int led_b1 = 7;
int led_g1 = 8;
int led_r1 = 9;
/*int led_1[3] = {led_r1, led_g1, led_b1}; 

#define BP_2
#define led_b2
#define led_g2
#define led_r2
int led_2[3] = {led_r2, led_g2, led_b2};

#define BP_3
#define led_b3
#define led_g3
#define led_r3
int led_3[3] = {led_r3, led_g3, led_b3};

#define BP_4
#define led_b4
#define led_g4
#define led_r4
int led_4[3] = {led_r4, led_g4, led_b4};
*/

int led_1[] = {led_b1, led_g1, led_r1};

int led_2[] = {led_b1, led_g1, led_r1};

int led_3[] = {led_b1, led_g1, led_r1};
int led_4[] = {led_b1, led_g1, led_r1};

void led_allumer(int nombre_led, String nom_couleur) {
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
  else if (nom_couleur == "vert") {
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

void setup() {
  pinMode(led_r1, OUTPUT);
  pinMode(led_g1, OUTPUT);
  pinMode(led_b1, OUTPUT);
  pinMode(A0, INPUT);
  pinMode(A2, INPUT);
}

void loop() {
  if (digitalRead(A0) == HIGH) {
    led_allumer(1, "magenta");
    delay(1000);
    led_allumer(1, "noir");
  }
  else if (digitalRead(A2) == HIGH) {
    led_allumer(1, "blanc");
    delay(1000);
    led_allumer(1, "noir");
  } 
  else {
    led_allumer(1, "noir");
  }
}

/*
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
*/
