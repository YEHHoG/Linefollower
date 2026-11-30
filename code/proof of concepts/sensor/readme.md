# Sensoren proof of concept

minimale hard- en software die aantoont dat minimaal 6 sensoren onafhankelijk van elkaar kunnen uitgelezen worden (geen calibratie, normalisatie of interpolatie). Hierbij moet een zo groot mogelijk bereik van de AD converter benut worden (indien van toepassing)

1. Aansluitschema

![ESP32 TB6612 aansluitschema](SCH_Sensoren_1-P1_2026-11-30.png)

2.Hardware opbouwen
	- Sluit de zes fototransistoren aan.
	- Plaats per sensor een weerstand van 4,7kΩ.
	- Plaats per sensor een condensator van 100µF.
	- Sluit de zes ADC-signalen aan op de ESP32.
	- Verbind alle GND-aansluitingen.
	- Maak drie takken van telkens twee IR-leds in serie.
	- Plaats per tak een weerstand van 180Ω.
	- Sluit de takken aan op 6V.
	- Controleer de polariteit en stroom.

3. Arduino IDE configureren
	- Selecteer je ESP32-board.
	- Selecteer de juiste COM-poort.
	- Open Sensoren_PoC.ino.
	- Upload de code.

4. Metingen uitvoeren
	- Open de Serial Monitor op 115200 baud.
	- Commando's:
	   r = eenmalige meting
	   c = continue metingen
	   s = stop continue metingen