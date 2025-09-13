#include <Lalm_fTempoBit.h>

void Lalm_fTempoBit::ctrlDef(const byte &bit, const bool &cdt, const uint16_t &preset, uint16_t &tempoDef, const char Str [])
{
    // Incrementation Tempo defaut
    if (cdt && (tempoDef < preset) && _ft1s)
        tempoDef ++;

    // Reset Tempo Defaut
    if ((_type == tempo_SetReset && Rearm && bitRead(RecapDef, bit)) || not cdt)
        tempoDef = 0;

    // Condition du défaut si type NoAck
    if (_type == tempo)
        bitWrite(RecapDef, bit, tempo >= preset && cdt && bitRead(EnableDef, bit));
        
    // Condition du défaut si type Ack
    if (_type == tempo_SetReset && tempoDef >= preset && cdt && bitRead(EnableDef, bit))
        bitWrite(RecapDef, bit, true);

    // Texte Défaut
    if (bitRead(RecapDef, bit))
        RecapStr = Str;
}


Lalm_fTempoBit::Lalm_fTempoBit(const TypeAlm &Type) :
    Rearm (false),
    EnableDef (-1),
    RecapDef (0),
    RecapStr (""),
    _type (Type),
    _tempo1sCdt0 (0),
    _tempo1sCdt1 (0),
    _tempo1sCdt2 (0),
    _tempo1sCdt3 (0),
    _tempo1sCdt4 (0),
    _tempo1sCdt5 (0),
    _tempo1sCdt6 (0),
    _tempo1sCdt7 (0)  
{}

void Lalm_fTempoBit::main(
    const bool &ft1Hz,
    const char String0 [],
    const bool &Condition0,
    const uint16_t &PresetCdt0,
    const char String1 [],
    const bool &Condition1,
    const uint16_t &PresetCdt1,
    const char String2 [],
    const bool &Condition2,
    const uint16_t &PresetCdt2,
    const char String3 [],
    const bool &Condition3,
    const uint16_t &PresetCdt3,
    const char String4 [],
    const bool &Condition4,
    const uint16_t& PresetCdt4,
    const char String5 [],
    const bool &Condition5,
    const uint16_t &PresetCdt5,
    const char String6 [],
    const bool &Condition6,
    const uint16_t &PresetCdt6,
    const char String7 [],
    const bool &Condition7,
    const uint16_t &PresetCdt7) 
{
    _ft1s = ft1Hz;

    // Réarmement
    if (Rearm && _type == tempo_SetReset)
    {
        RecapDef = 0;
        RecapStr = "";
    }     

    ctrlDef(0, Condition0, PresetCdt0, _tempo1sCdt0, String0);
    ctrlDef(1, Condition1, PresetCdt1, _tempo1sCdt1, String1);
    ctrlDef(2, Condition2, PresetCdt2, _tempo1sCdt2, String2);
    ctrlDef(3, Condition3, PresetCdt3, _tempo1sCdt3, String3);
    ctrlDef(4, Condition4, PresetCdt4, _tempo1sCdt4, String4);
    ctrlDef(5, Condition5, PresetCdt5, _tempo1sCdt5, String5);
    ctrlDef(6, Condition6, PresetCdt6, _tempo1sCdt6, String6);
    ctrlDef(7, Condition7, PresetCdt7, _tempo1sCdt7, String7);
}