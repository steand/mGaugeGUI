# mGaugeGUI

This software is the GUI component of mGauge.

## What is mGauge?

mGauge consists of two components connected via Bluetooth Low Energy (BLE).


### ESP32 Gauge

Measuring device with 2 functions, based on an ESP32-S3

- INA219 for measuring DC current

- Voltage: 0-26V

- Current: 0-3.2A

- Power: 0-83.2W

- 3.5" LCD display for current and voltage

- xy-FX35 as an electronic resistor
with a maximum power rating of 35W (1-25V, 0-5A)

Code i, repository  [mGaugeGUI](https://github.com/steand/mGaugeESP) 

### GUI
Qt PC software for displaying and recording measurement data

- Plotting of measured values
- Saving measured values ​​as *.csv files

![GUI](doc/gui.jpg)
