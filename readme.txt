Pin 0  TFT res
Pin 1  extra
Pin 2  TFT cs
Pin 3  extra
Pin 4  TFT dc
Pin 15 RFID rst
Pin 12 touch
Pin 13 TFT mosi
Pin 14 TFT sck
Pin 5  RFID cs
Pin 16 RX
Pin 17 TX
Pin 18 sck
Pin 19 miso
Pin 21 sda
Pin 22 scl
Pin 23 mosi
Pin 25 extra
Pin 26 sd cs
Pin 27 touch
Pin 32 buzzer
Pin 33 relay out
Pin 34 battery input
Pin 35 main power input

Bluetooth Data Format:
 * The expected data format is a string with fields separated by '/' characters.
 * The different commands and their corresponding syntax are explained below.
 * 
 * Available Commands:
 * 1. wifi - Set up WiFi credentials
 *    Syntax: wifi/{ssid}/{password}/{key}
 *    Example: wifi/my_wifi_network/my_password/1234
 * 
 * 2. adduser - Add a new user
 *    Syntax: adduser/{user_id}/{key}
 *    Example: adduser/1234/5678
 * 
 * 3. time - Set the device's time
 *    Syntax: time/{timestamp}/{key}
 *    Example: time/7.28.2023.15.54.30.PM/1122
 * 
 * 4. removeusers - Remove the user ID file from the SD card
 *    Syntax: removeusers/{key}
 *    Example: removeusers/5678
 * 
 * 5. removenames - Remove the names file from the SD card
 *    Syntax: removenames/{key}
 *    Example: removenames/5678
 * 
 * 6. restart - Restart the ESP32 device
 *    Syntax: restart/{key}
 *    Example: restart/5678
 * 
 * 7. clear - Clear the user ID and names files from the SD card
 *    Syntax: clear/{key}
 *    Example: clear/5678
 * 
 * 8. BCLC - Set the battery check interval
 *    Syntax: BCLC/{interval}/{key}
 *    Example: BCLC/60/5678
 * 
 * 9. BCL - Set the battery check time
 *    Syntax: BCL/{time}/{key}
 *    Example: BCL/10/5678
 * 
 * 10. Wtime - Set the waiting time
 *     Syntax: Wtime/{time}/{key}
 *     Example: Wtime/5/5678
 * 
 * 11. CT - Set the check time interval
 *     Syntax: CT/{interval}/{key}
 *     Example: CT/30/5678
 * 
 * 12. BLS - Set the Bluetooth send time interval
 *     Syntax: BLS/{interval}/{key}
 *     Example: BLS/5/5678
 * 
 * 13. reset - No action
 *     Syntax: reset/{key}
 *     Example: reset/5678

 Bluetooth Commands :
    wifi : Change wifi credentials .                             (Syntex : /wifi/ssid/password/key) 
    adduser : Add a user to device .                             (Syntex : /adduser/name/key) 
    time : Set time of the device .                              (Syntex : /time/month.date.year.hour.minute.second/key) 
    removeusers : Remove all users file frome device .           (Syntex : /removeusers/key)
    removenames : Remove all names file frome device .           (Syntex : /removenames/key)
    restart : Restad the device .                                (Syntex : /restart/key)
    clear : Clears all the files frome device .                  (Syntex : /clear/key)
    BCLC : Set delay to check battery voltage when charging .    (Syntex : /BCLC/value from 1- 10 in minutes/key)
    BCL : Set delay to check battery voltage when not charging . (Syntex : /BCL/value from 1- 10 in seconds/key)
    Wtime : Set period for waiting of user to be added .         (Syntex : /Wtime/value from 1- 10 in seconds/key)
    CT : Set period to refresh time on display .                 (Syntex : /CT/value from 1- 10 in seconds/key)
    BLS : Set delay to send data from device to app .            (Syntex : /BLS/value from 1- 10 in seconds/key)
    reset : Reset the device to default settings .               (Syntex : /reset/key)
    key 1122

