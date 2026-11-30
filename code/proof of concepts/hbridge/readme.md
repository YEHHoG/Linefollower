# H-Bridge proof of concept

minimale hard- & software + stappenplan dat aantoont dat 2 motoren onafhankelijk van elkaar kunnen draaien, en (traploos) regelbaar zijn in snelheid en draairichting.

1. Aansluitschema

## Aansluitschema

![ESP32 TB6612 aansluitschema](images/ESP32_TB6612_EasyEDA_preview.png)

                4x AA BATTERIJHOUDER
                  (6V nominaal)

               + 6V ───────────────┐
                                   │
                                   ├──── VM (TB6612)
                                   │
                              ┌────┴────┐
                              │  100nF  │
                              │   COND. │
                              └────┬────┘
                                   │
               - GND ──────────────┴──── GND (TB6612)
                  │
                  └───────────────────── GND (ESP32)


       ESP32 DEVKIT                 ADAFRUIT TB6612
        ┌──────────────┐             ┌─────────────────┐
        │              │             │                 │
        │  3V3 ────────┼─────────────┤ VCC             │
        │  3V3 ────────┼─────────────┤ STBY            │
        │              │             │                 │
        │  GPIO 5 ─────┼─────────────┤ PWMA            │
        │  GPIO 18 ────┼─────────────┤ AIN1            │
        │  GPIO 19 ────┼─────────────┤ AIN2            │
        │              │             │                 │
        │  GPIO 23 ────┼─────────────┤ PWMB            │
        │  GPIO 21 ────┼─────────────┤ BIN1            │
        │  GPIO 22 ────┼─────────────┤ BIN2            │
        │              │             │                 │
        │  GND ────────┼─────────────┤ GND             │
        │              │             │                 │
        │              │             │ AO1 ───────┐    │
        │              │             │            │    │
        │              │             │ AO2 ───────┤    │
        │              │             │            │    │
        │              │             │     LINKERMOTOR │
        │              │             │                 │
        │              │             │ BO1 ───────┐    │
        │              │             │            │    │
        │              │             │ BO2 ───────┤    │
        │              │             │            │    │
        │              │             │   RECHTERMOTOR  │
        │              │             │                 │
        └──────────────┘             └─────────────────┘
2. Hoe gebruik je de code?
	- Upload de code naar je ESP32.
	- Open de Serial Monitor in Arduino IDE.
	- Stel de baudrate in op 115200.
	- Kies als regeleinde Newline.
	- Typ een commando en druk op Enter.

3. Testcommando's
  A 100   -> Linkermotor vooruit, snelheid 100
  A -100  -> Linkermotor achteruit, snelheid 100
  B 150   -> Rechtermotor vooruit, snelheid 150
  B -150  -> Rechtermotor achteruit, snelheid 150
  STOP A  -> Linkermotor stoppen
  STOP B  -> Rechtermotor stoppen
  STOP    -> Beide motoren stoppen
  STATUS  -> Huidige instellingen tonen
