#include <Mapping.h>

int tempo1s = 0;
int g7 = 0;

int csgDosage = 20; // Consigne de dosage
int csgMoteur = 255; // Consigne moteur
int csgMinMoteur = 125; // Consigne minimum
double FQ_start = 0.0;
int ecran = 0;

Lalm_fTempoBit ifAlarme(Lalm_fTempoBit::tempo_SetReset);

Lsys_Fdelay clock05Hz(2000);
bool cl05Hz;

// Initialisation
void setup() {
  Modsetup();
}

// Programme
void loop() {
  ModMain();

  // Valeur débitmètre
  double FQ = FX01.volume();
  double FT = FX01.debit();

  cl05Hz = clock05Hz.clock();

  // Permet de récuperer l'index du code reçu. cf: tableau de correspondance dans le mapping
  unsigned short pressedKey = ir.indexOf(remoteCode, remoteCodeSize);
  
  // Tempo 1 seconde + Debug
  if (sys.ft1Hz)
  {
    tempo1s ++;

    // Serial.println("Volume : " + (String)FQ + " L   Debit : " + (String)FT + " L/min");
    // Serial.println();
  }

  // Joue un son si un code infrarouge est reçu  
  if (pressedKey != 255)
  {
    myTone(4, 1800, 50);
  }


  //========================== Séquence ==========================//

  // 0 >> Son de démarrage
  if (g7 == 0)
  {
    myTone(4, 523, 70, 30);//523
    myTone(4, 659, 70, 30);//659
    myTone(4, 1047, 50);//1047
    g7 = 1;
    tempo1s = 0;
  }

 // 1 >> Son de démarrage 2
  if (g7 == 1 and tempo1s >= 2)
  {
    
    myTone(4, 1047, 100, 20);
    myTone(4, 1047, 150);
    g7 = 2;
    tempo1s = 0;
    ecran = 0;
  }

  // 2 >> Attente info télécommande
  if (g7 == 2 and pressedKey != 255)
  {
    pressedKey = 255;
    g7 = 3;
    tempo1s = 0;
    lcd.clear();
    ecran = 1;
  }

  // 3 >> Attente démarrage
  if (g7 == 3)
  {

    // Si touche power >> Dosage
    if (pressedKey == power)
    {
      FQ_start = FQ;
      myTone(4, 440, 1000);
      pressedKey = 255;
      g7 = 10;
      tempo1s = 0;
      lcd.clear();
      ecran = 10;
    }

    // Gestion réglage de la consigne
    ValUpDown(csgDosage, pressedKey == right, pressedKey == left, 1, 0, 50);
    
  }

  // 10 >> Dosage en cours
  if (g7 == 10)
  {    

    // Si touche Power >> arrêt et retour au menu de dosage
    if (pressedKey == power)
    {
      pressedKey = 255;
      g7 = 3;
      tempo1s = 0;
      lcd.clear();
      ecran = 1;
    }

    // Si consigne de dosage atteinte >> arrêt et écran fin de dosage
    double FQ_Cible = (double)csgDosage + 0.005;
    if (FQ >= FQ_Cible)
    {
      g7 = 11;
      tempo1s = 0;
      // lcd.clear();
      ecran = 11;
    }

    // Gestion réglage de la vitesse
    ValUpDown(csgMoteur, pressedKey == right, pressedKey == left, 10, csgMinMoteur, 255);

    P01.csg = LIMIT(csgMinMoteur, Lcalc_MAE(FQ, FQ_Cible-0.5, FQ_Cible, csgMoteur, csgMinMoteur), csgMoteur);
  }
  
  // 11 >> Dosage terminé
  if (g7 == 11)
  {

    // Si Touche menu ou power >> retour à l'écran d'accueil
    if (pressedKey == menu or pressedKey == power)
    {
      pressedKey = 255;
      g7 = 2;
      tempo1s = 0;
      lcd.clear();
      ecran = 0;
    }

    // Sonerie en boucle toutes les 3 secondes
    if (tempo1s >= 3)
    {
      tempo1s = 0;
      myTone(4, 523, 70, 20);
      myTone(4, 659, 70, 20);
      myTone(4, 1047, 50);
    }
  }


 // Commande de la pompe
  P01.cmdAv = g7 == 10;

  //========================== Défauts ==========================//
  
  // Alarmes et messages
  ifAlarme.Rearm = (pressedKey == menu);
  ifAlarme.main(  sys.ft1Hz,
                  "Probleme de debit",
                  (FT < 0.5 and P01.cmdAv), // Défaut débit faible
                  3,
                  "Defaut retour de marche",
                  not P01.rm and P01.cmdAv,  // Défaut retour de marche variateur
                  2
                  );

  // Récap des defauts
  bool Defaut = ifAlarme.RecapDef != 0;

  if (Defaut and g7 != 200)
  {
    g7 = 200;
    tempo1s = 0;
    EcranDefaut(ifAlarme.RecapStr.c_str());
  }

  // Réarmement
  if (g7 == 200 and pressedKey == menu and not Defaut)
  {
    pressedKey = 255;
    g7 = 3;
    tempo1s = 0;
    lcd.clear();
    ecran = 1;
  }

 //========================== Ecran ==========================//

  char lgLigne[20] = "";

  if (ecran == 0)
  {
    lcd.printCenter(0, F("Fuel  Calc"));
    lcd.printCenter(1, lcd.toggleText(F("pressez une touche"), F("                  "), sys.cl1Hz));
  }
  
  if (ecran == 1)
  {
    lcd.printCenter(0, F("Param dosage"));
        
    snprintf(lgLigne, 20, "consigne : %01d L ", csgDosage);
    lcd.printCenter(1, lgLigne);
    lcd.printCenter(3, lcd.toggleText(F("appuyez sur power"), F("  pour demarrer  "), cl05Hz));
  }

  if (ecran == 10)
  {
    lcd.printCenter(0, F("Remplissage"));

    // Volume
    double FQabs = abs(FQ);             // Valeur absolue le signe n'est pas géré
    int FQint1 = FQabs;                 // Récupère l'entier (678.0123 >> 678).
    float FQfrac = FQabs - FQint1;      // Récupère la fraction (678.0123 >> 0.0123).
    int FQint2 = trunc(FQfrac * 100); // Transforme la fraction en entier (0.0123 >> 123).
   
    snprintf(lgLigne, 20, "volume %01d.%02d / %01d L  ", FQint1, FQint2, csgDosage);
    lcd.printPos(0, 1, lgLigne);

   // Débit
    double FTabs = abs(FT);             // Valeur absolue le signe n'est pas géré
    int FTint1 = FTabs;                 // Récupère l'entier (678.0123 >> 678).
    float FTfrac = FTabs - FTint1;      // Récupère la fraction (678.0123 >> 0.0123).
    int FTint2 = trunc(FTfrac * 100); // Transforme la fraction en entier (0.0123 >> 123).

    snprintf(lgLigne, 20, "debit %01d.%02d L/min  ", FTint1, FTint2);
    lcd.printPos(0, 2, lgLigne);
  }

  if (ecran == 11)
  {
    lcd.printCenter(0, F("Consigne atteinte"));
  }

}

