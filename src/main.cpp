#include <Arduino.h>

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h> 
#include <ChronosESP32.h>


#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_RESET -1

#define OLED_SDA_PIN 21
#define OLED_SCL_PIN 22

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

ChronosESP32 watch("ESP BLE"); // set the bluetooth name

bool change = false;
uint32_t nav_crc = 0xFFFFFFFF;

Navigation currentNavData;
bool isNavigationActive = false;


void connectionCallback(bool state){
    Serial.print("Connection state: ");
    Serial.println(state ? "Connected" : "Disconnected");

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0,0);
    display.print("Status: ");
    display.println(state ? "Connected" : "Disconnected");
    display.display();
}


void ringerCallback(String caller, bool state){

    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    if(state){
        // Incoming call screen
        display.setCursor(20, 0);
        display.println("INCOMING CALL");

        display.drawLine(0, 12, 128, 12, SSD1306_WHITE);

        display.setTextSize(2);

        display.setCursor(0, 25);

        // Limit long names
        if(caller.length() > 10){
            display.println(caller.substring(0, 10));
        }
        else{
            display.println(caller);
        }

        display.setTextSize(1);

        display.setCursor(35, 55);
        display.println("RINGING...");
    }
    else{
        // Call ended screen
        display.setTextSize(2);

        display.setCursor(10, 20);
        display.println("CALL");

        display.setCursor(10, 42);
        display.println("ENDED");
    }

    display.display();
}



void notificationCallback(Notification notification){
    Serial.print("Notification received at ");
    Serial.println(notification.time);
    Serial.print("From: ");
    Serial.print(notification.app);
    Serial.print("\tIcon: ");
    Serial.println(notification.icon);
    Serial.println(notification.title);
    Serial.println(notification.message);

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0,0);
    display.println("NEW NOTIF:");
    display.println("-----------");
    display.print(notification.app);
    display.print(": ");

    if (notification.title.length() > 20) {
        display.println(notification.title.substring(0, 17) + "...");
    } else {
        display.println(notification.title);
    }
    if (notification.message.length() > 40) {
        display.println(notification.message.substring(0, 37) + "...");
    } else {
        display.println(notification.message);
    }
    display.display();
}


void updateNavigationDisplay() {
    if (!isNavigationActive) {
        display.clearDisplay();
        display.setTextSize(1);
        display.setTextColor(SSD1306_WHITE);
        display.setCursor(0,0);
        display.println("Navigation Inactive");
        display.display();
        return;
    }


    display.clearDisplay();

    if (nav_crc != 0xFFFFFFFF) {
        display.drawBitmap(0, 0, currentNavData.icon, 48, 48, SSD1306_WHITE);
    } else {
        display.fillRect(0, 0, 48, 48, SSD1306_BLACK);
    }



    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    int text_start_x = 55;
    int line_height = 16;

    // distance
    display.setCursor(text_start_x, 0 * line_height);
    display.print("Dist: ");
    display.println(currentNavData.distance);

    // direction
    display.setCursor(text_start_x, 1 * line_height);
    display.println(currentNavData.directions);

    // ETA
    display.setCursor(text_start_x, 2 * line_height);
    display.print("ETA:");

    // Remove duplicate ETA text
    String etaText = currentNavData.eta;
    etaText.replace(" ETA", "");
    display.println(etaText);


    display.display();
}

void configCallback(Config config, uint32_t a, uint32_t b){
    switch (config){
    case CF_NAV_DATA:
        Serial.print("Navigation state: ");
        Serial.println(a ? "Active" : "Inactive");
        isNavigationActive = a;

        if (isNavigationActive){
            currentNavData = watch.getNavigation();
            Serial.println(currentNavData.directions);
            Serial.println(currentNavData.eta);
            Serial.println(currentNavData.duration);
            Serial.println(currentNavData.distance);
            Serial.println(currentNavData.title);
            Serial.println(currentNavData.speed);

            change = true;
        } else {
            change = true;
        }
        break;

    case CF_NAV_ICON:
        Serial.print("Navigation Icon data, position: ");
        Serial.println(a);
        Serial.print("Icon CRC: ");
        Serial.printf("0x%04X\n", b);
        if (a == 2){
            Navigation tempNav = watch.getNavigation();
            if (nav_crc != tempNav.iconCRC){
                nav_crc = tempNav.iconCRC;
                currentNavData = tempNav;
                change = true;
            }
        }
        break;
    }
}

void setup(){
    Serial.begin(115200);

    Wire.begin();
    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println(F("SSD1306 allocation failed (0x3C)"));
        if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3D)) {
            Serial.println(F("SSD1306 allocation failed (0x3D)"));
            for(;;);
        }
        else{
            Serial.println(F("SSD1306 initialized (0x3D)"));
        }
    }
    else{
        Serial.println(F("SSD1306 initialized (0x3C)"));
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0,0);
    display.println("Chronos Ready!");
    display.display();
    delay(2000);

    // set the callbacks before calling begin funtion
    watch.setConnectionCallback(connectionCallback);
    watch.setNotificationCallback(notificationCallback);
    watch.setConfigurationCallback(configCallback);
    watch.setRingerCallback(ringerCallback);

    watch.begin(); // initializes the BLE
    Serial.println(watch.getAddress()); // mac address, call after begin()

    watch.setBattery(100); // set the battery level, will be synced to the app
}

void loop(){
    // uint8_t battery = watch.getPhoneBattery();
    // Serial.println(battery);
    watch.loop(); // handles internal routine functions

    if (change) {
        updateNavigationDisplay();
        change = false;
    }

}