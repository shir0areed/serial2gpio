#include <CommandParser.h>

typedef CommandParser<16, 6> MyCommandParser;

MyCommandParser parser;

void cmd_do(MyCommandParser::Argument *args, char *response) {
  auto pin = args[0].asInt64;
  auto value = args[1].asInt64;

  if (pin >= NUM_DIGITAL_PINS)
  {
    strlcpy(response, "invalid pin", MyCommandParser::MAX_RESPONSE_SIZE);
    return;
  }

  pinMode(pin, OUTPUT);
  digitalWrite(pin, value ? HIGH : LOW);

  strlcpy(response, "success", MyCommandParser::MAX_RESPONSE_SIZE);
}

void setup() {
  Serial.begin(9600);
  while (!Serial);

  parser.registerCommand("DO", "ii", &cmd_do);
}

void loop() {
  if (Serial.available()) {
    char line[128];
    size_t lineLength = Serial.readBytesUntil('\n', line, 127);
    line[lineLength] = '\0';

    char response[MyCommandParser::MAX_RESPONSE_SIZE];
    parser.processCommand(line, response);
    Serial.println(response);
  }
}
