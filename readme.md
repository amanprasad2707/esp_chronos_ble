# ESP32 Smart Notification & Navigation Display 🚀

A smart OLED display using ESP32 + 128x64 OLED that can show:

- 📩 Phone Notifications
- 📞 Incoming Calls
- 📍 Google Maps Navigation
- ⏱ Distance & ETA Updates

using BLE and the Chronos mobile app.

---

# Hardware Used

- ESP32
- 128x64 OLED Display
- Smartphone

---

# Features

✅ WhatsApp Notifications  
✅ Instagram Notifications  
✅ SMS Alerts  
✅ Incoming Call Display  
✅ Call Ended Status  
✅ Live Navigation Directions  
✅ Distance & ETA Display  

---

# Setup Guide

## 1. Install Chronos App

Install and open the Chronos mobile app on your phone.

---

## 2. Enable Notifications

Go to the **Notifications** tab in Chronos.

Select and enable the apps whose notifications you want to receive:
- WhatsApp
- Instagram
- SMS
- Google Maps (important for navigation data)

Then click the **Notification Access** button and allow notification access permission.

---

## 3. Enable Navigation Support

For Google Maps navigation:

- Click the **Watch Icon** at the bottom right
- Open **ESP32 Manager**
- Enable **Navigation**

---

## 4. Upload the Code

Flash the provided code to your ESP32 using Arduino IDE.

---

## 5. Connect ESP32

Pair/connect the ESP32 with Chronos over BLE.

---

# How It Works

Chronos reads the notification data from your phone and forwards it to the ESP32 via BLE.

The ESP32 parses the incoming data and displays it on the OLED screen in real time.

Navigation data is received from Google Maps notification updates.
