
/*
  SENSOR PROOF OF CONCEPT
  ESP32 - 6 analoge sensoren

  Communicatie: USB Serial Monitor
  Baudrate: 115200

  Commando's:
  r = eenmalige meting
  c = continue metingen
  s = stop continue metingen

  Geen calibratie
  Geen normalisatie
  Geen interpolatie
  Geen motorsturing
*/

const int SENSOR_COUNT = 6;

// ADC1 pinnen ESP32
const int sensor[] = {
  33,  // Sensor 1
  32,  // Sensor 2
  35,  // Sensor 3
  34,  // Sensor 4
  39,  // Sensor 5 (VN)
  36   // Sensor 6 (VP)
};

const unsigned long cycleTime = 100;

unsigned long previous = 0;
bool run = true;


// Alle sensoren onafhankelijk uitlezen
void readSensors()
{
  int value[SENSOR_COUNT];
  Serial.print("Waardes: ");

  for (int i = 0; i < SENSOR_COUNT; i++)
  {
    value[i] = analogRead(sensor[i]);
    Serial.print(value[i] );
    Serial.print(" ");
  }
  Serial.println();
}


void setup()
{
  Serial.begin(115200);

  delay(500);

  // ADC-resolutie instellen
  analogReadResolution(12);

  // Maximale gebruikelijke ADC-attenuatie
  for (int i = 0; i < SENSOR_COUNT; i++)
  {
    pinMode(sensor[i], INPUT);
    analogSetPinAttenuation(sensor[i], ADC_11db);
  }

  Serial.println("==============================");
  Serial.println(" SENSOR PROOF OF CONCEPT");
  Serial.println(" ESP32 - 6 ANALOGE SENSOREN");
  Serial.println("==============================");

  Serial.println("ADC resolutie: 12 bit");
  Serial.println("Meetbereik: nominale codes 0-4095");
  Serial.println("------------------------------");

  Serial.println("Commando's:");
  Serial.println("r = een meting");
  Serial.println("c = continu meten");
  Serial.println("s = stoppen");
  Serial.println("------------------------------");
}


void loop()
{
  // Seriële commando's verwerken
  while (Serial.available())
  {
    char command = Serial.read();

    if (command == 'r' || command == 'R')
    {
      readSensors();
    }

    else if (command == 'c' || command == 'C')
    {
      run = true;
      Serial.println("Continue metingen gestart");
    }

    else if (command == 's' || command == 'S')
    {
      run = false;
      Serial.println("Metingen gestopt");
    }
  }

  // Cyclisch uitlezen
  unsigned long current = millis();

  if (run && current - previous >= cycleTime)
  {
    previous = current;

    readSensors();
  }
}
