# Instructable

Een instructable is een stappenplan - zonder verdere uitleg - hoe je vertrekkend van de bill of materials en gebruik makend van de technische tekeningen de robot kan nabouwen. Ook de nodige stappen om de microcontroller te compileren en te uploaden staan beschreven.  

## Stap 1 – Componenten bestellen
1. Open de Bill of Materials (BOM).
2. Bestel alle componenten.

## Stap 2 – Transponders aansluiten
1. Plaats de zes fototransistoren isymetrisch tegenover het midden mangs de brede kant van 1 van de 2 prototyping boards, van links naar rechts.
2. Verbind de fototransistoren met de bijbehorende pull-upweerstanden van 4,7kΩ.
3. Verbind iedere pull-upweerstand tussen de collector en 3,3V.
4. Verbind iedere collector met de overeenkomstige analoge ingang van de ESP32.
5. Plaats per sensor een condensator van 100nF tussen de collector en GND.
6. Verbind de emitter van iedere fototransistor met GND.
7. Sluit de zes sensoren aan volgens onderstaande pinvolgorde.
| Sensor | ESP32 GPIO |
| --- | --- |
| Links – S1 | 33 |
| S2 | 32 |
| S3 | 35 |
| S4 | 34 |
| S5 | 39 |
| Rechts – S6 | 36 |

8. De diodes worden 2 per tak in serie aangesloten.
9. Plaats per tak één voorschakelweerstand van 180Ω.
10. Verbind de drie takken parallel met de 6V-voeding.
11. Controleer de polariteit van alle infrarood-leds.


## Stap 3 – Mechanische montage
1. Monteer de twee DC-motoren op het chassis.
2. Bevestig de wielen op de motorassen.
3. Bevestig deze met 1mm ijzerdraad door de gaten van het bord met de meccanohoekstukjes ertussen.
4. Bevestig het bord met de sensoren dwars op die met de motoren met een overlap van 4 gaten en bevestig deze aan elkaar met ijzerdraad.
5. Zet de ESP32 en de TB6612-motordriver op hun montageplaatsen.
6. Monteer de batterijhouder op de motoren met ijzerdraad en stukje dubbelzijdige tape ertussen voor extra grip.


## Stap 4 – Motordriver aansluiten
1. Verbind de twee motoraansluitingen van de linkermotor met AO1 en AO2 van de TB6612.
2. Verbind de twee motoraansluitingen van de rechtermotor met BO1 en BO2.
3. Verbind GPIO 5 met PWMA.
4. Verbind GPIO 18 met AIN1.
5. Verbind GPIO 19 met AIN2.
6. Verbind GPIO 23 met PWMB.
7. Verbind GPIO 21 met BIN1.
8. Verbind GPIO 22 met BIN2.
9. Verbind STBY met 3,3V.


## Stap 5 – Voeding aansluiten
1. Plaats vier AA-batterijen in de batterijhouder.
2. Verbind de positieve aansluiting van de batterijhouder met Vmotor + van de TB6612.
3. Verbind de negatieve aansluiting met de - van Vmotor.
4. Plaats een condensator van 100µF parallel over de + en - van de Vmotor.
5. Verbind de VCC-aansluiting van de TB6612 met 3,3V van de ESP32.
6. Verbind de GND van de ESP32, sensoren en motordriver met elkaar.
7. Verbind de Vin van esp32 met de positieve kant van de batterijhouder.
8. Controleer alle voedingsaansluitingen aan de hand van het elektrische schema.


## Stap 6 – Arduino IDE installeren en configureren
1. Download en installeer Arduino IDE via https://www.arduino.cc/en/software.
2. Open Arduino IDE.
3. Open de Boards Manager.
4. Zoek naar `esp32` van Espressif Systems.
5. Installeer het ESP32-boardpakket.
6. Open de Library Manager.
7. Installeer de bibliotheek `SerialCommand`.
8. Voeg de bibliotheek `EEPROMAnything` toe aan de Arduino-bibliotheekmap indien deze niet via Library Manager beschikbaar is.
9. Controleer of `BluetoothSerial.h` beschikbaar is via het geïnstalleerde ESP32-boardpakket.

## Stap 7 – Software compileren en uploaden
1. Download de Arduino-broncode van het project onder code/finaal.
2. Open het `.ino`-bestand in Arduino IDE.
3. Sluit de ESP32 met een USB-kabel aan op de computer.
4. Selecteer het juiste ESP32-board onder `Tools → Board`.
5. Selecteer de overeenkomstige COM-poort onder `Tools → Port`.
6. Klik op **Verify** om de software te compileren.
7. Los eventuele ontbrekende bibliotheken of compilatiefouten op.
8. Klik op **Upload** om de software naar de ESP32 te laden.
9. Wacht tot het uploadproces voltooid is.
10. Herstart de ESP32.

## Stap 8 – Bluetoothverbinding testen
1. Schakel Bluetooth in op de smartphone.
2. Zoek naar het Bluetooth-apparaat `LineFollower`.
3. Koppel het apparaat.
4. Open **Serial Bluetooth Terminal** op de smartphone.
5. Maak verbinding met `LineFollower`.
6. Verstuur het commando `debug`.
7. Controleer of de ESP32 de sensor- en regelinformatie terugstuurt.

## Stap 9 – Sensoren kalibreren
1. Plaats de robot op het zwarte gedeelte van de testbaan.
2. Zorg ervoor dat alle zes sensoren volledig boven het zwarte oppervlak staan.
3. Verstuur `calibrate black`.
4. Verplaats de robot naar het witte gedeelte van de testbaan.
5. Zorg ervoor dat alle zes sensoren volledig boven het witte oppervlak staan.
6. Verstuur `calibrate white`.
7. Verstuur `debug`.
8. Controleer of de zwart- en witreferentiewaarden opgeslagen zijn.

## Stap 10 – Rijparameters instellen
1. Stel de gewenste cyclustijd in met `set cycle [µs]`.
2. Stel het basisvermogen in met `set power [waarde]`.
3. Stel de links-rechtscorrectie in met `set diff [waarde]`.
4. Stel de proportionele versterking in met `set kp [waarde]`.
5. Schakel de debugmodus in met `set debug on`.
6. Controleer de sensorwaarden en berekende positie.
7. Pas de parameters aan totdat de robot de lijn stabiel volgt.
8. Schakel de debugmodus uit met `set debug off`.

## Stap 11 – Eerste testrit
1. Plaats de robot op een vlakke testbaan met een duidelijk zwart lijnpatroon op een witte ondergrond.
2. Controleer of de sensoren boven de lijn gepositioneerd zijn.
3. Zet de robot op de testbaan.
4. Verstuur `run on` via Bluetooth.
5. Controleer of beide motoren correct draaien.
6. Controleer of de robot de lijn volgt.
7. Verstuur `run off` om de robot te stoppen.
8. Herhaal de test indien nodig met aangepaste rijparameters.
