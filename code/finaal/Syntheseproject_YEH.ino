#include "SerialCommand.h"
#include "EEPROMAnything.h"
#include "BluetoothSerial.h"

#define SerialPort Serial
#define Baudrate 115200
#define EEPROM_SIZE 512

BluetoothSerial SerialBT;
SerialCommand sCmd(SerialBT);
//SerialCommand sCmd(SerialPort);
bool debug;
bool run;
unsigned long previous, calculationTime;

//ADC1 pinnen op de ESP32 (overeenkomend met 33, 32, 35, 34, VN, VP)
const int sensor[] = {33, 32, 35, 34, 39, 36};

//Pinnen naar H-brug
const int PWMA = 5;
const int AIN1 = 18;
const int AIN2 = 19;

const int PWMB = 23;
const int BIN1 = 21;
const int BIN2 = 22;

struct param_t
{
  unsigned long cycleTime;
  /* andere parameters die in het eeprom geheugen moeten opgeslagen worden voeg je hier toe ... */
  int black[6];
  int white[6];
  int power;
  float diff;
  float kp;
} params;

float debugPosition;
long normalised[6];

void setup()
{
  SerialPort.begin(Baudrate);
  delay(1000);
  EEPROM.begin(EEPROM_SIZE);
  SerialBT.begin("LineFollower");

  sCmd.addCommand("set", onSet);
  sCmd.addCommand("debug", onDebug);
  sCmd.addCommand("calibrate", onCalibrate);
  sCmd.addCommand("run", onRun);
  sCmd.setDefaultHandler(onUnknownCommand);

  EEPROM_readAnything(0, params);
  SerialPort.println("ready");
  SerialBT.println("LineFollower ready");
}

void loop()
{
  sCmd.readSerial();
  unsigned long current = micros();
  if (current - previous >= params.cycleTime)
  {
    previous = current;
    /* code die cyclisch moet uitgevoerd worden programmeer je hier ... */
    if (debug) onDebug();
  
    //Normalisatie
    float position;
    int index = 0;
    int sumNormalised = 0;
    for (int i = 0; i<6; i++)
    {
      analogSetPinAttenuation(sensor[i], ADC_11db); 
      long value = analogRead(sensor[i]);
      normalised[i] = map(value, params.black[i], params.white[i], 0, 1000);
      sumNormalised += normalised[i];  
    }

    float avgNormalised = sumNormalised / 6.0;


    //Positie via interpolatie
    for (int i = 1; i < 6; i++) if (normalised[i] < normalised[index]) index = i;
    //if (avgNormalised > 950) run = false;
    if (index == 0) position = -50;
    else if (index == 5) position = 50;
    else
    {
      long sZero = normalised[index];
      long sMinusOne = normalised[index-1];
      long sPlusOne = normalised[index+1];
      float b = ((float) (sPlusOne - sMinusOne)) / 2;
      float a = sPlusOne - b - sZero;
      position = -b / (2 * a);
      position += index - 2.5;
      position *= 15;  //sensor distance in mm
    }

    //proportioneel regelen
    debugPosition = position;
    float error = -position;
    if (abs(error) < 3.0) error = 0;
    float output = error * params.kp;

    //Vermogen voor wielen berekenen
    output = constrain(output,-510, 510);

    int powerLeft = 0;
    int powerRight = 0;
    if (run) if (output >= 0)
    {
      powerLeft = constrain(params.power - params.diff * output,-200, 200);
      powerRight = constrain(powerLeft + output, -200, 200);
      powerLeft = powerRight - output;
    }
    else
    {
      powerRight = constrain(params.power + params.diff * output,-200, 200);
      powerLeft = constrain(powerRight - output, -200, 200);
      powerRight = powerLeft + output;
    }

    //Motoren aansturen
    // Snelheid instellen via PWM
    analogWrite(PWMA, abs(powerLeft));
    analogWrite(PWMB, abs(powerRight));

    // Drijrichting instellen (vooruit/achteruit op basis van het teken)
    digitalWrite(AIN1, powerLeft >= 0 ? false : true);
    digitalWrite(AIN2, powerLeft >= 0 ? true : false);
    
    digitalWrite(BIN1, powerRight >= 0 ? true : false);
    digitalWrite(BIN2, powerRight >= 0 ? false : true);


  }
  unsigned long difference = micros() - current;
  if (difference > calculationTime) calculationTime = difference;
  
}

void onUnknownCommand(char *command)
{
  SerialPort.print("unknown command: \"");
  SerialPort.print(command);
  SerialPort.println("\"");
}

