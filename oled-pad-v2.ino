/*
 * =============================================================================
 * Project    : AI ESP32 OLED Drawing Pad
 * Repository : esp32-oled-drawing-pad-v2
 * Version    : 1.0.0
 * Author     : LifeTronix
 * License    : MIT License
 * =============================================================================
 *
 * A Wi-Fi powered ESP32 drawing pad with a web-based canvas, handwriting
 * recognition, shape detection, and real-time output on a 128×64 SSD1306 OLED.
 *
 * Hardware:
 * • ESP32 Development Board
 * • SSD1306 128×64 OLED Display (I2C)
 *
 * Wiring:
 * VCC → 3.3V
 * GND → GND
 * SDA → GPIO 21
 * SCL → GPIO 22
 *
 * Libraries:
 * • Adafruit GFX
 * • Adafruit SSD1306
 *
 * GitHub:
 * https://github.com/workwitharsh07/esp32-oled-drawing-pad-v2
 *
 * =============================================================================
 */


#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Wi-Fi Configuration
const char* ssid = "yourhotspotssidd";
const char* password = "your password";

// I2C OLED Configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_SDA 21
#define OLED_SCL 22
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

WebServer server(80);



// Custom Functions for drawing shapes on OLED

void drawOLEDHeart() {

    display.fillCircle(54, 25, 12, SSD1306_WHITE);

    display.fillCircle(74, 25, 12, SSD1306_WHITE);

    display.fillTriangle(42, 29, 86, 29, 64, 55, SSD1306_WHITE);

}



void drawOLEDSquare() {

    display.fillRect(44, 12, 40, 40, SSD1306_WHITE);

}



void drawOLEDRectangle() {

    display.fillRect(34, 17, 60, 30, SSD1306_WHITE);

}



void drawOLEDTriangle() {

    display.fillTriangle(64, 10, 39, 52, 89, 52, SSD1306_WHITE);

}



void drawOLEDStar() {

    // Standard 5-point star simplified geometry for 128x64

    display.fillTriangle(64, 5, 54, 38, 74, 38, SSD1306_WHITE);

    display.fillTriangle(39, 23, 89, 23, 64, 45, SSD1306_WHITE);

    display.fillTriangle(50, 32, 34, 57, 64, 38, SSD1306_WHITE);

    display.fillTriangle(78, 32, 94, 57, 64, 38, SSD1306_WHITE);

}



// 3. Web UI (HTML + CSS + Optimized JS)

const char HTML_INDEX[] PROGMEM = R"=====(

<!DOCTYPE html>

<html lang="en">

<head>

    <meta charset="UTF-8">

    <meta name="viewport" content="width=device-width, initial-scale=1.0">

    <title>AI OLED Drawing Pad</title>

    <style>

        :root {

            --bg-color: #0f172a;

            --card-color: #1e293b;

            --accent-color: #38bdf8;

            --pad-bg: #ffffff;

        }



        body {

            font-family: 'Segoe UI', system-ui, sans-serif;

            background-color: var(--bg-color);

            color: #ffffff;

            margin: 0;

            display: flex;

            flex-direction: column;

            align-items: center;

            justify-content: center;

            min-height: 100vh;

            padding: 10px;

        }



        .container {

            background-color: var(--card-color);

            padding: 25px;

            border-radius: 20px;

            box-shadow: 0 10px 30px rgba(0,0,0,0.4);

            text-align: center;

            border: 1px solid #334155;

            max-width: 450px;

            width: 100%;

        }



        h1 {

            margin-top: 0;

            color: var(--accent-color);

            font-size: 22px;

            text-transform: uppercase;

            letter-spacing: 1.5px;

        }



        .status {

            font-size: 16px;

            margin-bottom: 15px;

            color: #4ade80;

            font-weight: bold;

            min-height: 22px;

        }



        .pad-container {

            position: relative;

            background: var(--pad-bg);

            border-radius: 12px;

            overflow: hidden;

            box-shadow: inset 0 2px 8px rgba(0,0,0,0.2);

            margin: 0 auto 20px auto;

            width: 320px;

            height: 320px;

            border: 3px solid #475569;

        }



        canvas {

            display: block;

            cursor: crosshair;

            touch-action: none;

        }



        .control-panel {

            display: flex;

            justify-content: space-between;

            align-items: center;

            margin-top: 15px;

        }



        button {

            padding: 12px 24px;

            font-size: 15px;

            font-weight: 600;

            border: none;

            border-radius: 8px;

            cursor: pointer;

            transition: all 0.2s ease;

            background-color: #ef4444;

            color: white;

            box-shadow: 0 4px 6px rgba(0, 0, 0, 0.2);

        }



        button:hover {

            background-color: #dc2626;

            transform: translateY(-1px);

        }



        /* Static OLED Monitor Style Preview Box */

        .oled-preview {

            width: 96px;

            height: 48px;

            background-color: #000000;

            border: 2px solid #334155;

            border-radius: 6px;

            display: flex;

            align-items: center;

            justify-content: center;

            font-family: monospace;

            font-weight: bold;

            font-size: 11px;

            color: #00dcff;

            text-shadow: 0 0 4px #00dcff;

            box-shadow: inset 0 0 10px rgba(0, 220, 255, 0.2);

            overflow: hidden;

            text-transform: uppercase;

        }

    </style>

