void setup() {
    Serial.begin(115200);                      // USB to PC
    Serial1.begin(115200, SERIAL_8N1, 44, 43); // modem: RX=D7, TX=D6
    delay(2000);
    Serial.println("Passthrough ready. Type AT");
    Serial1.println("AT");
}

void loop() {
    while (Serial1.available()) Serial.write(Serial1.read());
    while (Serial.available())  Serial1.write(Serial.read());
}

/*
This program allows you to send commands to the cat-m sim module to test if its good to go or not

Following cmds and what they mean:
In the Serial Monitor, set the line ending to "Both NL & CR" and the baud rate to 115200. Useful commands to try:

There's no AT command to turn it back on. `AT+CPOWD=1` powers it off, but once it's off the UART is dead, and on this board the only way to restart it is to cut and restore the 5V supply. That's what your MOSFET is for. If you want it quiet without fully powering off, use `AT+CFUN=0` (radio off, UART still alive), then `AT+CFUN=1` to bring the radio back.

**Power / control**
| Command | Does |
|---|---|
| `AT+CPOWD=1` | Clean shutdown (then cut power) |
| `AT+CFUN=0` | Radio off, modem stays awake (low power) |
| `AT+CFUN=1` | Radio back on |
| `AT+CFUN=1,1` | Reboot the modem |
| `AT+CPSMS=1` | Enable PSM deep sleep (network must support it) |

**Basics / debug**
| Command | Does |
|---|---|
| `AT` | Alive check |
| `ATI` / `AT+CGMR` | Model / firmware |
| `AT+CMEE=2` | Readable error messages |
| `ATE0` / `ATE1` | Echo off / on |
| `AT+CPIN?` | SIM status |

**Network**
| Command | Does |
|---|---|
| `AT+CNMP=38` | LTE only |
| `AT+CMNB=1` / `2` / `3` | Cat-M / NB-IoT / both |
| `AT+CSQ` | Signal (99 = none) |
| `AT+CEREG?` | Registration (`0,1` or `0,5` = registered) |
| `AT+COPS?` | Which carrier it's on |
| `AT+CPSI?` | Detailed info: band, mode, cell |

**Data connection**
| Command | Does |
|---|---|
| `AT+CNCFG=0,1,"apn"` | Set the APN (your carrier/SIM provider gives you this) |
| `AT+CNACT=0,1` | Connect to data |
| `AT+CNACT?` | Show the IP if connected |
| `AT+CNACT=0,0` | Disconnect |

**Time**
| Command | Does |
|---|---|
| `AT+CLTS=1` | Get time from the network |
| `AT+CCLK?` | Read the clock |

The full list is in the "SIM7070_SIM7080_SIM7090 Series_AT Command Manual_V1.04" linked in your PDF. The MQTT and HTTP application notes listed there cover the send-data commands for when you get that far.
*/