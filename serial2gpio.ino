#include <CommandParser.h>

typedef CommandParser<> MyCommandParser;

MyCommandParser parser;


void setup() {
  Serial.begin(9600);
  while (!Serial);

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
