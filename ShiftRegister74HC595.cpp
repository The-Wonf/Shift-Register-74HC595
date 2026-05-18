#include <Arduino.h>
#include "ShiftRegister74HC595.h" //Local librairie "", global <>

ShiftRegister74HC595::ShiftRegister74HC595(int OutputEnablePin, int DatasPin, int ShiftClockPin, int StoreClockPin){
    _StoreClockPin = StoreClockPin;
    _ShiftClockPin = ShiftClockPin;
    _DatasPin = DatasPin;
    _OutputEnablePin = OutputEnablePin;
    //Register initiation
    _memoryRegister = 0b00000000; // Virtual register initialized to 0x00
};

void ShiftRegister74HC595::begin(){
    //Pin initiation
    pinMode(_DatasPin, OUTPUT);             digitalWrite(_DatasPin, LOW);
    pinMode(_ShiftClockPin, OUTPUT);        digitalWrite(_ShiftClockPin, LOW);
    pinMode(_StoreClockPin, OUTPUT);        digitalWrite(_StoreClockPin, LOW);
    pinMode(_OutputEnablePin, OUTPUT);      digitalWrite(_OutputEnablePin, HIGH);      // HIGH = No output for now
}

void ShiftRegister74HC595::ByteToSend(int QnOutput,bool state){
    //Which bit of the number to write on the memory register, starting at 0 for the least significant bit
    bitWrite(_memoryRegister,QnOutput,state);
    //Still low when modifying the 8Bit Storage register, avoiding weird behaviour.
    digitalWrite(_StoreClockPin, LOW);
    //Sending all the byte using the intern clock.
    shiftOut(_DatasPin,_ShiftClockPin,MSBFIRST,_memoryRegister);
    //Set it high. Goes from 8Bit Storage register to State Outputs. You see the result.
    digitalWrite(_StoreClockPin, HIGH);
};    

void ShiftRegister74HC595::EnableOutputData(){
    digitalWrite(_OutputEnablePin,LOW);
};

void ShiftRegister74HC595::DisableOutputData(){
    digitalWrite(_OutputEnablePin,HIGH);
};