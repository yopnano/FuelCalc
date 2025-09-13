#ifndef Lalm_fTempoBit_h
#define Lalm_fTempoBit_h

// #include <Lsys\Lsys.h>
#include <Arduino.h>

class Lalm_fTempoBit
{
public:

    enum TypeAlm
    {
        tempo,
        tempo_SetReset
    };

    Lalm_fTempoBit(const TypeAlm &Type = tempo);

    bool Rearm;
    byte EnableDef;
    byte RecapDef;
    String RecapStr;

    void main(  const bool &ft1Hz,
                const char String0[] = "",
                const bool &Condition0 = false,
                const uint16_t &PresetCdt0 = 0,
                const char String1[] = "",
                const bool &Condition1 = false,
                const uint16_t &PresetCdt1 = 0,
                const char String2[] = "",
                const bool &Condition2 = false,
                const uint16_t &PresetCdt2 = 0,
                const char String3[] = "",
                const bool &Condition3 = false,
                const uint16_t &PresetCdt3 = 0,
                const char String4[] = "",
                const bool &Condition4 = false,
                const uint16_t &PresetCdt4 = 0,
                const char String5[] = "",
                const bool &Condition5 = false,
                const uint16_t &PresetCdt5 = 0,
                const char String6[] = "",
                const bool &Condition6 = false,
                const uint16_t &PresetCdt6 = 0,
                const char String7[] = "",
                const bool &Condition7 = false,
                const uint16_t &PresetCdt7 = 0);

    bool _ft1s;
    byte _type;

    uint16_t _tempo1sCdt0;
    uint16_t _tempo1sCdt1;
    uint16_t _tempo1sCdt2;
    uint16_t _tempo1sCdt3;
    uint16_t _tempo1sCdt4;
    uint16_t _tempo1sCdt5;
    uint16_t _tempo1sCdt6;
    uint16_t _tempo1sCdt7;
private:

    
    void ctrlDef(const byte &bit, const bool &cdt, const uint16_t &preset, uint16_t &tempoDef, const char Str []);

};


#endif