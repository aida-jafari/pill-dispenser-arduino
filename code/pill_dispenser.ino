#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <RTClib.h>

// Pin definitions
#define P1 2
#define P2 3
#define P3 4
#define P4 5
#define LED 6
#define buzzer 7

// LCD setup (20x4 I2C)
LiquidCrystal_I2C lcd(0x27, 20, 4);
RTC_DS3231 RTC;

// Variables
int menu = 0;
int alarmHours = 8;
int alarmMinutes = 0;
int setHour = 0;
int setMinute = 0;
int setYear = 2024;
int setMonth = 1;
int setDay = 1;

void setup()
{
    lcd.begin(20, 4);
    lcd.backlight();
    lcd.clear();

    pinMode(P1, INPUT_PULLUP);
    pinMode(P2, INPUT_PULLUP);
    pinMode(P3, INPUT_PULLUP);
    pinMode(P4, INPUT_PULLUP);
    pinMode(LED, OUTPUT);
    pinMode(buzzer, OUTPUT);
    printAlloff();
    Serial.begin(9600);
    Wire.begin();
    RTC.begin();

    if (!RTC.isrunning()) {
        Serial.println("RTC is NOT running!");
        RTC.adjust(DateTime(__DATE__, __TIME__));
    }

    menu = 0;
}

void loop()
{
    // check if you press the SET button and increase the menu index
    if(digitalRead(P1) == LOW)
    {
        menu = menu + 1;
        delay(300); // debounce
    }
    
    if((digitalRead(P2) == LOW) && (digitalRead(P3) == LOW))
    {
        DisplaySetHourAll();
        DisplaySetMinuteAll();
        lcd.clear();
        lcd.setCursor(5,0);
        lcd.print("ALARM");
        lcd.setCursor(5,1);
        lcd.print(alarmHours, DEC);
        lcd.print(":");
        lcd.print(alarmMinutes, DEC);
        delay(1000);
        lcd.clear();
    }

    // in which subroutine should we go?
    if (menu == 0)
    {
        DisplayDateTime();
        Alarm();
    }
    if (menu == 1)
    {
        DisplayHour();
    }
    if (menu == 2)
    {
        DisplayMinute();
    }
    if (menu == 3)
    {
        DisplayYear();
    }
    if (menu == 4)
    {
        DisplayMonth();
    }
    if (menu == 5)
    {
        DisplayDay();
    }
    if (menu == 6)
    {
        StoreAgg();
        delay(500);
        menu = 0;
    }
}

// ========== SUPPORTING FUNCTIONS ==========

void printAlloff()
{
    lcd.setCursor(0,0);
    lcd.print("System Ready     ");
    lcd.setCursor(0,1);
    lcd.print("Pill Dispenser   ");
    delay(2000);
    lcd.clear();
}

void DisplayDateTime()
{
    DateTime now = RTC.now();
    lcd.setCursor(0,0);
    lcd.print(now.year(), DEC);
    lcd.print("/");
    lcd.print(now.month(), DEC);
    lcd.print("/");
    lcd.print(now.day(), DEC);
    
    lcd.setCursor(0,1);
    lcd.print(now.hour(), DEC);
    lcd.print(":");
    lcd.print(now.minute(), DEC);
    lcd.print(":");
    lcd.print(now.second(), DEC);
}

void Alarm()
{
    DateTime now = RTC.now();
    if(now.hour() == alarmHours && now.minute() == alarmMinutes && now.second() < 10)
    {
        digitalWrite(LED, HIGH);
        tone(buzzer, 1000);
        delay(5000);
        digitalWrite(LED, LOW);
        noTone(buzzer);
        
        // Dispense pill (servo motor logic)
        // servo.write(90);
        // delay(1000);
        // servo.write(0);
    }
}

void DisplayHour()
{
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Set Hour: ");
    lcd.print(setHour);
    
    if(digitalRead(P2) == LOW)
    {
        setHour = (setHour + 1) % 24;
        delay(200);
    }
    if(digitalRead(P4) == LOW)
    {
        menu = 0;
        delay(300);
    }
}

void DisplayMinute()
{
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Set Minute: ");
    lcd.print(setMinute);
    
    if(digitalRead(P2) == LOW)
    {
        setMinute = (setMinute + 1) % 60;
        delay(200);
    }
    if(digitalRead(P4) == LOW)
    {
        menu = 0;
        delay(300);
    }
}

void DisplayYear()
{
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Set Year: ");
    lcd.print(setYear);
    
    if(digitalRead(P2) == LOW)
    {
        setYear++;
        delay(200);
    }
    if(digitalRead(P4) == LOW)
    {
        menu = 0;
        delay(300);
    }
}

void DisplayMonth()
{
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Set Month: ");
    lcd.print(setMonth);
    
    if(digitalRead(P2) == LOW)
    {
        setMonth = (setMonth % 12) + 1;
        delay(200);
    }
    if(digitalRead(P4) == LOW)
    {
        menu = 0;
        delay(300);
    }
}

void DisplayDay()
{
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Set Day: ");
    lcd.print(setDay);
    
    if(digitalRead(P2) == LOW)
    {
        setDay = (setDay % 31) + 1;
        delay(200);
    }
    if(digitalRead(P4) == LOW)
    {
        menu = 0;
        delay(300);
    }
}

void DisplaySetHourAll()
{
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Set Alarm Hour: ");
    lcd.print(alarmHours);
    
    if(digitalRead(P2) == LOW)
    {
        alarmHours = (alarmHours + 1) % 24;
        delay(200);
    }
}

void DisplaySetMinuteAll()
{
    lcd.setCursor(0,1);
    lcd.print("Set Alarm Min: ");
    lcd.print(alarmMinutes);
    
    if(digitalRead(P3) == LOW)
    {
        alarmMinutes = (alarmMinutes + 1) % 60;
        delay(200);
    }
}

void StoreAgg()
{
    lcd.clear();
    lcd.setCursor(2,1);
    lcd.print("Settings Saved!");
    
    // Actually save to RTC if needed
    RTC.adjust(DateTime(setYear, setMonth, setDay, setHour, setMinute, 0));
    
    delay(1500);
}