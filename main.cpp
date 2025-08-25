#include <Arduino.h>
#include <vector>
//--------include-------
#include <HardwareSerial.h>
#include <SD.h>
#include <SPI.h>
//------RFID pins--------
#include <MFRC522.h>
#define SDA_PIN 5 // CS
#define RST_PIN 15
//------RTC--------
#include "RTClib.h"
//------EEPROM--------
#include <EEPROM.h>
//------TFT--------
#include <TFT_eSPI.h> // Graphics and font library for ST7735 driver chip
//------------------
#include "img.h"
//-----SD---------
#define SD_CS 26
SPIClass spisd(VSPI);
//-------Battery in pin-------
#define batteryPin 34
//-------WIFI-------
#include <WiFi.h>
#include <HTTPClient.h>
//--------rfid---------
MFRC522 mfrc522(SDA_PIN, RST_PIN);
//------tft
TFT_eSPI tft = TFT_eSPI(); // Invoke library, pins defined in User_Setup.h
//------rtc
RTC_DS1307 rtc;
//------sd file
File file;
//------Bluetooth
HardwareSerial bl(1);
//-------variables-----
int relayPin = 33;      // Relay is connected to pin 33
int main_p = 35;        // Power form adapter is connected to pin 35
int batteryPercent = 0; // Battery percent
int menu_btn_T = T5;    // Touch button pin for menu
int sound_btn_T = T7;   // Touch button pin for sound
//---------------------------
long int prevbl = 0;
long int prev2 = 0;
long int prev3 = 0;
//--------------------------
bool previous_data = false; // True if some data is remaining to upload and false if not
bool user_added = false;    // True if user added and false if not
bool nonet = true;          // True if device internet is not available and false if available
bool charging = false;      // True if battery is charging and false if not
bool sd = false;            // True if sd card is working and false if not
bool mainPower = false;     // True if power is comming from adapter and false if not
bool change = true;         // prevent from changing battery icon automaticaly
bool menu2 = false;         // True if 2nd menu is displaying and false if not
bool bat_s = false;         // play sound if battery percent is less then 15 and mainPower is false
bool first = false;         // prevent from touch button to do anything on startup
bool Smute = false;         // If true then mute the buzzer
bool pre_sd = false;        // Check if sd card was working previously to correctly display the sd icon
//--------------------------
String nameT = "";                           // Store name when card is scaned
String a = "";                               // store bluetooth read data
String tem[5];                               // temporarly store BL data in array form
String tim[8];                               // temporarly store BL data in array form
String wifid[2] = {"testing", "testing123"}; // store wifi ssid and pass for connection
std::vector<String> ids = {};                // store ids form sd card in array
std::vector<String> names = {};              // store names form sd card in vector array
String Months[13] = {"NULL", "Janurary", "Feburary", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
String wifi = ""; // stores ssid of wifi when connected
String pass = ""; // stores password of wifi
String key = "1122";
//------------variables for millis delay---------------
unsigned long previousCheck_battery = 0;
//---------------------------
const int buzz = 32; // Buzzer pin
//-------------
char *s; // Temporary store BL data in array form
char daysOfTheWeek[7][12] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
//---------------------------
TaskHandle_t core0;
//-------------
uint32_t notConnectedCounter = 0; // Counts when wifi not connected
//-------------
float batteryVoltage = 0; // Stores battery volt

//----------------Variables to be modified by BLE---------------
int batteryCheckInterval = 5; // Delay after which battery voltage is checked if charging
int battery_check_time2 = 1;  // Delay after which battery voltage is checked if not charging
int check_time = 1;           // Delay after which time refresh in menu
int bl_send_time = 3;         // Delay after which data is send to mobile app through bluetooth
int Wtime = 5;                // Wait for user to be added otherwise continue
//--------------------------------------------------------------

//this function gets all the user ids from the sd card
void get_users()
{

  int count = 0;

  file = SD.open("/users.txt");

  if (!file)
  {
    return;
  }

  String temp_data = "";

  while (file.available())
  {
    switch (char newvalue = file.read())
    {
    case ',':
      ids.push_back(String(temp_data));
      temp_data = "";
      count++;
      break;
    default:
      temp_data += newvalue;
      break;
    }
  }
  temp_data = "";
  file.close();
}

//plays sound
void sound()
{

  if (!Smute)
  {
    digitalWrite(buzz, HIGH);
    delay(400);
    digitalWrite(buzz, LOW);
  }
}

//play sound when button is pressed
void Tsound()
{

  if (!Smute)
  {
    digitalWrite(buzz, HIGH);
    delay(90);
    digitalWrite(buzz, LOW);
  }
}

//play sound when battery is low
void low_bat_s()
{
  if (!Smute)
  {
    digitalWrite(buzz, HIGH);
    delay(200);
    digitalWrite(buzz, LOW);
    delay(200);
  }
}

//play error sound
void error_sound()
{
  digitalWrite(buzz, HIGH);
  delay(300);
  digitalWrite(buzz, LOW);
  delay(400);
  digitalWrite(buzz, HIGH);
  delay(200);
  digitalWrite(buzz, LOW);
}

//this function get the date from the clock
String get_date(int i)
{

  DateTime now = rtc.now();
  int month = 0;
  month = now.month();
  String months = Months[month];

  String weekday = daysOfTheWeek[now.dayOfTheWeek()];

  int Days = now.day();
  int Years = now.year();
  int Minutes = now.minute();
  int Hours = now.hour();
  int Seconds = now.second();

  if (now.hour() > 12)
  {
    Hours -= 12;
  }
  if (now.hour() == 0)
  {
    Hours = 12;
  }

  // if (min == 0) {
  //   Minutes += 1;
  // }

  String full_date = (String)months + "," + "/" + (String)Days + "/" + (String)Years + "," + (String)Hours + ":" + (String)Minutes + ":" + (String)Seconds + "," + (String)weekday;

  if (i == 1)
  {
    return full_date;
  }
  else if (i == 2)
  {
    return (String)Hours;
  }
  else if (i == 3)
  {
    return (String)Minutes;
  }
  else if (i == 4)
  {
    return (String)Hours + ":" + (String)Minutes + ":" + (String)Seconds;
  }
  else if (i == 5)
  {
    return (String)weekday;
  }
  else if (i == 6)
  {
    return (String)Days;
  }
  else if (i == 7)
  {
    return (String)Years;
  }
  else if (i == 8)
  {
    return (String)Seconds;
  }
  else
  {
    return "";
  }
}

//this function get the ssid and password of wifi from the sd card
void get_wifi()
{
  int array_count = 0;
  int i = 1;

  File wifi = SD.open("/wifi.txt");

  if (!wifi)
  {
    Serial.println("WIFI READ Failed to open file for reading");
    return;
  }
  else
  {
    Serial.println("Wifi read open ok");
  }

  String tem_data;

  while (wifi.available())
  {
    switch (char newvalue = wifi.read())
    {
    case '/':
      wifid[array_count] = tem_data;
      Serial.println(tem_data);
      tem_data = "";
      array_count++;
      break;
    default:
      tem_data += newvalue;
      break;
    }
  }
  wifi.close();
}

//this function gets all the names from the sd card
void get_names()
{
  int count = 0;

  file = SD.open("/names.txt");

  if (!file)
  {
    Serial.println("names Failed to open file for reading");
    return;
  }

  String temp_data;

  while (file.available())
  {
    switch (char newvalue = file.read())
    {
    case ',':
      // names[count] = temp_data;
      names.push_back(temp_data);
      temp_data = "";
      count++;
      break;
    default:
      temp_data += newvalue;
      break;
    }
  }

  file.close();
}

//this function adds new user to the sd card received from bluetooth
void add_user()
{

  user_added = false;
  int i = 0;

  while (!user_added)
  {

    i++;

    if (i >= (Wtime * 10))
    {
      user_added = true;
    }

    tft.setTextSize(1);
    tft.setTextColor(TFT_WHITE);
    tft.setCursor(100, 50);
    tft.print("+");
    //--------RFID------------

    if (!mfrc522.PICC_IsNewCardPresent())
    {

      Serial.println("Waiting for the card to be scanned.");
    }

    if (mfrc522.PICC_ReadCardSerial())
    {
      sound();

      String content = "";
      byte letter;

      for (byte i = 0; i < mfrc522.uid.size; i++)
      {
        content.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? "0" : ""));
        content.concat(String(mfrc522.uid.uidByte[i], HEX));
      }

      File save = SD.open("/users.txt", FILE_APPEND);

      if (save.print(content + ","))
      {

        Serial.println("File written");
      }
      else
      {

        Serial.println("Write failed");
      }

      save.close();

      File s_name = SD.open("/names.txt", FILE_APPEND);

      if (!s_name)
      {
        Serial.println("Name save Write Failed to open file for writing");
        return;
      }

      tem[2].replace(" ", "_");

      if (s_name.print(tem[2] + ","))
      {

        Serial.println("name save File written");
      }
      else
      {

        Serial.println("name save Write failed");
      }

      s_name.close();

      tft.drawRect(98, 48, 10, 10, TFT_BLACK);
      tft.fillRect(98, 48, 10, 10, TFT_BLACK);

      user_added = true;

      get_users();
      names.clear();
      get_names();
    }

    delay(100);
  }
}

