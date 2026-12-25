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
#include "SimpleChargeStrategy.h"
#include "ProgramData.h"
#include "Screen.h"
#include "Hardware.h"
#include "TheveninMethod.h"
#include "Program.h"
#include "memory.h"

//Output regulation for the "supply" (LED) battery class.
//
//The SMPS itself only has a current control loop (see SMPS_PID), so a
//current setpoint has to be derived from the voltage error here.
//A pure proportional law is used on purpose:
//   Vout < setpoint - SUPPLY_CV_BAND : current setpoint = Strategy::maxI
//   Vout >= setpoint                 : current setpoint = 0
//   otherwise                        : linear taper between both
//There is no integrating term, so this cannot wind up. The band is small:
//overshoot above the set point is already prevented by the fast clamp in
//SMPS_PID (ADC rate), so a wide droop is not needed for stability.
//
//A fast clamp in SMPS_PID (see setCVLimit) holds the output at/below the
//set point at ADC rate - this is what keeps the voltage from rising past
//the set point with an open output.
//
//Note: the discharge stage cannot be used as a bleed on this hardware - it
//shares a pin with the SMPS boost stage, so the two are mutually exclusive.
//The output can therefore only be pulled *down* by the connected load;
//lowering the set point does not lower the output voltage while unloaded.
#define SUPPLY_CV_BAND  ANALOG_VOLT(0.050)

namespace SimpleChargeStrategy {

    Strategy::statusType doStrategy();

    const Strategy::VTable vtable PROGMEM = {
        powerOn,
        powerOff,
        doStrategy
    };
}


void SimpleChargeStrategy::powerOn()
{
    SMPS::powerOn();
    TheveninMethod::initialize(true);
    SMPS::trySetIout(Strategy::minI);
}

void SimpleChargeStrategy::powerOff()
{
    SMPS::powerOff();
}

Strategy::statusType SimpleChargeStrategy::doStrategy()
{
    AnalogInputs::ValueType Vout = AnalogInputs::getVout();
    AnalogInputs::ValueType newI;

    if(Vout + SUPPLY_CV_BAND <= Strategy::endV) {
        newI = Strategy::maxI;
    } else if(Vout >= Strategy::endV) {
        newI = 0;
    } else {
        uint32_t frac = Strategy::endV - Vout;   // 0 .. SUPPLY_CV_BAND
        newI = (AnalogInputs::ValueType)(((uint32_t)Strategy::maxI * frac) / SUPPLY_CV_BAND);
    }
    SMPS::trySetIout(newI);

    return Strategy::RUNNING;
}

void SimpleChargeStrategy::calculateThevenin()
{
    if(AnalogInputs::isOutStable()) TheveninMethod::calculateRthVth(SMPS::getIout());
}
