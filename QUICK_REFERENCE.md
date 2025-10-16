# 🔬 Free Fall Gravity Experiment - Quick Reference

## 📦 Project Overview
Calculate Earth's gravitational acceleration (g) using a free fall experiment with:
- 🧲 **Electromagnetic Solenoid** (Pin G26) - Holds and releases ball
- 🎤 **Built-in Microphone** - Detects impact sound
- ⏱️ **High-Precision Timing** - Microsecond accuracy
- 🌐 **Web Interface** - Arabic UI for control and results

## 🔌 Hardware Connections

### Solenoid Circuit:
```
M5StickC Plus2 G26 → 1kΩ Resistor → Transistor Base (BC547/2N2222)
Transistor Collector → Solenoid (+)
Transistor Emitter → GND
Solenoid (-) → GND
1N4007 Diode across Solenoid (Cathode to +)
External 5V → Solenoid (+)
```

### Required Components:
- M5StickC Plus2
- 5V Solenoid (1-2A)
- NPN Transistor (BC547 or 2N2222)
- 1kΩ Resistor
- 1N4007 Protection Diode
- Metal ball (10-50g)
- Metal plate (base)
- External 5V power supply

## 🚀 Quick Start

### 1. Upload Code
```bash
cd "c:\Users\HP\Documents\PlatformIO\M5StickCPlus2_FallExperiment"
pio run --target upload --upload-port COM5
```

### 2. WiFi Setup (First Time)
- Device creates AP: **M5Template** / Password: **12345678**
- Connect and open: **192.168.4.1**
- Select your WiFi network and enter password

### 3. Run Experiment
- Open device IP in browser
- Enter fall height (meters)
- Enter number of trials (5-10 recommended)
- Click **"بدء التجربة"** (Start Experiment)
- Results appear automatically

## 📐 Scientific Formula

### Free Fall Equation:
```
h = ½gt²
```

### Solving for g:
```
g = 2h/t²
```

Where:
- **h** = fall height (meters)
- **t** = fall time (seconds)
- **g** = gravitational acceleration (m/s²)
- **Standard value** = 9.81 m/s²

## ⚙️ Configuration

### Adjust Microphone Sensitivity (main.cpp line ~41):
```cpp
const int SOUND_THRESHOLD = 2000;  // Default
// Decrease if not detecting (try 1000, 1500)
// Increase if too sensitive (try 3000, 4000)
```

## 🎯 Expected Results

| Error % | Rating | Quality |
|---------|--------|---------|
| < 5% | ⭐⭐⭐⭐⭐ | Excellent |
| 5-10% | ⭐⭐⭐⭐ | Very Good |
| 10-20% | ⭐⭐⭐ | Good |
| > 20% | ⭐⭐ | Needs Improvement |

## 🐛 Troubleshooting

### No Impact Detection
- Lower `SOUND_THRESHOLD` value
- Use harder metal plate
- Move M5 closer to impact point
- Test in quieter environment

### Inaccurate Results
- Verify height measurement accuracy
- Increase number of trials (10-20)
- Check vertical alignment
- Minimize air currents

### Solenoid Not Working
- Check transistor connections
- Test solenoid with 5V directly
- Verify protection diode placement
- Measure voltage on G26 (should be 3.3V when active)

## 📡 API Endpoints

| Endpoint | Method | Description |
|----------|--------|-------------|
| `/` | GET | Main web interface |
| `/api/data` | GET | Experiment data (JSON) |
| `/api/start-experiment` | POST | Start experiment |
| `/api/stop-experiment` | POST | Stop experiment |
| `/api/reset-experiment` | POST | Reset experiment |

## 🎵 Sound Feedback

| Event | Sound Pattern |
|-------|---------------|
| Startup | 3 ascending beeps |
| Experiment Start | Long beep |
| Ball Drop | Short high beep |
| Impact Detected | Light beep |
| Experiment Complete | 3 descending tones |
| Error | Long low tone |

## 📚 Libraries Used

- **M5Unified** v0.1.17 - M5Stack device support
- **WiFiManager** v2.0.17 - WiFi configuration
- **ArduinoJson** v7.2.1 - JSON processing
- **ESP32Servo** v3.0.9 - (optional)

## 📄 Files Structure

```
M5StickCPlus2_FallExperiment/
├── platformio.ini          # PlatformIO configuration
├── src/
│   └── main.cpp           # Main experiment code
├── README.md              # Full documentation (Arabic)
└── INSTRUCTIONS_AR.md     # Quick instructions (Arabic)
```

## 👨‍💻 Developer

**Ahmed Al-Qasabi**
- 💼 Laboratory Equipment Maintenance Specialist
- 📍 Al Dakhiliyah, Sultanate of Oman
- 📞 +968 99848382

### Services:
- Laboratory equipment maintenance
- Scientific experiment software development
- Technical consultations
- Smart device support

## 📖 Documentation

- **Full Arabic README:** `README.md`
- **Quick Arabic Guide:** `INSTRUCTIONS_AR.md`
- **This File:** Quick English reference

## 🔗 Links

- **M5Stack:** https://m5stack.com
- **PlatformIO:** https://platformio.org
- **M5Unified:** https://github.com/m5stack/M5Unified

---

**Version:** 1.0.0  
**Date:** October 2025  
**License:** Free for personal, educational, and commercial use

**Happy Experimenting! 🚀🔬**