//this function is extension for send data 
int http_send(String data1, String data2)
{
  WiFiClient client;
  HTTPClient http;
  http.begin(client, data1, 80, data2);
  int code = http.GET();
  http.end();
  return code;
}

//this function manages all the graphics related functions of the display
void menu()
{
  if ((batteryPercent < 15 || bat_s) && main_p != HIGH)
  {

    bat_s = true;

    if (batteryPercent >= 20)
    {

      bat_s = false;
    }

    low_bat_s();
  }
  if (touchRead(sound_btn_T) <= 50 && first)
  {
    bool prevSmute = Smute;
    Smute = false;
    Tsound();
    Serial.println("T_S_1");
    Smute = prevSmute;
    if (Smute)
    {

      Serial.println("off");
      EEPROM.write(1, 0);
      EEPROM.commit();

      Smute = false;
      delay(400);
    }
    else
    {

      Serial.println("on");

      EEPROM.write(1, 1);
      EEPROM.commit();

      Smute = true;
      delay(400);
    }
  }
  if (Smute)
  {

    tft.pushImage(70, 4, 16, 16, mute, TFT_BLACK);
  }
  else
  {

    tft.drawRect(69, 3, 17, 17, TFT_BLACK);
    tft.fillRect(69, 3, 17, 17, TFT_BLACK);
  }
  if (first == true && touchRead(menu_btn_T) <= 50)
  {

    Tsound();
    Serial.println("T_S_2");
    menu2 = true;
    delay(400);
  }
  if (menu2)
  {

    tft.fillScreen(TFT_BLACK);

    int i = 0;

    while (menu2)
    {

      i += 1;

      // tft.setTextFont(NULL);

      if (wifi == "Connecting")
      {

        tft.pushImage(3, 1, 20, 20, no_wifi, TFT_BLACK);
        tft.setTextColor(TFT_WHITE, TFT_BLACK);
        tft.setCursor(32, 9);
        tft.print("Connecting");
      }
      else if (WiFi.status() == WL_CONNECTED)
      {

        tft.pushImage(3, 1, 20, 20, wifii, TFT_BLACK);
        tft.setTextColor(TFT_WHITE, TFT_BLACK);
        tft.setCursor(32, 9);
        tft.print(wifi);
      }

      if (nonet == false)
      {

        tft.pushImage(5, 26, 16, 16, net, TFT_BLACK);
        tft.setTextColor(TFT_WHITE, TFT_BLACK);
        tft.setCursor(35, 31);
        tft.print("Available");
      }
      else
      {

        tft.pushImage(5, 26, 16, 16, no_net, TFT_BLACK);
        tft.setTextColor(TFT_WHITE, TFT_BLACK);
        tft.setCursor(32, 31);
        tft.print("No internet");
      }

      if (sd == true)
      {

        tft.pushImage(5, 50, 12, 16, sd_c, TFT_BLACK);
        tft.setTextColor(TFT_WHITE, TFT_BLACK);
        tft.setCursor(32, 53);
        tft.print("Working");
      }
      else
      {

        tft.pushImage(5, 50, 21, 16, no_sd, TFT_BLACK);
        tft.setTextColor(TFT_WHITE, TFT_BLACK);
        tft.setCursor(32, 53);
        tft.print("Error");
      }

      if (!charging)
      {

        tft.pushImage(5, 69, 20, 20, batteryi2, TFT_BLACK);
      }
      else
      {

        tft.pushImage(5, 70, 20, 20, batteryc, TFT_BLACK);
      }

      tft.setTextColor(TFT_WHITE, TFT_BLACK);
      tft.setCursor(32, 75);
      tft.print(batteryVoltage);
      tft.setTextColor(TFT_WHITE, TFT_BLACK);
      tft.setCursor(62, 75);
      tft.print("/");
      tft.setTextColor(TFT_WHITE, TFT_BLACK);
      tft.setCursor(72, 75);
      tft.print(batteryPercent);

      tft.pushImage(5, 92, 16, 16, clock_a, TFT_BLACK);
      tft.drawRect(31, 94, 84, 10, TFT_BLACK);
      tft.fillRect(31, 94, 84, 10, TFT_BLACK);
      tft.setTextColor(TFT_WHITE, TFT_BLACK);
      tft.setCursor(32, 95);
      tft.print(get_date(4));

      if (touchRead(menu_btn_T) < 50 or i >= 50)
      {

        Tsound();
        Serial.println("T_S_3");

        tft.fillScreen(TFT_BLACK);

        delay(100);

        change = true;
        menu2 = false;
      }
      delay(100);
    }
  }
  else
  {

    first = true;

    tft.pushImage(34, 34, 60, 60, scanb, TFT_BLACK);

    if (!charging && change == true)
    {

      change = false;

      tft.pushImage(100, 3, 20, 20, batteryi, TFT_BLACK);
    }
    else if (charging && change == true)
    {

      tft.pushImage(100, 3, 20, 20, batteryc, TFT_BLACK);
    }

    // tft.setTextFont(NULL);

    if (wifi == "Connecting")
    {

      tft.pushImage(3, 3, 20, 20, no_wifi, TFT_BLACK);
    }
    else if (WiFi.status() == WL_CONNECTED)
    {

      tft.pushImage(3, 3, 20, 20, wifii, TFT_BLACK);
    }

    if (sd == true)
    {

      tft.pushImage(50, 5, 12, 16, sd_c, TFT_BLACK);
    }
    else
    {

      tft.pushImage(50, 5, 21, 16, no_sd, TFT_BLACK);
    }
    if (pre_sd == true)
    {
      tft.fillRect(50, 5, 21, 16, TFT_BLACK);
      pre_sd = false;
    }

    if (nonet == false)
    {

      tft.pushImage(28, 5, 16, 16, net, TFT_BLACK);
    }
    else
    {

      tft.pushImage(28, 5, 16, 16, no_net, TFT_BLACK);
    }

    if (millis() - prev3 >= (check_time * 1000))
    {

      prev3 = millis();

      tft.setTextSize(1);
      tft.setTextColor(TFT_WHITE, TFT_BLACK);
      tft.setCursor(4, 101);
      tft.print(get_date(5));
      tft.setCursor(58, 101);
      tft.print(get_date(6));
      tft.setCursor(77, 101);
      tft.print(get_date(7));
      tft.drawRect(43, 112, 50, 20, TFT_BLACK);
      tft.fillRect(43, 112, 50, 20, TFT_BLACK);
      tft.setCursor(44, 113);
      tft.setTextColor(TFT_WHITE, TFT_BLACK);
      tft.print(get_date(4));
    }
  }
}

