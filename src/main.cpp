
#include <U8g2lib.h>

#define ENCODER_CLK 6
#define ENCODER_DT 7
#define ENCODER_BTN 8

struct Pin
{
  int number;
  bool state;
};

U8X8_SSD1306_128X64_NONAME_HW_I2C display(U8X8_PIN_NONE, 9, 10);

Pin pins[] = {
    {11, false},
    {12, false},
    {13, false},
    {14, false}};

const int PIN_COUNT = sizeof(pins) / sizeof(pins[0]);

int cursor = 0;
int lastClk = HIGH;
bool menuChanged = false;
bool firstTime = true;

void setup()
{
  Serial.begin(115200);
  pinMode(ENCODER_CLK, INPUT);
  pinMode(ENCODER_DT, INPUT);
  pinMode(ENCODER_BTN, INPUT_PULLUP);

  display.begin();
  display.setPowerSave(0);
  display.setFont(u8x8_font_pxplusibmcgathin_f);
  Serial.println("Rotated counterclockwise ⏪");
}

void showMenu()
{
    for (int i = 0; i < PIN_COUNT; i++)
    {
        // Cursor
        display.setCursor(0, i);
        display.print(i == cursor ? ">" : " ");

        // Menu option
        display.setCursor(3, i);
        display.print("Led ");
        display.print(pins[i].number);
        display.print(": ");
        display.print(pins[i].state ? "ON " : "OFF");
    }
}
void changeOption()
{
  int newClk = digitalRead(ENCODER_CLK);

  if (newClk != lastClk)
  {
    lastClk = newClk;

    if (newClk == LOW)
    {
      int dtValue = digitalRead(ENCODER_DT);

      if (dtValue == HIGH)
        cursor++;
      else
        cursor--;

      if (cursor < 0)
        cursor = PIN_COUNT - 1;

      if (cursor >= PIN_COUNT)
        cursor = 0;
      
      menuChanged = true;
    }
  }
}

void loop()
{
    if(firstTime) {
      showMenu();
      firstTime = !firstTime;
    }
    changeOption();
    if (menuChanged)
    {
        showMenu();
        menuChanged = false;
    }
}