</head>

<body>



<div class="container">

    <h1>AI OLED Drawing Pad</h1>

    <div class="status" id="status">Ready to Draw!</div>

    

    <div class="pad-container">

        <canvas id="paintCanvas" width="320" height="320"></canvas>

    </div>



    <div class="control-panel">

        <button onclick="clearCanvas()">Erase Board</button>

        <div class="oled-preview" id="oledDisplay">OLED OFF</div>

    </div>

</div>



<script>

    const canvas = document.getElementById('paintCanvas');

    const ctx = canvas.getContext('2d');

    const statusText = document.getElementById('status');

    const oledDisplay = document.getElementById('oledDisplay');



    let isDrawing = false;

    let trace = [];

    let ink = [];

    let aiTimeout;



    // Supported Characters, Shapes, and Target Words

    const validOutputs = [

        "A","B","C","D","E","F","G","H","I","J","K","L","M","N","O","P","Q","R","S","T","U","V","W","X","Y","Z",

        "0","1","2","3","4","5","6","7","8","9",

        "HEART","SQUARE","RECTANGLE","TRIANGLE","STAR",

        "LIKE","FOLLOW","SHARE"

    ];



    ctx.lineWidth = 14; 

    ctx.lineCap = 'round';

    ctx.lineJoin = 'round';

    ctx.strokeStyle = '#000000';



    function getPos(e) {

        const rect = canvas.getBoundingClientRect();

        const clientX = e.touches ? e.touches[0].clientX : e.clientX;

        const clientY = e.touches ? e.touches[0].clientY : e.clientY;

        return { x: clientX - rect.left, y: clientY - rect.top };

    }



    function startDrawing(e) {

        isDrawing = true;

        clearTimeout(aiTimeout);

        const p = getPos(e);

        ctx.beginPath();

        ctx.moveTo(p.x, p.y);

        trace = [[], [], []];

        addPoint(p.x, p.y);

    }



    function drawing(e) {

        if (!isDrawing) return;

        e.preventDefault();

        const p = getPos(e);

        ctx.lineTo(p.x, p.y);

        ctx.stroke();

        addPoint(p.x, p.y);

    }



    function stopDrawing() {

        if (isDrawing) {

            isDrawing = false;

            ctx.closePath();

            ink.push(trace);

            aiTimeout = setTimeout(askGoogleAI, 500);

        }

    }



    function addPoint(x, y) {

        trace[0].push(Math.round(x));

        trace[1].push(Math.round(y));

        trace[2].push(Date.now());

    }



    canvas.addEventListener('mousedown', startDrawing);

    canvas.addEventListener('mousemove', drawing);

    window.addEventListener('mouseup', stopDrawing);



    canvas.addEventListener('touchstart', startDrawing);

    canvas.addEventListener('touchmove', drawing);

    window.addEventListener('touchend', stopDrawing);



    function askGoogleAI() {

        if (ink.length === 0) return;

        statusText.innerText = "Thinking...";

        statusText.style.color = "#38bdf8";



        const requestData = {

            "options": "enable_pre_space",

            "requests": [{

                "writing_guide": { "width": 320, "height": 320 },

                "ink": ink,

                "language": "en"

            }]

        };



        fetch('https://www.google.com/inputtools/request?ime=handwriting&app=mobilesearch&cs=1&oe=UTF-8', {

            method: 'POST',

            headers: { 'Content-Type': 'application/json' },

            body: JSON.stringify(requestData)

        })

        .then(response => response.json())

        .then(data => {

            if (data && data[0] === "SUCCESS") {

                const candidates = data[1][0][1];

                if (candidates && candidates.length > 0) {

                    let recognizedToken = "";

                    

                    // Match full strings first (Words or Shapes)

                    for(let candidate of candidates) {

                        let clean = candidate.toUpperCase().trim();

                        if(validOutputs.includes(clean)) {

                            recognizedToken = clean;

                            break;

                        }

                    }

                    

                    if(recognizedToken) {

                        statusText.innerText = `Detected: "${recognizedToken}"`;

                        statusText.style.color = "#4ade80";

                        sendToOLED(recognizedToken);

                    } else {

                        statusText.innerText = "Try Again!";

                        statusText.style.color = "#f87171";

                    }

                }

            }

        })

        .catch(err => {

            statusText.innerText = "Network Error!";

            statusText.style.color = "#f87171";

        });

    }



    function sendToOLED(token) {

        // Update Static Web Preview Screen

        let displaySymbol = token;

        if(token === "HEART") displaySymbol = "❤️";

        if(token === "SQUARE") displaySymbol = "🔲";

        if(token === "RECTANGLE") displaySymbol = "█";

        if(token === "TRIANGLE") displaySymbol = "▲";

        if(token === "STAR") displaySymbol = "⭐";

        

        oledDisplay.innerText = displaySymbol;

        oledDisplay.style.fontSize = token.length > 4 ? "12px" : "18px";



        // Send payload command to ESP32

        fetch(`/set?data=${encodeURIComponent(token)}`, {method: 'POST'});

    }



    function clearCanvas() {

        ctx.clearRect(0, 0, canvas.width, canvas.height);

        ink = [];

        oledDisplay.innerText = "OLED CLR";

        oledDisplay.style.fontSize = "11px";

        statusText.innerText = "Ready to Draw!";

        statusText.style.color = "#94a3b8";

        fetch('/clear', {method: 'POST'});

    }

