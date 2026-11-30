
/*
  H-Bridge Proof of Concept
  ESP32 + 2 DC motoren

  Communicatie via Serial Monitor (115200 baud)

  Commando's:
  A 100   -> Linkermotor vooruit, snelheid 100
  A -100  -> Linkermotor achteruit, snelheid 100
  B 150   -> Rechtermotor vooruit, snelheid 150
  B -150  -> Rechtermotor achteruit, snelheid 150
  STOP A  -> Linkermotor stoppen
  STOP B  -> Rechtermotor stoppen
  STOP    -> Beide motoren stoppen
  STATUS  -> Huidige instellingen tonen
*/

const int PWMA = 5;
const int AIN1 = 18;
const int AIN2 = 19;

const int PWMB = 23;
const int BIN1 = 21;
const int BIN2 = 22;

// Vermogen van beide motoren (-200 tot 200)
int powerLeft = 0;
int powerRight = 0;

String input = "";

void setup()
{
  Serial.begin(115200);

  // Pinnen configureren
  pinMode(PWMA, OUTPUT);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);

  pinMode(PWMB, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);

  // Motoren uitschakelen
  setMotorA(0);
  setMotorB(0);

  Serial.println("================================");
  Serial.println(" H-BRIDGE PROOF OF CONCEPT");
  Serial.println(" ESP32 - Serial Control");
  Serial.println("================================");
  Serial.println("Commando's:");
  Serial.println("A 100   = Linkermotor vooruit");
  Serial.println("A -100  = Linkermotor achteruit");
  Serial.println("B 100   = Rechtermotor vooruit");
  Serial.println("B -100  = Rechtermotor achteruit");
  Serial.println("STOP A  = Linkermotor stoppen");
  Serial.println("STOP B  = Rechtermotor stoppen");
  Serial.println("STOP    = Beide motoren stoppen");
  Serial.println("STATUS  = Status opvragen");
  Serial.println("--------------------------------");
}

void loop()
{
  // Seriele commando's uitlezen
  while (Serial.available())
  {
    char c = Serial.read();

    if (c == '\n' || c == '\r')
    {
      if (input.length() > 0)
      {
        processCommand(input);
        input = "";
      }
    }
    else
    {
      input += c;
    }
  }
}

// Motor A aansturen
void setMotorA(int power)
{
  power = constrain(power, -200, 200);
  powerLeft = power;

  analogWrite(PWMA, abs(power));

  if (power >= 0)
  {
    digitalWrite(AIN1, LOW);
    digitalWrite(AIN2, HIGH);
  }
  else
  {
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, LOW);
  }
}

// Motor B aansturen
void setMotorB(int power)
{
  power = constrain(power, -200, 200);
  powerRight = power;

  analogWrite(PWMB, abs(power));

  if (power >= 0)
  {
    digitalWrite(BIN1, HIGH);
    digitalWrite(BIN2, LOW);
  }
  else
  {
    digitalWrite(BIN1, LOW);
    digitalWrite(BIN2, HIGH);
  }
}

// Commando verwerken
void processCommand(String command)
{
  command.trim();
  command.toUpperCase();

  int value;

  if (command.startsWith("A "))
  {
    value = command.substring(2).toInt();
    setMotorA(value);

    Serial.print("Motor A ingesteld op: ");
    Serial.println(powerLeft);
  }

  else if (command.startsWith("B "))
  {
    value = command.substring(2).toInt();
    setMotorB(value);

    Serial.print("Motor B ingesteld op: ");
    Serial.println(powerRight);
  }

  else if (command == "STOP A")
  {
    setMotorA(0);
    Serial.println("Motor A gestopt");
  }

  else if (command == "STOP B")
  {
    setMotorB(0);
    Serial.println("Motor B gestopt");
  }

  else if (command == "STOP")
  {
    setMotorA(0);
    setMotorB(0);
    Serial.println("Beide motoren gestopt");
  }

  else if (command == "STATUS")
  {
    Serial.print("Motor A: ");
    Serial.println(powerLeft);

    Serial.print("Motor B: ");
    Serial.println(powerRight);
  }

  else
  {
    Serial.println("Onbekend commando!");
  }
}