//this function read and manage settings from bluetooth and also send log to the app
void BL()
{

  int i = 1;

  if (bl.available())
  { // Check if data is available on bluetooth

    while (bl.available())
    { // Read data while available on bluetooth

      a = bl.readString();
    }

    char Buf[50];

    a.toCharArray(Buf, 50);

    s = strtok(Buf, "/");

    while (s != NULL)
    {

      tem[i] = s;

      i++;

      s = strtok(NULL, "/");
    }

    for(i = 0;i < sizeof(tem) / sizeof(tem[0]);i++){
      Serial.print(tem[i]);
    }

    if (tem[1] == "wifi" && tem[4] == key)
    { // If Bl reads wifi run wifi function

      SD.remove("/wifi.txt");
      File s_wifi = SD.open("/wifi.txt", FILE_WRITE);

      if (!s_wifi)
      {
        return;
      }

      if (s_wifi.print(tem[2] + "/" + tem[3] + "/"))
      {

        Serial.println("WIFI File written");
        Serial.println(tem[2] + "/" + tem[3]);
      }
      else
      {

        Serial.println("WIFI Write failed");
      }

      s_wifi.close();

      WiFi.disconnect();
      // ESP.restart();
      get_wifi();
    }
    else if (tem[1] == "adduser" && tem[3] == key)
    { // If Bl reads adduser run adduser function

      Serial.println(tem[2]);

      add_user();
    }
    else if (tem[1] == "time" && tem[3] == key)
    { // If Bl reads time run time function

      String b = tem[2];

      Serial.println(tem[2]);

      int i = 1;
      char Buf[50];

      b.toCharArray(Buf, 50);

      s = strtok(Buf, ".");

      while (s != NULL)
      {

        tim[i] = s;

        i++;

        s = strtok(NULL, ".");
      }

      int yer = tim[3].toInt();
      int hour;

      if (tim[7] == "PM")
      {

        hour = tim[4].toInt() + 12;
      }
      else
      {

        hour = tim[4].toInt();
      }
      // Syntex : month/date/year/hour/minute/second
      String test = tim[1] + "/" + tim[2] + "/" + tim[3] + "/" + hour + "/" + tim[5] + "/" + tim[6] + "/" + tim[7];

      Serial.print("R Time : ");
      Serial.println(test);
      Serial.print("R Hour : ");
      Serial.println(hour);
      // January 21, 2014 at 3am you would call:
      // DateTime(2014, 1, 21, 3, 0, 0);
      // sec/min/our
      // rtc.set(tim[6].toInt(), tim[5].toInt(), tim[4].toInt(), tim[2].toInt(), tim[1].toInt(), yer);
      rtc.adjust(DateTime(yer, tim[1].toInt(), tim[2].toInt(), hour, tim[5].toInt(), tim[6].toInt()));
      Serial.println(tim[1].toInt()+tim[2].toInt()+tim[3].toInt()+tim[4].toInt()+tim[5].toInt()+tim[6].toInt());

      Serial.println(get_date(1));

      delay(1000);
      //    rtc.set(0, 0, 8, 30, 7, 2021);//08:00:00 30.7.2021 //sec, min, hour, day, month, year
      // ESP.restart();
    }
    else if (tem[1] == "removeusers" && tem[2] == key)
    { // If Bl reads removeuser remove user id file in sd
      if (SD.exists("/users.txt"))
      {
        Serial.println("/Removing users.txt.");
        SD.remove("/users.txt");
        ESP.restart();
      }
      else
      {

        Serial.println("/users.txt doesn't exist.");
      }
    }
    else if (tem[1] == "removenames" && tem[2] == key)
    { // If Bl reads removename remove names id file in sd
      if (SD.exists("/names.txt"))
      {
        Serial.println("/Removing names.txt.");
        SD.remove("/names.txt");
        ESP.restart();
      }
      else
      {
        Serial.println("/names.txt doesn't exist.");
      }
    }
    else if (tem[1] == "restart" && tem[2] == key)
    { // If Bl reads restart then restart esp32
      ESP.restart();
    }
    else if (tem[1] == "clear" && tem[2] == key)
    {
      if (SD.remove("/names.txt") && SD.remove("/users.txt"))
      {
        Serial.println("Files deleted successfully");
      }
      else
      {
        Serial.println("Error deleting files");
      }
      file = SD.open("/users.txt", FILE_WRITE);
      file.close();
      file = SD.open("/names.txt", FILE_WRITE);
      file.close();
    }
    else if (tem[1] == "BCLC" && tem[3] == key)
    {
      bl.println("Value added");
      batteryCheckInterval = tem[2].toInt();
      EEPROM.write(2, tem[2].toInt());
    }
    else if (tem[1] == "BCL" && tem[3] == key)
    {
      bl.println("Value added");
      battery_check_time2 = tem[2].toInt();
      EEPROM.write(3, tem[2].toInt());
    }
    else if (tem[1] == "Wtime" && tem[3] == key)
    {
      bl.println("Value added");
      Wtime = tem[2].toInt();
      EEPROM.write(4, tem[2].toInt());
    }
    else if (tem[1] == "CT" && tem[3] == key) // Check time interval
    {
      bl.println("Value added");
      check_time = tem[2].toInt();
      EEPROM.write(5, tem[2].toInt());
    }
    else if (tem[1] == "BLS" && tem[3] == key) // Bluetooth send time interval
    {
      bl_send_time = tem[2].toInt();
      EEPROM.write(6, tem[2].toInt());
      bl.println("Value added");
    }
    else if (tem[1] == "reset" && tem[2] == key)
    {
      ;
      ;
    }
    a = "";
  }
  else
  { // If Bl not available send data to app
    // String data = "Battery voltage = " + (String)batteryVoltage + "\n" + "Percentage = " + (String)batteryPercent + "\n" + "Charging = " + (String)charging + "\n" + "No net = " + (String)nonet + "\n" + "Sd card = " + (String)sd + "\n" + "Main Power = " + (String)mainPower + "\n" + "WiFi = " + (String)wifi + "\n" + "Password = " + (String)pass + "\n" + "Previous data = " + (String)previous_data;
    String data =  (String)batteryVoltage + "," + (String)batteryPercent + "," + (String)charging + "," + (String)nonet + "," + (String)sd + "," + (String)mainPower + "," + (String)wifi +  "," + (String)pass +  "," + (String)previous_data;
    if (millis() - prevbl >= (bl_send_time * 1000))
    {
      bl.println(data);
      prevbl = millis();
    }
  }
}

