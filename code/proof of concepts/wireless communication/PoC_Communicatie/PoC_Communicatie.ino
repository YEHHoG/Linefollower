#include "BluetoothSerial.h"

#define Baudrate 115200

BluetoothSerial SerialBT;

const char* deviceName = "LineFollower";

String input = "";

unsigned long previous = 0;
const unsigned long cycleTime = 3000;

bool connected = false;


// Bericht naar smartphone verzenden
void sendMessage(String message)
{
  Serial.println("ESP32 -> Smartphone: " + message);

  if (SerialBT.connected())
  {
    SerialBT.println(message);
  }
}


// Inkomende commando's verwerken
void processCommand(String command)
{
  command.trim();

  Serial.println("Smartphone -> ESP32: " + command);

  String upperCommand = command;
  upperCommand.toUpperCase();

  if (upperCommand == "PING")
  {
    sendMessage("PONG - ESP32 heeft je bericht ontvangen");
  }

  else if (upperCommand == "STATUS")
  {
    sendMessage("ESP32 ONLINE");
    sendMessage("Uptime: " + String(millis()) + " ms");
  }

  else if (upperCommand.startsWith("ECHO "))
  {
    sendMessage("ECHO: " + command.substring(5));
  }

  else
  {
    sendMessage("Ontvangen: " + command);
  }
}


void setup()
{
  Serial.begin(Baudrate);

  Serial.println("Bluetooth PoC starten...");

  SerialBT.begin(deviceName);

  Serial.println("Bluetooth gestart");
  Serial.println("Apparaatnaam: LineFollower");
}


void loop()
{
  // Controleren of smartphone verbonden is
  bool currentConnection = SerialBT.connected();

  if (currentConnection && !connected)
  {
    connected = true;

    sendMessage("Bluetoothverbinding actief");
    sendMessage("Klaar om commando's te ontvangen");
  }

  else if (!currentConnection && connected)
  {
    connected = false;
    Serial.println("Bluetoothverbinding verbroken");
  }


  // Berichten van smartphone ontvangen
  while (SerialBT.available())
  {
    char c = SerialBT.read();

    if (c == '\n' || c == '\r')
    {
      if (input.length() > 0)
      {
        processCommand(input);
        input = "";
      }
    }

    else if (input.length() < 100)
    {
      input += c;
    }

    else
    {
      input = "";
      sendMessage("FOUT: bericht te lang");
    }
  }


  // Automatisch statusbericht naar smartphone
  unsigned long current = millis();

  if (connected && current - previous >= cycleTime)
  {
    previous = current;

    sendMessage(
      "ESP32 status - uptime: " + String(current) + " ms"
    );
  }
}