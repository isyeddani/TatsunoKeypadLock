#include <Arduino.h>

#define SIDE_A_COLUMN_PIN 12 // D1 pin (input)
#define SIDE_A_X_ROW_PIN 13  // D1 pin (input)
#define SIDE_A_C_ROW_PIN 14  // D1 pin (input)
#define LED_PIN 3            // D2 pin (output)
// #define OUTPUT_PIN 45        // D2 pin (output)
#define LOCK_UNLOCK_PIN 4

volatile bool isLocked = true;

void fnCheckInput();

uint8_t u8SideAKeypadColumnCount = 0;
uint8_t u8SideAKeypadCRowCount = 0;
uint8_t u8SideAKeypadXRowCount = 0;

bool u8SideAKeypadColumnFlag = 0;
bool u8SideAKeypadCRowFlag = 0;
bool u8SideAKeypadXRowFlag = 0;

uint32_t u8SideAKeypadColumnMillis = 0;
uint32_t u8SideAKeypadCRowMillis = 0;
uint32_t u8SideAKeypadXRowMillis = 0;

#define KEY_PRESS_COMPLETE_TIMEOUT 100

void handleSideAKeypadColumnInterrupt()
{
  // u8SideAKeypadColumnCount++;
  u8SideAKeypadColumnMillis = millis();
  u8SideAKeypadColumnFlag = true;
}

void handleSideAKeypadCRowInterrupt()
{
  // u8SideAKeypadCRowCount++;
  u8SideAKeypadCRowMillis = millis();
  u8SideAKeypadCRowFlag = true;
}

void handleSideAKeypadXRowInterrupt()
{
  u8SideAKeypadXRowMillis = millis();
  u8SideAKeypadXRowFlag = true;
}

void setup()
{
  Serial0.begin(115200);             // Initialize serial communication
  pinMode(SIDE_A_COLUMN_PIN, INPUT); // D4 pin as input
  pinMode(SIDE_A_X_ROW_PIN, INPUT);  // D4 pin as input
  pinMode(SIDE_A_C_ROW_PIN, INPUT);  // D4 pin as input
  pinMode(LOCK_UNLOCK_PIN, INPUT);   // D4 pin as input
  // pinMode(OUTPUT_PIN, OUTPUT);                                                  // D2 pin as output
  pinMode(LED_PIN, OUTPUT);                                                                             // D2 pin as output
  attachInterrupt(digitalPinToInterrupt(SIDE_A_COLUMN_PIN), handleSideAKeypadColumnInterrupt, FALLING); // Trigger on state change
  attachInterrupt(digitalPinToInterrupt(SIDE_A_X_ROW_PIN), handleSideAKeypadCRowInterrupt, CHANGE);     // Trigger on state change
  attachInterrupt(digitalPinToInterrupt(SIDE_A_C_ROW_PIN), handleSideAKeypadXRowInterrupt, CHANGE);     // Trigger on state change
  printf("\nIR LOCK UNLOCK CODE:\n");
  printf("CURRENT STATE UNLOCK!\n");
}

void loop()
{
  // if (isLocked != digitalRead(LOCK_UNLOCK_PIN))
  // {
  //   isLocked = digitalRead(LOCK_UNLOCK_PIN); // Toggle the lock state
  //   printf(isLocked ? "IR LOCKED.\n" : "IR UNLOCKED.\n");
  // }
  if (u8SideAKeypadColumnFlag && u8SideAKeypadCRowFlag)
  {
    // printf("* \n");
    if (((millis() - u8SideAKeypadColumnMillis) > KEY_PRESS_COMPLETE_TIMEOUT))
    {
      printf("C Pressed\n");
      u8SideAKeypadColumnFlag = false;
      u8SideAKeypadCRowFlag = false;
      // printf("Count:%d\n", u8SideAKeypadColumnCount);
      // u8SideAKeypadColumnCount = 0;
    }
  }

  if (u8SideAKeypadColumnFlag && u8SideAKeypadXRowFlag)
  {
    // printf("* \n");
    if (((millis() - u8SideAKeypadColumnMillis) > KEY_PRESS_COMPLETE_TIMEOUT))
    {
      printf("X Pressed\n");
      u8SideAKeypadColumnFlag = false;
      u8SideAKeypadXRowFlag = false;
    }
  }
}