//this function checks if there is data pending to be uploaded, if so, upload the data to server 
void prev_id_up()
{

  int code;

  if (nonet == false and previous_data == true)
  {

    previous_data = false;

    EEPROM.write(0, false);
    EEPROM.commit();

    Serial.println("prev id");

    if (!SD.exists("/later.txt"))
    {

      Serial.println("/later.txt not exists.");
    }

    File save = SD.open("/later.txt");

    if (!save)
    {

      return;
    }

    String temp_data;

    while (save.available())
    {

      switch (char newvalue = save.read())
      {

      case ';':

        Serial.println(temp_data);

        code = http_send("espdatabase4215.000webhostapp.com", temp_data);

        Serial.println(code);

        temp_data = "";

        break;
      default:

        temp_data += newvalue;

        break;
      }
    }

    save.close();

    if (SD.remove("/later.txt"))
    {

      Serial.println("Dir removed");
    }
    else
    {

      Serial.println("Remove failed");
    }
  }
}

//this function is extension for battery function
float mapValue(float value, float inMin, float inMax, float outMin, float outMax)
{

  return (value - inMin) * (outMax - outMin) / (inMax - inMin) + outMin;
}

//this function is extension for battery function and read battery voltage
float readBatteryVoltage()
{

  float averageVoltage = 0;
  int numReadings = 500;

  float correctionFactor = 2.431728;

  for (int i = 0; i < numReadings; i++)
  {

    float rawReading = analogRead(batteryPin);
    float correctedReading = mapValue(rawReading, 2000, 2501, 1.75, 2.16);

    averageVoltage += correctedReading;
  }

  return averageVoltage / numReadings * correctionFactor;
}