void onSet()
{
  char* param = sCmd.next();
  char* value = sCmd.next();  

  if (strcmp(param, "debug") == 0)
    {
      if (strcmp(value, "on") == 0) debug = true;
      else if (strcmp(value, "off") == 0) debug = false;
    }
  //cyclustijd instellen
  if (strcmp(param, "cycle") == 0) params.cycleTime = atol(value);
  /* parameters een nieuwe waarde geven via het set commando doe je hier ... */

  //spanning, diff linksrechts en kp instellen
  else if (strcmp(param,"power") == 0) params.power = atol(value);
  else if (strcmp(param,"diff") == 0) params.diff = atof(value);
  else if (strcmp(param,"kp") == 0) params.kp = atof(value);

  EEPROM_writeAnything(0, params);
  EEPROM.commit();
}

void onDebug()
{
  SerialPort.print("cycle time: ");
  SerialPort.println(params.cycleTime);
  SerialBT.print("cycle time: ");
  SerialBT.println(params.cycleTime);

  // Zwart waardes van calib
  SerialPort.print("Black:");
  SerialBT.print("Black:");
  for (int i = 0; i < 6; i++)
  {
    SerialPort.print(params.black[i]);
    SerialPort.print(" ");

    SerialBT.print(params.black[i]);
    SerialBT.print(" ");
  }
  SerialPort.println(" ");
  SerialBT.println(" ");

  // Wit waardes van calib
  SerialPort.print("White:");
  SerialBT.print("White:");
  for (int i = 0; i < 6; i++)
  {
    SerialPort.print(params.white[i]);
    SerialPort.print(" ");

    SerialBT.print(params.white[i]);
    SerialBT.print(" ");
  }
  SerialPort.println(" ");
  SerialBT.println(" ");

  // Genormaliseerde waardes
  SerialPort.print("Normalised values: ");
  SerialBT.print("Normalised values: ");
  for (int i = 0; i < 6; i++)
  {
    SerialPort.print(normalised[i]);
    SerialPort.print(" ");

    SerialBT.print(normalised[i]);
    SerialBT.print(" ");
  }
  SerialPort.println(" ");
  SerialBT.println(" ");

  // Positie
  SerialPort.print("Positie: ");
  SerialPort.println(debugPosition);

  SerialBT.print("Positie: ");
  SerialBT.println(debugPosition);

  // Regelwaardes
  SerialPort.print("Power: ");
  SerialPort.println(params.power);
  SerialBT.print("Power: ");
  SerialBT.println(params.power);

  SerialPort.print("Diff: ");
  SerialPort.println(params.diff);
  SerialBT.print("Diff: ");
  SerialBT.println(params.diff);

  SerialPort.print("kp: ");
  SerialPort.println(params.kp);
  SerialBT.print("kp: ");
  SerialBT.println(params.kp);

  // Calculation time
  SerialPort.print("calculation time: ");
  SerialPort.println(calculationTime);

  SerialBT.print("calculation time: ");
  SerialBT.println(calculationTime);

  calculationTime = 0;

  SerialPort.println("");
  SerialBT.println("");
}

void onCalibrate()
{
  char* param = sCmd.next();

  if (strcmp(param, "black") == 0)
  {
    SerialPort.print("start calibrating black... ");
    for (int i = 0; i < 6; i++) params.black[i]=analogRead(sensor[i]);
    SerialPort.println("done");
  }
  else if (strcmp(param, "white") == 0)
  {
    SerialPort.print("start calibrating white... ");
    for (int i = 0; i < 6; i++) params.white[i]=analogRead(sensor[i]);
    SerialPort.println("done");
  }

  EEPROM_writeAnything(0, params);
  EEPROM.commit();
}

void onRun() 
{
  char* param = sCmd.next();

  if (strcmp(param, "on") == 0)
  {
    SerialPort.print("start following");
    SerialPort.println("");

    pinMode(PWMA, OUTPUT);
    pinMode(AIN1, OUTPUT);
    pinMode(AIN2, OUTPUT);
    
    pinMode(PWMB, OUTPUT);
    pinMode(BIN1, OUTPUT);
    pinMode(BIN2, OUTPUT);
    run = true;
  }
  else if (strcmp(param, "off") == 0)
  {

    analogWrite(PWMA, 0);
    analogWrite(PWMB, 0);
    SerialPort.print("stopped");
    SerialPort.println("");
    run = false;
  }

}

    
  