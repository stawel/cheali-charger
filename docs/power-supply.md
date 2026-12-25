# Supply mode (using the charger as a lab power supply)

The charger can be used as a (crude) constant voltage / constant current
bench supply. This is what the old "LED" battery type was repurposed for:
it keeps the same run-time behaviour, only the name and the controls were
made supply-friendly.

## How to use

1. In the battery/program selection menu choose the **Supply** battery type.
2. In the program menu select **supply**
   (the second entry, **settings**, opens the settings page with the set
   voltage (`V set`), current limit (`I set`) and the time limit).
3. On the start screen press the start button. Voltage set point up to the
   hardware maximum of the charger applies.
4. While running:
   - top row shows the measured output voltage and current,
   - bottom row shows the selected set point (marked with `>`);
     `START` toggles between the voltage and the current limit,
     `INC`/`DEC` adjust the selected value.

## How it works

- The SMPS only has a current control loop. All charging strategies derive
  a *current demand* from the voltage error. The supply strategy uses a
  proportional law: full current far below the set point, ramping linearly
  to zero as the output voltage approaches the set point (with a 0.05 V
  regulation band). There is no integrator, so the loop cannot wind up.
- The voltage is held at the set point by a clamp inside the SMPS control
  loop (evaluated at ADC conversion rate), which holds the output stage
  off whenever the output voltage ADC reading reaches the set point. This
  is much faster than the strategy loop and keeps the output from rising
  past the set point, even with an open output.
- This charger cannot *sink* current (the discharge stage shares a pin
  with the SMPS boost stage, so they cannot run together). The output can
  only rise; lowering the set point does not lower the output voltage while
  no load is connected. Connected loads will pull it down naturally.
- Load regulation is proportional: up to 0.05 V droop at full current
  (worst case), much less at typical currents. The fast in-loop clamp
  holds the output at/below the set point even with no load. Watch the
  measured voltage on the screen.
- Current is additionally limited by the normal hardware current loop and
  by `settings.maxPc` (max charge power), as in every other mode.
- The time limit setting works as a "auto-off" timer.
- While running, the output voltage set point can be changed with
  INC/DEC and takes effect immediately. Changing the set point re-arms
  the internal over-voltage cutoff (`Vset + 3V`, capped at the hardware
  maximum) automatically.

## Safety notes

- **Do not connect a charged battery backwards or an externally powered
  device to the output.** The output stage cannot sink arbitrary external
  energy; a voltage higher than the set point on the output cannot be
  regulated down. The charger's usual reverse-polarity warning beeps, but
  the unit cannot protect itself from being *back-fed* with a higher
  voltage.
- Removing the load while running is safe: the output stays at the set
  point (the output capacitor holds it); lower the set point and it stays
  there until something discharges it.
- Output capacitors are discharged through the internal discharge resistor
  when the supply is switched on (same behaviour as the LED mode).
- The over-voltage protection (`set point + 3 V`) still aborts the output
  if it is ever exceeded (e.g. heavy capacitive load bounce, or an output
  stage fault); the run stops with "V limit".
- Lowering the set point while a charged output capacitor or an external
  source holds the output up does not drain it - it stays there until
  something (a load) pulls it down.
- This is a charger repurposed as a supply, not a calibrated, certified
  instrument. Don't use it for measurements, medical equipment or as the
  only protection of something precious.

## Model-specific caveats

- **50 W class (imaxB6 clones, Turnigy A-6-10, Accucel 6/8, MEGA 200/400,
  GTPower A6-10-based 50 W units)** and all **Nuvoton M051/NUC029xAN**
  targets hold the output with the fast SMPS loop clamp described above.
- The **200 W "generic" targets (GTPowerA6-10, ADC-Keyboard/Balance-port
  analyzers)** have no SMPS current controller in firmware at all; there
  the supply mode works, but the output is regulated only by the slower
  strategy loop, like the rest of those chargers.
- ** imax B6 clones:** fully supported, this is the reference target.

## LED usage

The mode is unchanged for actual LED use: constant current into the LED,
same set-points, same screen. The UI just makes clearer what it does.