//this function is extension for battery function and calculate battery volt in percents
int calculateBatteryPercent(float voltage)
{

  float maxVoltage = 4.2;
  float minVoltage = 3.5;
  float deltaVoltage = voltage - minVoltage;
  float totalVoltageRange = maxVoltage - minVoltage;

  return int(deltaVoltage / totalVoltageRange * 100);
}

//this function is extension for battery function
void checkBattery()
{

  if (millis() - previousCheck_battery >= (batteryCheckInterval * 60000))
  {

    digitalWrite(relayPin, LOW);

    previousCheck_battery = millis();

    batteryVoltage = readBatteryVoltage();

    bl.println(batteryVoltage);

    batteryPercent = calculateBatteryPercent(batteryVoltage);
  }
}

//this function monitor battery and charging
void battery()
{

  if (digitalRead(main_p) == HIGH)
  {

    mainPower = true;
  }
  else if (digitalRead(main_p) == LOW)
  {

    mainPower = false;
  }

  //----------------------------

  if (mainPower == true && charging == true)
  {

    checkBattery();
  }
  else
  {

    if (millis() - prev2 >= (battery_check_time2 * 1000))
    {

      prev2 = millis();

      batteryVoltage = readBatteryVoltage();
      batteryPercent = calculateBatteryPercent(batteryVoltage);
    }
  }
  if (batteryVoltage < 4.1 && mainPower == true)
  {

    charging = true;
    change == true;
  }
  else if (batteryVoltage >= 4.19)
  {

    charging = false;
    change == false;
  }

  if (mainPower == true && charging == true)
  {

    digitalWrite(relayPin, HIGH);
  }
  else
  {

    digitalWrite(relayPin, LOW);
  }
}

