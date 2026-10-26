#pragma once
#include <RadioLib.h>
#include "radio_layout.h"

// Preserve OpenHop's preamble-aware receive mask and SX126x patch on every chip.
class OpenHopSX1262 : public SX1262 {
public:
    using SX1262::SX1262;
    int16_t startReceive() override;
    int16_t applyRegisterPatch08B5();
};
class RadioHardware {
public:
    static RadioHardware* create(const RadioDescriptor& descriptor);
    static bool validBindings();
    static void prepareBoot();
    static void enableRails();
    ~RadioHardware();
    OpenHopSX1262& chip() { return *chip_; }
private:
    RadioHardware(Module* module, OpenHopSX1262* chip) : module_(module), chip_(chip) {}
    Module* module_;
    OpenHopSX1262* chip_;
};
