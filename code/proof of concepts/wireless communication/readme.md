# draadloze communicatie proof of concept
minimale hard- en software waarmee aangetoond wordt dat duplex kan gecommuniceerd worden tussen de microcontroller en een smartphone, gebruik makend van [programma] (in te vullen)
<br />


### configuratie

Smartphone: Download Serial Bluetooth Terminal uit de Playstore en geef het toegang tot Bluetooth
De ESP32 wordt via Bluetooth herkenbaar gemaakt onder de naam: LineFollower

### opmerkingen

- De communicatie verloopt via Bluetooth Classic SPP.
- De smartphone en ESP32 kunnen onafhankelijk van elkaar berichten versturen.
- De ESP32 kan automatisch berichten versturen zonder dat de smartphone eerst een commando geeft.
- De communicatie gebruikt tekstberichten die afgesloten worden met een nieuwe regel.
- De USB-seriële verbinding op 115200 baud dient uitsluitend voor debugging via de Arduino IDE.
- De Bluetoothverbinding vereist geen bijkomende bedrading tussen de smartphone en de ESP32.
- De bibliotheken SerialCommand.h en EEPROMAnything.h zijn voor deze minimale proof of concept niet nodig.
- De sensoruitlezing, motorsturing en regelsoftware zijn bewust weggelaten.

### gebruiksaanwijzing

1. ESP32 programmeren
	- Open Arduino IDE.
	- Selecteer het juiste ESP32-board.
	- Selecteer de juiste COM-poort.
	- Upload de bovenstaande code naar de ESP32.

2. Smartphone verbinden
	- Activeer Bluetooth op de smartphone.
	- Open de Bluetooth-instellingen.
	- Zoek naar het apparaat LineFollower.
	- Koppel de smartphone aan de ESP32.
	- Open de applicatie Serial Bluetooth Terminal.
	- Selecteer het gekoppelde apparaat en maak verbinding.

3. Communicatie testen
	- Verstuur onderstaande commando's vanuit de smartphone:
	- Commando smartphone → ESP32		Verwacht antwoord ESP32 → smartphone
		PING	PONG - ESP32 heeft je bericht ontvangen
		STATUS		ESP32 ONLINE
		ECHO Hallo		ECHO: Hallo
		TEST		Ontvangen: TEST
De ESP32 verstuurt bovendien automatisch iedere drie seconden een statusbericht met de verstreken inschakeltijd.
