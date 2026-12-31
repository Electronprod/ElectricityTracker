# ElectricityTracker

An Arduino device for SMS notifications on power disruptions

## Functionality

* Sends SMS alerts when the power goes out or is restored
* Replies with current temperature and humidity upon receiving a specific SMS command

## Hardware

* ***LGT8F328P*** – Chinese clone of Arduino Nano
* ***SIM800L*** – GSM/GPRS module (with a power converter)
* ***DHT11/DHT22*** – temperature and humidity sensor
* LiPo battery and charger/protection module (I use TP4056 board)
* ***10 kΩ resistor*** – to connect the power input line to the Arduino

## Wiring

```mermaid
flowchart TD
    PSU["5V Power Supply (Mains)"] -->|" IN+ / IN- "| TP["TP4056 Charger & Protection"]
    TP <-->|" B+ / B- "| BAT["LiPo Battery"]
    TP -->|" OUT+ / OUT- "| MCU["LGT8F328P (Arduino Nano)"]
    TP -->|" OUT+ / OUT- "| DC["Power converter"]
    DC -->|" VCC / GND "| SIM["SIM800L"]
    MCU -->|" 5V / GND "| DHT["DHT11 / DHT22"]
    PSU -.->|" +5V via 10 kΩ "| D2["D2 (Power Check)"]
    D2 --- MCU
    MCU <-->|" D5 (TX) -> RX<br>D6 (RX) <- TX "| SIM
    MCU <-->|" D9 <-> DATA "| DHT
    style MCU fill: #1f6feb, stroke: #fff, color: #fff
    style PSU fill: #2ea043, stroke: #fff, color: #fff
    style TP fill: #d29922, stroke: #fff, color: #fff
```

```text
+-------------------+                   +-----------------------+
|  5V Power Supply  |                   |      LGT8F328P        |
|   (Mains Detect)  |     10 kΩ         |    (Arduino Nano)     |
|              +5V -+----[=====]--------+ D2                    |
|              GND -+--+                |                       |
+--------+----------+  |                |                       |
         |             |                |                       |
         v             v                |                       |
+-----------------------+               |                       |
|    TP4056 Charger     |   +-------+   |                       |
|  (IN+ / IN- from PSU) +---+ LiPo  |   |                       |
|     & Protection      |   +-------+   |                       |
+----+-------------+----+               |                       |
     | OUT+        | OUT-               |                       |
     +-------------|--------------------+ VCC (5V)              |
     |             +--------------------+ GND                   |
     |             |                    |                       |
     v             v                    |                       |
+-----------------------+               |                       |
|    Power converter    |               |                       |
+----+-------------+----+               |                       |
     |             |                    |                       |
     v             v                    |                       |
+-----------------------+               |                       |
|        SIM800L        |               |                       |
|              VCC / GND+               |                       |
|                    RX +---------------+ D5 (SoftSerial TX)    |
|                    TX +---------------+ D6 (SoftSerial RX)    |
+-----------------------+               |                       |
                                        |                       |
+-----------------------+               |                       |
|     DHT11 / DHT22     |               |                       |
|                   VCC +---------------+ VCC (5V)              |
|                  DATA +---------------+ D9                    |
|                   GND +---------------+ GND                   |
+-----------------------+               +-----------------------+
```


