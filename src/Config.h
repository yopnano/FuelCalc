#ifndef Config_hg
#define Config_hg


#define ProjectName "Fuel Calc [V3.0]"

#define UsingLib_Serial
#define UsingLib_IR
// #define UsingLib_433MHz
#define UsingLib_Servo
#define UsingLib_LcdI2c
// #define UsingLib_PID
// #define UsingLib_RTC


// LctrlMoteur =====================================================================================

/// @brief Fonctionnement de la rampe lors d'un changement de sens
/// @param 0 : le moteur ralentis jusqu'à l'arrêt puis repart
/// @param 1 : le moteur ralentis jusqu'au min puis repart
#define LctrlMoteurSeuilReprise 0

#endif // Config_hg