//this function sends the data to the server when the card is scaned
void send_data(String Status, String Student_id, String full_date)
{

  String host = "espdatabase4215.000webhostapp.com";
  int httpPort = 80;
  String url1 = "/get_from_esp.php?id=";
  String url2 = "&status=";
  String url3 = "&time=";
  //"janurary,/1/2021,9:30"
  String url = url1 + (String)Student_id + url2 + (String)Status + url3 + full_date;

  int code = http_send(host, url);

  Serial.print("Send code=>");
  Serial.println(code);

  String Fulldata = host + url;

  if (code != 200)
  {
    EEPROM.write(0, true);
    EEPROM.commit();
    previous_data = true;
    File save = SD.open("/later.txt", FILE_APPEND);

    if (save.print(url + ";"))
    {
      Serial.println("File written");
    }
    else
    {
      Serial.println("Write failed");
    }

    save.close();
  }
}

//this function gives the id of the card when scaned
void get_id()
{

  int temp;

  String content = "";
  byte letter;

  for (byte i = 0; i < mfrc522.uid.size; i++)
  {
    content.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? "0" : ""));
    content.concat(String(mfrc522.uid.uidByte[i], HEX));
  }

  for (int i = 0; i < ids.size(); i++)
  {
    if (content == ids.at(i))
    {
      temp = i;
    }
  }

  int ID = temp + 1;
  String T_date = get_date(1);

  if (content == ids.at(temp))
  {
  
    nameT = names[ID - 1];
    names[ID - 1].replace("_", " ");
    tft.drawRect(20, 34, 87, 59, TFT_BLACK);
    tft.fillRect(20, 34, 87, 59, TFT_BLACK);
    tft.drawRoundRect(21, 35, 86, 55, 7, TFT_WHITE);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setCursor(35, 55);
    tft.print(nameT);
    sound();
    send_data("Present", (String)ID, T_date);
    delay(1500);
    tft.drawRect(20, 34, 87, 59, TFT_BLACK);
    tft.fillRect(20, 34, 87, 59, TFT_BLACK);
  }
  else
  {
    tft.drawRect(17, 34, 95, 59, TFT_BLACK);
    tft.fillRect(17, 34, 95, 59, TFT_BLACK);
    tft.drawRoundRect(17, 35, 95, 55, 7, TFT_WHITE);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setCursor(21, 47);
    tft.print("Card not found!");
    tft.setCursor(21, 62);
    tft.print("Please contact");
    tft.setCursor(21, 77);
    tft.print("support");
    delay(1500);
    tft.drawRect(17, 34, 95, 59, TFT_BLACK);
    tft.fillRect(17, 34, 95, 59, TFT_BLACK);
  }
}

