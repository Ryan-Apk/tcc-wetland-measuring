## Overview
This folder is the firmware for the hub device which handles communications with the wider internet. It also measures some of its own sensor data.

Currently the firmware measures some of the sensors it has onboard and then sends that information off via wifi, this will be cell later on. 

### Structure

##### Docs.md
This file.

##### esp32-firmware.ino
The main entry into the program, handles setting up the firmware and the loop.

### Src folder

##### leaflink.cpp + leaflink.h
The 2 files responsible for interleaf communication. This contains the code for handling lora communications from setup to individual communications and avoiding over chatter.

##### rtc.cpp + rtc.h
The 2 files related to real time clock communication.

##### old-programs
Legacy ino files that were used during developement

##### sensors.cpp + sensors.h
Contains all the sensors that are being read, from their startup to reading.

##### uplink.cpp + uplink.h
These files handle sending information off of the device, so to an endpoint that is off device. Currently contains wifi communications, but will use http over cell in the futrue.

