# H-Bridge proof of concept

minimale hard- & software + stappenplan dat aantoont dat 2 motoren onafhankelijk van elkaar kunnen draaien, en (traploos) regelbaar zijn in snelheid en draairichting.

1. Aansluitschema

![ESP32 TB6612 aansluitschema](ESP32_TB6612_EasyEDA_preview.png)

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