//this function runs on core 2 and connect to wifi if not connected
void conn_wifi(void *pvParameters)
{
  for (;;)
  {
    try
    {
      // WiFi check code
      if (WiFi.status() == WL_CONNECTED)
      {
        wifi = WiFi.SSID();
        vTaskDelay(1500 / portTICK_PERIOD_MS);
        continue;
      }
      else
      {
        WiFi.begin(wifid[0].c_str(), wifid[1].c_str());
        // Serial.println(wifid[0].c_str());
        // Serial.println(wifid[1].c_str());

        pass = (String)wifid[1];
        wifi = "Connecting";
      }
    }
    catch (const std::exception &e)
    {
      // Log the error
      Serial.printf("Error in conn_wifi: %s\n", e.what());
    }
    // Use vTaskDelay instead of yield
    vTaskDelay(2000 / portTICK_PERIOD_MS);
  }
}

//this function runs on core 2 and checks for internet
void Core0f(void *pvParameters)
{
  for (;;)
  {
    try
    {

      int code = http_send("www.fast.com", "/");

      if (code != 301)
      {

        nonet = true;
      }
      else
      {

        nonet = false;
      }
    }
    catch (const std::exception &e)
    {
      // Log the error
      Serial.printf("Error in Core0f: %s\n", e.what());
    }
    // Use vTaskDelay instead of yield
    vTaskDelay(2000 / portTICK_PERIOD_MS);
  }
}

//this function checks for sd card in every loop
void check_sd()
{
  try
  {
    if (SD.exists("/wifi.txt"))
    {
      if (sd == false)
      {
        pre_sd = true;
      }

      sd = true;
    }
    else
    {
      sd = false;
    }
  }
  catch (const std::exception &e)
  {
    Serial.printf("Error in Core0f: %s\n", e.what());
    sd = false;
  }
}

