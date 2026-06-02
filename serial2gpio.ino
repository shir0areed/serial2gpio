#include <CommandParser.h>
#include <TM1637Display.h>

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

uint8_t encodeDigit(uint8_t digit)
{ // TM1637Display::encodeDigit is not static on ver. 1.2.0
  return static_cast<TM1637Display*>(nullptr)->encodeDigit(digit);
}

void fillClockSegments(uint8_t* data, int hours, int minutes, bool colon) {
  // 1. Process hours digits (upper 2 digits)
  data[0] = (hours < 10) ? 0x00 : encodeDigit(hours / 10);
  data[1] = encodeDigit(hours % 10);

  // 2. Process minutes digits (lower 2 digits)
  data[2] = encodeDigit(minutes / 10);
  data[3] = encodeDigit(minutes % 10);

  // 3. Process the colon
  data[1] |= colon ? 0x80 : 0;
}

void cmd_tm1637_time(MyCommandParser::Argument *args, char *response) {
  auto clk = args[0].asInt64;
  auto dio = args[1].asInt64;
  auto hh = args[2].asInt64;
  auto mm = args[3].asInt64;
  auto ss = args[4].asInt64;
  auto brightness = args[5].asInt64;

  if (clk >= NUM_DIGITAL_PINS || dio >= NUM_DIGITAL_PINS)
  {
    strlcpy(response, "invalid pin", MyCommandParser::MAX_RESPONSE_SIZE);
    return;
  }

  if (hh <= -1 || hh >= 100 || mm <= -1 || mm >= 100)
  {
    strlcpy(response, "invalid number", MyCommandParser::MAX_RESPONSE_SIZE);
    return;
  }

  if (brightness <= -1 || brightness >= 8)
  {
    strlcpy(response, "invalid brightness", MyCommandParser::MAX_RESPONSE_SIZE);
    return;
  }

  TM1637Display display(clk, dio);
  display.setBrightness(brightness);
  auto colon = (ss + 1) % 2;
  uint8_t segments[4];
  fillClockSegments(segments, hh, mm, colon);
  display.setSegments(segments);

  strlcpy(response, "success", MyCommandParser::MAX_RESPONSE_SIZE);
}

void setup() {
  Serial.begin(9600);
  while (!Serial);

  parser.registerCommand("DO", "ii", &cmd_do);
  parser.registerCommand("TIME", "iiiiii", &cmd_tm1637_time);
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
