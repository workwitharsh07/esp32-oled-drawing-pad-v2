# 🎨 ESP32 OLED Drawing Pad V2

An **AI-powered ESP32 OLED Drawing Pad** that lets you draw on a web-based canvas, recognize handwritten characters and predefined shapes, and display the detected result on a **128×64 SSD1306 OLED**.

The project combines an ESP32 web server, browser-based drawing, handwriting recognition, and real-time OLED output.

---

## ✨ Features

- 🎨 Web-based drawing interface
- ✍️ Handwriting recognition
- 🔤 Recognizes letters and numbers
- ❤️ Recognizes predefined shapes
- ⭐ Supports HEART, SQUARE, RECTANGLE, TRIANGLE, and STAR
- 💬 Supports LIKE, FOLLOW, and SHARE
- 📺 Displays recognized results on a 128×64 OLED
- 📱 Works with mouse and touch input
- ⚡ ESP32-powered web server
- 🧹 One-click erase and OLED clear
- 🌐 Wireless control through Wi-Fi

---

## 🛠️ Hardware Required

| Component | Quantity |
|-----------|:--------:|
| ESP32 Development Board | 1 |
| SSD1306 OLED Display (128×64) | 1 |
| Breadboard | 1 |
| Jumper Wires | As Required |
| USB Cable | 1 |

---

## 🔌 Wiring Diagram

| OLED Pin | ESP32 Pin |
|-----------|-----------|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

### Circuit Diagram

<p align="center">
  <img src="circuit.webp" alt="ESP32 OLED Drawing Pad Wiring Diagram" width="700">
</p>

---

## 💻 Software Requirements

Install the following libraries using the **Arduino IDE Library Manager**:

- Adafruit GFX
- Adafruit SSD1306

The ESP32 uses its built-in Wi-Fi functionality and `WebServer` library to host the drawing interface. :contentReference[oaicite:3]{index=3}

---

## 🚀 Getting Started

1. Download or clone this repository.
2. Open the project in Arduino IDE.
3. Open the main `.ino` file.
4. Enter your Wi-Fi network name and password in the Wi-Fi configuration section.
5. Install the required libraries.
6. Connect the SSD1306 OLED according to the wiring diagram.
7. Select your ESP32 board.
8. Select the correct COM Port.
9. Upload the sketch.
10. Open the Serial Monitor at **115200 baud**.
11. Wait for the ESP32 to connect to Wi-Fi.
12. Copy the displayed IP address.
13. Open the IP address in a web browser.
14. Start drawing on the web-based drawing pad.

The ESP32 starts a web server on port 80 and prints its local IP address after connecting to Wi-Fi. :contentReference[oaicite:4]{index=4} :contentReference[oaicite:5]{index=5}

---

## 🖥️ Web Drawing Interface

The project provides a browser-based drawing canvas where you can draw using:

- 🖱️ Mouse
- 📱 Touchscreen

The canvas records the drawing strokes and sends them for handwriting recognition. :contentReference[oaicite:6]{index=6}

---

## 🤖 Recognition

The drawing pad supports:

### Characters

```text
A–Z
0–9
```

### Shapes

```text
HEART
SQUARE
RECTANGLE
TRIANGLE
STAR
```

### Words

```text
LIKE
FOLLOW
SHARE
```

The recognized result is then sent to the ESP32 and displayed on the OLED. :contentReference[oaicite:7]{index=7} :contentReference[oaicite:8]{index=8}

---

## 📺 OLED Output

The ESP32 displays different types of recognized results differently:

- ❤️ **HEART** → Heart graphic
- 🔲 **SQUARE** → Square graphic
- ▭ **RECTANGLE** → Rectangle graphic
- ▲ **TRIANGLE** → Triangle graphic
- ⭐ **STAR** → Star graphic
- 💬 **LIKE / FOLLOW / SHARE** → Centered text
- 🔤 **Letters and numbers** → Large centered characters

The OLED uses an I²C address of **0x3C**, with SDA on GPIO 21 and SCL on GPIO 22. :contentReference[oaicite:9]{index=9} :contentReference[oaicite:10]{index=10}

---

## 🧠 Handwriting Recognition

After drawing, the ESP32's web interface sends the captured handwriting data to the Google Input Tools handwriting recognition endpoint.

The recognized candidates are checked against the supported characters, shapes, and words before being sent to the OLED. :contentReference[oaicite:11]{index=11}

> **Note:** Handwriting recognition requires an active internet connection.

---

## 🧹 Clear Drawing

Use the **Erase Board** button to:

- Clear the browser drawing canvas
- Reset the OLED preview
- Clear the OLED display

The web interface sends a `/clear` request to the ESP32 to clear the physical OLED. :contentReference[oaicite:12]{index=12}

---

## ⚙️ Customization

You can customize:

- Supported characters
- Supported words
- Supported shapes
- OLED graphics
- Web interface design
- Drawing canvas appearance
- Text size
- OLED output behavior
- Wi-Fi configuration

The supported recognition outputs are defined directly in the web interface code. :contentReference[oaicite:13]{index=13}

---

## ⚠️ Troubleshooting

| Problem | Solution |
|---------|----------|
| OLED remains blank | Check the OLED wiring and I²C connections |
| ESP32 doesn't connect to Wi-Fi | Check the Wi-Fi credentials and network |
| IP address not shown | Open Serial Monitor at 115200 baud |
| Drawing doesn't work | Check the browser and canvas interaction |
| Recognition fails | Make sure the ESP32 has internet access |
| OLED doesn't update | Check the OLED I²C address and wiring |
| Upload failed | Verify the ESP32 board and COM Port |

---

## 📚 Technologies Used

- ESP32
- Arduino IDE
- C++
- Wi-Fi
- WebServer
- HTML
- CSS
- JavaScript
- Canvas API
- SSD1306 OLED Display
- I²C Communication
- Adafruit GFX
- Adafruit SSD1306
- Handwriting Recognition

---

## ⭐ Support

If you found this project helpful, consider giving this repository a **⭐ Star**.

Your support helps **LifeTronix** create more open-source Arduino, ESP32, IoT, and Robotics projects.

---

## 📄 License

This project is licensed under the **MIT License**.

---

<p align="center">
Made with ❤️ by <strong>LifeTronix</strong>
</p>
