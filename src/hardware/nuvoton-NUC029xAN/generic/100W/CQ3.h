/*
    cheali-charger - open source firmware for a variety of LiPo chargers
    Copyright (C) 2013  Paweł Stawicki. All right reserved.

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/
#ifndef IMAXB6_H_
#define IMAXB6_H_

#include "HardwareConfig.h"

#include "Keyboard.h"
#include "Time.h"
#include "SMPS.h"
#include "Discharger.h"
#include "Buzzer.h"
#include "AnalogInputsADC.h"

#include STRINGS_HEADER


namespace hardware {
    void initializePins();
    void initialize();
    void delay(uint16_t t);

    uint8_t getKeyPressed();
    void setBuzzer(uint8_t val);
    void setFan(bool enable);
    void setLCDBacklight(uint8_t val);

    void setBatteryOutput(bool enable);
    void setChargerOutput(bool enable);
    void setDischargerOutput(bool enable);
    void setBalancerOutput(bool enable);
    bool isReversePolarity();

    void setChargerValue(uint16_t value);
    void setDischargerValue(uint16_t value);
    void setVoutCutoff(AnalogInputs::ValueType v);
    void setCVLimit(AnalogInputs::ValueType v);
    void setBalancer(uint8_t balance);

    void doInterrupt();

    void soundInterrupt();
    uint16_t getPIDValue();

    void setExternalTemperatueOutput(bool enable);
}


#endif /* IMAXB6_H_ */
