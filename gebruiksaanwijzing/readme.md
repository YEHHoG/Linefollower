# Gebruiksaanwijzing

### opladen / vervangen batterijen
De robot wordt gevoed door een batterijhouder met 4 AA-batterijen (nominaal 6V). Wanneer de batterijen leeg zijn, kan de batterijhouder uit zijn bevestiging worden gehaald. Vervang de vier batterijen door nieuwe exemplaren en let hierbij op de aangegeven polariteit (+ en −).
Oplaadbare 1,5V AA-batterijen zijn eveneens mogelijk, op voorwaarde dat ze geschikt zijn voor de gebruikte batterijhouder en lader. Gewone NiMH-batterijen hebben doorgaans een nominale spanning van 1,2V per cel en leveren dus een lagere totale voedingsspanning.
De batterijhouder bevat geen ingebouwde laadfunctie. Laad de batterijen uitsluitend op met een geschikte externe batterijlader.

### draadloze communicatie
De robot kan draadloos worden bediend via Bluetooth Classic. Hierdoor kan zowel de laptop als de smartphone commando's naar de ESP32 sturen. De robot kan op zijn beurt statusinformatie en debuggegevens terugsturen.
De Bluetoothverbinding wordt verzorgd door de ESP32 en is herkenbaar onder de naam LineFollower.

#### verbinding maken
Met een smartphone:
	1. Schakel Bluetooth in op de smartphone.
	2. Open de Bluetooth-instellingen en zoek naar het apparaat LineFollower.
	3. Koppel de smartphone met de ESP32.
	4. Open de applicatie Serial Bluetooth Terminal van Kai Morich.
	5. Selecteer LineFollower en maak verbinding.
	6. Verstuur commando's via het tekstinvoerveld.


Met een laptop:
	1. Sluit de Linefollower aan een USB-poort van de laptop.
	2. Duid de juiste port en board aan in de IDE, 115200 baud.
	3. Zet SerialCommand sCmd(SerialBT); op lijn 9 in commentaar en haal //SerialCommand sCmd(SerialPort); uit commentaar op de volgende lijn.
	4. Upload en open de seriële terminal.
	5. Verstuur commando's via het tekstinvoerveld.

#### commando's

|Commando|omschrijving|
|----------|----------|
| `debug` | Vraagt eenmalig de debuginformatie op via Bluetooth. |
| `set debug on` | Activeert automatische debuginformatie. |
| `set debug off` | Deactiveert automatische debuginformatie. |
| `run on` | Start de lijnvolgfunctie en activeert de motoruitgangen. |
| `run off` | Stopt de lijnvolgfunctie en schakelt de motor-PWM uit. |
| `set cycle [µs]` | Stelt de cyclustijd van de software in microseconden in. |
| `set power [0..200]` | Stelt het basisvermogen van de motoren in. |
| `set diff [0..1]` | Regelt de correctiefactor voor het verschil tussen beide motoren. 
| `set kp [waarde]` | Stelt de proportionele versterkingsfactor van de regelaar in. |
| `calibrate black` | Meet en bewaart de referentiewaarden voor zwart. |
| `calibrate white` | Meet en bewaart de referentiewaarden voor wit. |

Met het commando debug wordt informatie over de werking van de robot opgevraagd.
	- De volgende gegevens worden weergegeven:
	- Cyclustijd van de software.
	- Gekalibreerde zwartwaarden van de zes sensoren.
	- Gekalibreerde witwaarden van de zes sensoren.
	- Genormaliseerde sensorwaarden.
	- Berekende positie van de lijn.
	- Basisvermogen van de motoren.
	- Verschilcorrectie (diff).
	- Proportionele versterking (kp).
	- Maximale berekende uitvoeringstijd.

Met set debug on wordt deze informatie automatisch bij iedere regelcyclus weergegeven. Met set debug off wordt dit opnieuw uitgeschakeld.

### kalibratie

Voor een correcte werking van de lijnvolger moeten de zes sensoren eerst gekalibreerd worden. Hierbij worden de referentiewaarden van een zwart en wit oppervlak opgeslagen. De kalibratiewaarden worden in het EEPROM-geheugen van de ESP32 bewaard. Hierdoor blijven de waarden beschikbaar nadat de robot opnieuw wordt opgestart.

Kalibratie van zwart:
	- Plaats de robot zo dat alle zes sensoren een zwart oppervlak waarnemen.
	- Stuur het commando calibrate black via Bluetooth.
	- De ESP32 leest de actuele waarden van alle zes sensoren uit.
	- Deze waarden worden opgeslagen als zwartreferenties.

Kalibratie van wit:
	- Plaats de robot zo dat alle zes sensoren een wit oppervlak waarnemen.
	- Stuur het commando calibrate white via Bluetooth.
	- De ESP32 leest de actuele waarden van alle zes sensoren uit.
	- Deze waarden worden opgeslagen als witreferenties.

Na de kalibratie worden de sensorwaarden automatisch omgerekend naar een genormaliseerde schaal van 0 tot 1000. Deze waarden worden gebruikt om de positie van de lijn te bepalen.

### settings
De robot rijdt stabiel met volgende parameters:  

| Parameter | Waarde |
| --------- | ------ |
| Cycle time | 5000 |
| Power | 70 |
| Diff | 0.4 |
| Kp | 0.05 |

### start/stop button
uitleg locatie + werking start/stop button