void setup()
{
  //--------initlization---------
  pinMode(buzz, OUTPUT);     // set buzzer to output
  pinMode(main_p, INPUT);    // set mainpower to input
  pinMode(relayPin, OUTPUT); // set relaypin to output

  Serial.begin(9600); // Start serial

  bl.begin(9600, SERIAL_8N1, 16, 17); // Start bluetooth

  EEPROM.begin(7); // Start EEPROME

  rtc.begin(); // Start Clock

  SPI.begin();

  mfrc522.PCD_Init(); // Start MFRC522

  tft.init(); // Start LCD

  sound();  // Play welcome sound

  // Check if sd card is available
  if (!SD.begin(SD_CS))
  {
    sd = false; // Set sd to false if sd card is not available
    Serial.println("Card Mount Failed");
    // tft.fillScreen(TFT_BLACK);
    // tft.setTextSize(1);
    // tft.setCursor(14, 20);
    // tft.println("No SD card found");
    delay(500);
  }else{
    sd = true; // Set sd to true if sd card is available
  }

  previous_data = EEPROM.read(0); // Get last previous_data state before restart

  Smute = EEPROM.read(1); // Get last Smute state before restart

  batteryCheckInterval = EEPROM.read(2); // Get last batteryCheckInterval value before restart

  battery_check_time2 = EEPROM.read(3); // Get last battery_check_time2 value before restart

  Wtime = EEPROM.read(4); // Get last Wtime value before restart

  check_time = EEPROM.read(5); // Get last check_time value before restart

  bl_send_time = EEPROM.read(6); // Get last bl_send_time value before restart

  //--------------------

  get_users(); // Get users from sd card

  //--------------------

  get_names(); // Get names from sd card

  //--------------------

  get_wifi(); // Get wifi details from sd card

  //Below code is to show this text "STARTING" on the start and is personal choice. You can uncomment it if you like
  
  //---------Welcome-------------
  // tft.setTextWrap(true);
  // tft.fillScreen(TFT_BLACK);
  // tft.setCursor(21, 65, 2);
  // tft.setFreeFont(&FreeMonoBold9pt7b);
  // tft.setfFont(&FreeMonoBold9pt7b);
  // tft.println("STARTING");

  //-----------------------------------------------------------------------------------------------------------------

  tft.fillScreen(TFT_BLACK); // Clear whole screen

  // Create task on core 0
  xTaskCreatePinnedToCore(
      Core0f,
      "core0",
      8192,
      NULL,
      8,
      NULL,
      0);
  // Reduce priority of "conn_wifi" task to 5
  xTaskCreatePinnedToCore(
      conn_wifi,
      "conn_wifi",
      5000,
      NULL,
      5,
      NULL,
      0);

  delay(500); // Wait for half sec to make sure that core 0 starts without error
}

void loop()
{
  //--------functions-----------
  menu();
  check_sd();
  BL();
  prev_id_up();
  battery();
  // If battery is not charging, fill battery icon according to battery percentage
  if (!charging)
  {

    int Blen = map(batteryPercent, 0, 100, 0, 14);

    tft.drawRect(102, 8, Blen, 9, TFT_WHITE);
    tft.fillRect(102, 8, Blen, 9, TFT_WHITE);
  }
  delay(10); // wait for 10 milliseconds

  //--------Check if card is scanned------------
  if (!mfrc522.PICC_IsNewCardPresent())
  {
    Serial.print("");
  }
  if (mfrc522.PICC_ReadCardSerial())
  {
    // If card is scaned get card id
    Serial.println("Card");
    if (nonet != true || sd != false)
    {
      get_id();
    }
    else
    {
  
      tft.fillRect(0, 34, 128, 128, TFT_BLACK);
      tft.drawRoundRect(3, 35, 123, 90, 7, TFT_WHITE);
      tft.setTextColor(TFT_RED, TFT_BLACK);
      tft.setCursor(5, 45);
      tft.print("There is no sd or");
      tft.setCursor(5, 58);
      tft.print("internet available!");
      tft.setCursor(5, 71);
      tft.print("One of them is");
      tft.setCursor(5, 84);
      tft.print("necessary for proper");
      tft.setCursor(5, 97);
      tft.print("functioning. Please");
      tft.setCursor(8, 110);
      tft.print("contact SUPPORT.");
      error_sound();
      delay(7000);
      tft.drawRect(0, 34, 128, 128, TFT_BLACK);
      tft.fillRect(0, 34, 128, 128, TFT_BLACK);
    }
  }
  else
  {
    // Serial.println("Waiting for the card t be scanned.");
  }
}