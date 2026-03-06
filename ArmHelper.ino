#include <vector>
#include <EEPROM.h>

using namespace std;

// define pins 
#define BoardLedPin 2
#define RunButtonPin 4
#define PulsePin 19
#define RelayPin_1 22
#define RelayPin_2 23

String message = "";
int parameters[8];

void ReadParameters()
{
  for (int i = 0; i < 8; i++)
    parameters[i] = EEPROM.read(i);
}

void WriteParameters()
{
  for (int i = 0; i < 8; i++)
    EEPROM.write(i, parameters[i]);
}

void setup()
{
  pinMode(BoardLedPin, OUTPUT);
  pinMode(RunButtonPin, INPUT);
  pinMode(PulsePin, OUTPUT);
  pinMode(RelayPin_1, OUTPUT);
  pinMode(RelayPin_2, OUTPUT);
  Serial.begin(115200);
  EEPROM.begin(32);
  ReadParameters();
  SendParameters();
}

void loop()
{
  ReceiveProcess();
  WorkProcess();
}

vector<int> AllIndexOf(const char* str, vector<char> chars)
{
  vector<int> indexes;
  for (int i = 0; str[i] != 0; i++)
  {
    for (char c : chars)
    {
      if (str[i] == c)
      {
        indexes.push_back(i);
        break;
      }
    }
  }
  return indexes;
}

vector<String> SplitByIndexes(String str, vector<int> indexes)
{
  vector<String> strings;
  int prev_index = 0;
  for (int i = 0; i < indexes.size(); i++)
  {
    strings.push_back(str.substring(prev_index, indexes[i]));
    prev_index = indexes[i] + 1;
  }
  return strings;
}

void SendParameters()
{
  String params_str = "";
  for (int i = 0; i < 8; i++)
    params_str += String(parameters[i]) + ';';
      Serial.print(params_str);
}

void ReceiveProcess()
{
  while (Serial.available())
  {
    char c = Serial.read();
    if (c == '\n')
    {
      vector<char> chars = { ';' };
      vector<int> indexes = AllIndexOf(message.c_str(), chars);
      vector<String> strings = SplitByIndexes(message, indexes);
      for (int i = 0; i < strings.size(); i++)
        parameters[i] = strings[i].toInt();
      message = "";
      WriteParameters();
      SendParameters();
    }
    else message += c;
  }
}

void FunctionRelay1()
{
  digitalWrite(RelayPin_1, LOW);
}

void FunctionRelay2()
{
  digitalWrite(RelayPin_2, LOW);
}

void FunctionStepper()
{
  for (int i = 0; i < parameters[6]; i++)
  {
    digitalWrite(PulsePin, HIGH);
    delayMicroseconds(50);
    digitalWrite(PulsePin, LOW);
    delayMicroseconds(parameters[7]);
  }
}

void FunctionCaller(int function_index)
{
  switch (function_index)
  {
    case 0: FunctionRelay1(); break;
    case 1: FunctionRelay2(); break;
    case 2: FunctionStepper(); break;
  }
}

void WorkProcess()
{
  if (digitalRead(RunButtonPin))
  {
    digitalWrite(BoardLedPin, HIGH);
    FunctionCaller(parameters[0]);
    delay(parameters[1]);
    FunctionCaller(parameters[2]);
    delay(parameters[3]);
    FunctionCaller(parameters[4]);
    delay(parameters[5]);
    digitalWrite(BoardLedPin, LOW);
  }
}
