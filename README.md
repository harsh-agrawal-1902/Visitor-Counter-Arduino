# Visitor Counter Using Arduino & IR Sensors

An automatic bidirectional visitor counter built using an **Arduino Uno**, **IR sensors**, and a **16x2 I2C LCD display** as a Digital Electronics project. The system detects entry and exit movements in real time, updates the total visitor count on the LCD screen, and provides visual feedback through indicator LEDs.

---

## Project Demo Video
[Watch Working Model Demo Video](https://drive.google.com/file/d/1X7pZ5AMZeS6iImFT-aBXyZmyrLitfE69/view?usp=sharing)

---

## Key Features

- **Bidirectional Counting:** Accurately increments the count on entry and decrements on exit using dual IR sensors.
- **Real-Time LCD Display:** Displays live visitor count clearly on a 16x2 I2C LCD (`0x27` address).
- **LED Status Indicators:** Dedicated LEDs for Power ON status, Entry sensor trigger, and Exit sensor trigger.
- **Low-Cost & Compact:** Built using readily available components for classrooms, libraries, labs, and small venues.

---

## Components Used

- Arduino Uno
- 2 × IR Proximity Sensors (Entry & Exit)
- 16x2 LCD Display with I2C Module (`0x27`)
- 3 × LEDs (Power ON, Entry Indicator, Exit Indicator) + Resistors
- Breadboard & Jumper Wires
- USB / 5V Power Supply

---

## Pin Connections

| Component | Arduino Pin | Purpose |
| :--- | :---: | :--- |
| IR Sensor 1 (`irPin1`) | `D2` | Entry Sensor |
| IR Sensor 2 (`irPin2`) | `D3` | Exit Sensor |
| Green LED (`greenLed`) | `D8` | Permanent Power ON Indicator |
| LED 1 (`led1`) | `D9` | Entry Sensor Trigger Indicator |
| LED 2 (`led2`) | `D10` | Exit Sensor Trigger Indicator |
| I2C LCD (`SDA` / `SCL`) | `A4` / `A5` | 16x2 Display Communication |


---

## Repository Contents

- [`visitor_counter.ino`](visitor_counter.ino) — Complete Arduino source code
- [`Visitor_Counter_Report.pdf`](Visitor_Counter_Report.pdf) — Full project report and documentation
- `Photo_1.jpeg` – `Photo_4.jpeg` — Working hardware prototype images

---

## How to Run

1. Open `visitor_counter.ino` in the **Arduino IDE**.
2. Install the **LiquidCrystal I2C** library via **Sketch → Include Library → Manage Libraries**.
3. Connect the components according to the pin table above.
4. Select your **Board (Arduino Uno)** and **COM Port**, then click **Upload**.

---

## Author

**Harsh Agrawal**  
B.Tech Computer Science & Engineering — GLA University, Mathura  
*Digital Electronics Project (BECG 0809)*
