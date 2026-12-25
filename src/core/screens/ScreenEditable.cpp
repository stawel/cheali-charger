/*
    cheali-charger - open source firmware for a variety of LiPo chargers
    Copyright (C) 2015  Pawel Stawicki. All right reserved.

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
#include "memory.h"
#include "Screen.h"
#include "LcdPrint.h"
#include "ProgramData.h"
#include "TheveninMethod.h"
#include "Settings.h"
#include "Hardware.h"
#include "Program.h"
#include "DelayStrategy.h"
#include "Version.h"
#include "ProgramDCcycle.h"
#include "Monitor.h"
#include "PolarityCheck.h"
#include "ScreenMethods.h"
#include "Balancer.h"
#include "ScreenEditable.h"
#include "Utils.h"


namespace Screen { namespace Editable {

    int getKeyboardDir() {
        if(Screen::keyboardButton == BUTTON_INC) {
            return 1;
        }
        if(Screen::keyboardButton == BUTTON_DEC) {
            return -1;
        }
        return 0;
    }

} } //namespace Screen::Editable


void Screen::Editable::displayLEDScreen()
{
    static uint8_t editTarget_ = 0; // 0 = current limit, 1 = voltage set point

    if(Screen::keyboardButton == BUTTON_START) {
        editTarget_ = editTarget_ ? 0 : 1;
        Screen::keyboardButton = BUTTON_NONE;
    } else {
        int dir = getKeyboardDir();
        if(dir) {
            if(editTarget_ == 0) {
                change0ToInfSmart(&Strategy::maxI, dir);
            } else {
                changeMinToMaxSmart(&ProgramData::battery.Vc_per_cell, dir, 0, MAX_CHARGE_V);
                Strategy::endV = ProgramData::getVoltage(ProgramData::VCharged);
                Monitor::updateVoltageLimit(true);
            }
            Screen::keyboardButton = BUTTON_NONE;
        }
    }

    //line0: measured output voltage and current
    lcdSetCursor0_0();
    AnalogInputs::printRealValue(AnalogInputs::Vout, 8);
    AnalogInputs::printRealValue(AnalogInputs::Iout, 8);
    lcdPrintSpaces();

    //line1: set points, '>' marks the one INC/DEC edits
    lcdSetCursor0_1();
    lcdPrintChar(editTarget_ == 1 ? '>' : ' ');
    lcdPrintVoltage(ProgramData::getVoltage(ProgramData::VCharged), 6);
    lcdPrintChar(' ');
    lcdPrintChar(editTarget_ == 0 ? '>' : ' ');
    lcdPrintCurrent(Strategy::maxI, 7);
    lcdPrintSpaces();
}