//========================== Fonctions Projet ==========================//
  

/// @brief Fonction Tone custom
/// La fonction Tone ne peut pas être utilisé dans ce projet car tous les Timer sont utilisés
/// @param pin Broche de sortie où est branché le buzzer
/// @param frequency Fréquence de la note à jouer
/// @param duration Durée du son
/// @param pause Delay d'attente (avant la note suivante)
void myTone(byte pin, int frequency, unsigned int duration, int pause)
{ // input parameters: Arduino pin number, frequency in Hz, duration in milliseconds
  unsigned long startTime=millis();
  unsigned long halfPeriod= 1000000L/(frequency*1.2)/2;
  pinMode(pin,OUTPUT);
  while (millis()-startTime< duration)
  {
    digitalWrite(pin,HIGH);
    delayMicroseconds(halfPeriod);
    digitalWrite(pin,LOW);
    delayMicroseconds(halfPeriod);
  }
  pinMode(pin,INPUT);
  if (pause) delay(pause);
}


/// @brief Fonction d'incrémentation / décrémentation avec bool
/// @param value valeur à inc / dec
/// @param up true >> incrémentation
/// @param down true >> décrémentation
/// @param step pas >> d'inc / dec
/// @param min valeur minimum
/// @param max valeur maximum
void ValUpDown(int &value, bool up, bool down, unsigned int step, int min, int max)
{
  // Incrémentation
  if (up && !down && int(value + step) <= max)
  {
    value += step;
  }
  
  // Décrémentation
  if (down && !up && int(value - step) >= min)
  {
    value -= step;
  }
}

void ValUpDown(byte &value, bool up, bool down, unsigned int step, int min, int max)
{
  // Incrémentation
  if (up && !down && int(value + step) <= max)
  {
    value += step;
  }
  
  // Décrémentation
  if (down && !up && int(value - step) >= min)
  {
    value -= step;
  }
}


/// @brief Affiche un défaut sur l'écran
/// @param msg Texte du défaut à afficher
void EcranDefaut(const char msg[])
{
    lcd.clear();
    ecran = 200;
    lcd.printCenter(0, "Error");
    lcd.printCenter(1, msg);
}