#ifndef ShiftRegister74HC595_h
#define ShiftRegister74HC595_h

#include <Arduino.h>

class ShiftRegister74HC595 { 
    public :

    enum { Q0, Q1, Q2, Q3, Q4, Q5, Q6, Q7 }; //Related to Q outputs.
    // =========================================
    // Constructor : Get the needed pins to work
    // =========================================
    ShiftRegister74HC595(int OutputEnablePin,int DatasPin,int ShiftClockPin,int StoreClockPin);
    // ==============================================
    // Function : initializes the assignment of pins
    // ==============================================
    void ShiftRegister74HC595::begin();

    // ==============================================================================================================
    // Function : Send a byte to 74HC595 using the STATE OUTPUTS
    // The rising edge on his function able to transfer from STAGE SHIFT REGISTER to STORAGE REGISTER and lock data.
    // ==============================================================================================================
    void ByteToSend(int QnOutput,bool state);

    // =====================================================================
    // Function : Send the command that allow the 74HC595 to display results
    // =====================================================================
    void EnableOutputData();

    void DisableOutputData();

    private :
    // ====================================================================================================
    // List of variables : Used in .cpp file as a gateway from a temporary variable to a permanent variable.
    // ====================================================================================================

    int _StoreClockPin;  // ST_CP
    int _ShiftClockPin;  // SH_CP
    int _DatasPin;       // Data, DS
    int _OutputEnablePin;// /OE

    byte _memoryRegister;// Virtual register initialized to 0x00
};
#endif //Header guards