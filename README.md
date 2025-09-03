# 🔌 ESP8266 Smart Switch with SinricPro  

This project turns an **ESP8266 NodeMCU** into a **WiFi-enabled smart switch**.  
You can control **two relays** via **Alexa / Google Assistant** using [SinricPro](https://sinric.pro/) and also with **physical switches (push buttons/toggles)**.  

---

## ✨ Features  
- ✅ Control appliances with **Alexa & Google Assistant** via SinricPro  
- ✅ Support for **two relays (D1 & D2)**  
- ✅ **Physical switches** (D6 & D7) to toggle devices manually  
- ✅ **Real-time sync** between app/voice control and physical switches  
- ✅ WiFi status LED indicator  
- ✅ Debounce logic for button presses  

---

## 🛠 Hardware Required  
- ESP8266 NodeMCU (or compatible board)  
- 2x Relays (5V or 3.3V module)  
- 2x Push buttons / toggle switches  
- Jumper wires  
- Breadboard or PCB  

---

## 📌 Pin Configuration  

| Component      | ESP8266 Pin | NodeMCU Label |
|----------------|-------------|---------------|
| Relay 1        | GPIO5       | D1            |
| Relay 2        | GPIO4       | D2            |
| Switch 1       | GPIO12      | D6            |
| Switch 2       | GPIO13      | D7            |
| WiFi LED       | GPIO16      | D0            |




