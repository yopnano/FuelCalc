#ifndef Mapping_h
#define Mapping_h

#include <BeOutil.h>

#include "Lalm_fTempoBit.h"

// Instances
Lctrl_VariateurPWM P01(-1,6,7,-1,9); // Pompe sur variateur S500 Analogique
Lhw_Lcd lcd(0x27, 20,4); // Ecran LCD 20x4 I2C
Lcpt_Fpulse FX01(2); // Débitmètre
Lcom_RX_IR ir(3); // Décodeur Infrarouge


// Prototypes
void myTone(byte pin, int frequency, unsigned int duration, int pause = 0);
void ValUpDown(int &value, bool up, bool down, unsigned int step = 1, int min = 0, int max = 100);
void ValUpDown(byte &value, bool up, bool down, unsigned int step = 1, int min = 0, int max = 100);
void EcranDefaut(const char msg[]);

void Modsetup(void)
{
    #ifdef UsingLib_Serial
        Serial.begin(9600);
        ProjectInfos();
    #endif

    // Setup instances
    P01.setup();
    P01.pidMode(true);
    FX01.setup();
    ir.setup();

    lcd.init();
    lcd.backlight();
}

void ModMain(void)
{
    sys.main();

    // Main instances
    P01.main();
    FX01.main();
    ir.main();
}


// Global Arrays Enums
enum remoteCommands
{
    power,
    video,
    left,
    menu,
    right,
    mode
};

const short remoteCodeSize = 6;
uint32_t remoteCode[remoteCodeSize] =
{
    0xED126B86,
    0xE41B6B86,
    0xFB046B86,
    0xFA056B86,
    0xF9066B86,
    0xE51A6B86
};

#endif