</script>

</body>

</html>

)=====";



// HTTP API Routes for OLED Handling

void handleRoot() {

    server.send_P(200, "text/html", HTML_INDEX);

}



void handleClear() {

    display.clearDisplay();

    display.display();

    server.send(200, "text/plain", "Cleared");

}



void handleSet() {

    if (server.hasArg("data")) {

        String inputData = server.arg("data");

        display.clearDisplay();

        

        // Check if Input is a Custom Shape

        if (inputData == "HEART") {

            drawOLEDHeart();

        } else if (inputData == "SQUARE") {

            drawOLEDSquare();

        } else if (inputData == "RECTANGLE") {

            drawOLEDRectangle();

        } else if (inputData == "TRIANGLE") {

            drawOLEDTriangle();

        } else if (inputData == "STAR") {

            drawOLEDStar();

        } 

        // If it's a Text Word (LIKE, FOLLOW, SHARE)

        else if (inputData == "LIKE" || inputData == "FOLLOW" || inputData == "SHARE") {

            display.setTextSize(2); // String ke liye balanced size text

            display.setTextColor(SSD1306_WHITE);

            

            // Text Auto centering math

            int16_t x1, y1;

            uint16_t w, h;

            display.getTextBounds(inputData, 0, 0, &x1, &y1, &w, &h);

            display.setCursor((SCREEN_WIDTH - w) / 2, (SCREEN_HEIGHT - h) / 2);

            display.println(inputData);

        } 

        // Standard Character/Number (A-Z, 0-9)

        else {

            display.setTextSize(5); // Big text size for single character

            display.setTextColor(SSD1306_WHITE);

            

            int16_t x1, y1;

            uint16_t w, h;

            display.getTextBounds(inputData, 0, 0, &x1, &y1, &w, &h);

            display.setCursor((SCREEN_WIDTH - w) / 2, (SCREEN_HEIGHT - h) / 2);

            display.println(inputData);

        }

        

        display.display(); // Push drawings to screen

    }

    server.send(200, "text/plain", "OK");

}



void setup() {

    Serial.begin(115200);



  // Initialize I2C OLED Display

    Wire.begin(OLED_SDA, OLED_SCL);

    if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
}

    

    display.clearDisplay();

    display.display();          



    // Connect to Wi-Fi

    WiFi.begin(ssid, password);

    Serial.print("Connecting to: ");
    Serial.println(ssid);

    int attempts = 0;

    while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
    }

Serial.println();

if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WiFi Connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
} else {
    Serial.println("WiFi Connection Failed!");
    Serial.print("WiFi Status: ");
    Serial.println(WiFi.status());
}

    

    Serial.println("\nConnected!");

    Serial.print("Open this IP in your browser: ");

    Serial.println(WiFi.localIP());



    // Setup HTTP Endpoints

    server.on("/", HTTP_GET, handleRoot);

    server.on("/clear", HTTP_POST, handleClear);

    server.on("/set", HTTP_POST, handleSet);

    

    server.begin();

}



void loop() {

    server.handleClient();

}


