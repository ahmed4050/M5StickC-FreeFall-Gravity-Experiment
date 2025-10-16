# 📥 Installation Guide / دليل التثبيت

## English

### Prerequisites

1. **Hardware:**
   - M5StickC Plus2
   - USB-C cable
   - Electromagnetic solenoid (12V)
   - Relay module
   - Impact sensor (GPIO 0 compatible)
   - 12V power supply
   - Steel ball

2. **Software:**
   - [Visual Studio Code](https://code.visualstudio.com/)
   - [PlatformIO IDE Extension](https://platformio.org/install/ide?install=vscode)

### Step-by-Step Installation

#### 1. Install VS Code and PlatformIO

1. Download and install [VS Code](https://code.visualstudio.com/)
2. Open VS Code
3. Go to Extensions (Ctrl+Shift+X / Cmd+Shift+X)
4. Search for "PlatformIO IDE"
5. Click "Install"
6. Wait for installation to complete (may take a few minutes)
7. Restart VS Code

#### 2. Clone the Repository

**Option A: Using Git Command Line**
```bash
git clone https://github.com/ahmed4050/M5StickC-FreeFall-Gravity-Experiment.git
cd M5StickC-FreeFall-Gravity-Experiment
```

**Option B: Using GitHub Desktop**
1. Open GitHub Desktop
2. File → Clone Repository
3. Enter: `ahmed4050/M5StickC-FreeFall-Gravity-Experiment`
4. Choose local path
5. Click "Clone"

**Option C: Download ZIP**
1. Go to [GitHub Repository](https://github.com/ahmed4050/M5StickC-FreeFall-Gravity-Experiment)
2. Click "Code" → "Download ZIP"
3. Extract to your desired location

#### 3. Open Project in VS Code

1. Open VS Code
2. File → Open Folder
3. Select the `M5StickCPlus2_FallExperiment` folder
4. PlatformIO will automatically detect the project

#### 4. Install Dependencies

PlatformIO will automatically install these libraries when you first build:
- **M5Unified** v0.1.17
- **WiFiManager** v2.0.17
- **ArduinoJson** v7.4.2

**Manual Installation (if needed):**
1. Open PlatformIO Home (click on house icon in bottom left)
2. Go to Libraries
3. Search for each library by name
4. Click "Add to Project"
5. Select your project

#### 5. Connect M5StickC Plus2

1. Connect M5StickC Plus2 via USB-C cable
2. Windows: Check Device Manager for COM port (e.g., COM8)
3. Mac/Linux: Check `/dev/tty.usbserial*` or `/dev/ttyUSB*`

#### 6. Build the Project

**Option A: Using PlatformIO UI**
1. Click on PlatformIO icon (alien head) in left sidebar
2. Expand "Project Tasks"
3. Click "Build"

**Option B: Using Terminal**
```bash
pio run
```

Expected output:
```
RAM:   [==        ]  15.2% (used 49920 bytes)
Flash: [========  ]  84.8% (used 1111601 bytes)
```

#### 7. Upload to Device

**Important:** Change COM port if needed!

**Option A: Using PlatformIO UI**
1. PlatformIO → Project Tasks → Upload

**Option B: Using Terminal**
```bash
# Windows (adjust COM port)
pio run --target upload --upload-port COM8

# Mac/Linux
pio run --target upload --upload-port /dev/ttyUSB0
```

Expected output:
```
Chip is ESP32-PICO-V3-02 (revision v3.1)
Writing at 0x00010000... (100 %)
Wrote 1118176 bytes (692239 compressed)
Hash of data verified.
Hard resetting via RTS pin...
```

#### 8. Monitor Serial Output (Optional)

```bash
pio device monitor --port COM8 --baud 115200
```

You should see:
```
🚀 M5StickC Plus2 Gravity Experiment
🔧 [Auto-Test] GPIO 26 State: HIGH (solenoid ON for 1 second)
📍 G0 Monitoring: HIGH ✅ (clear)
```

---

## العربية

<div dir="rtl">

### المتطلبات

1. **الأجهزة:**
   - M5StickC Plus2
   - كابل USB-C
   - سولنويد كهرومغناطيسي (12V)
   - وحدة ريلاي
   - حساس اصطدام (متوافق مع GPIO 0)
   - مصدر طاقة 12V
   - كرة فولاذية

2. **البرامج:**
   - [Visual Studio Code](https://code.visualstudio.com/)
   - [إضافة PlatformIO IDE](https://platformio.org/install/ide?install=vscode)

### خطوات التثبيت

#### 1. تثبيت VS Code و PlatformIO

1. حمّل وثبت [VS Code](https://code.visualstudio.com/)
2. افتح VS Code
3. اذهب إلى Extensions (Ctrl+Shift+X)
4. ابحث عن "PlatformIO IDE"
5. اضغط "Install"
6. انتظر حتى يكتمل التثبيت (قد يستغرق دقائق)
7. أعد تشغيل VS Code

#### 2. استنساخ المستودع

**الخيار أ: باستخدام Git**
```bash
git clone https://github.com/ahmed4050/M5StickC-FreeFall-Gravity-Experiment.git
cd M5StickC-FreeFall-Gravity-Experiment
```

**الخيار ب: تحميل ZIP**
1. اذهب إلى [مستودع GitHub](https://github.com/ahmed4050/M5StickC-FreeFall-Gravity-Experiment)
2. اضغط "Code" → "Download ZIP"
3. استخرج الملفات في المكان المطلوب

#### 3. فتح المشروع في VS Code

1. افتح VS Code
2. File → Open Folder
3. اختر مجلد `M5StickCPlus2_FallExperiment`
4. سيكتشف PlatformIO المشروع تلقائياً

#### 4. تثبيت التبعيات

سيقوم PlatformIO بتثبيت المكتبات تلقائياً:
- **M5Unified** v0.1.17
- **WiFiManager** v2.0.17
- **ArduinoJson** v7.4.2

#### 5. توصيل M5StickC Plus2

1. صِل M5StickC Plus2 عبر كابل USB-C
2. Windows: تحقق من Device Manager لمعرفة منفذ COM (مثل COM8)
3. Mac/Linux: تحقق من `/dev/tty.usbserial*` أو `/dev/ttyUSB*`

#### 6. بناء المشروع

**الخيار أ: باستخدام واجهة PlatformIO**
1. اضغط على أيقونة PlatformIO في الشريط الجانبي الأيسر
2. وسع "Project Tasks"
3. اضغط "Build"

**الخيار ب: باستخدام Terminal**
```bash
pio run
```

النتيجة المتوقعة:
```
RAM:   [==        ]  15.2% (استخدام 49920 بايت)
Flash: [========  ]  84.8% (استخدام 1111601 بايت)
```

#### 7. رفع إلى الجهاز

**مهم:** عدّل منفذ COM حسب جهازك!

**الخيار أ: باستخدام واجهة PlatformIO**
1. PlatformIO → Project Tasks → Upload

**الخيار ب: باستخدام Terminal**
```bash
# Windows (عدّل COM port)
pio run --target upload --upload-port COM8

# Mac/Linux
pio run --target upload --upload-port /dev/ttyUSB0
```

النتيجة المتوقعة:
```
Chip is ESP32-PICO-V3-02 (revision v3.1)
Writing at 0x00010000... (100 %)
Wrote 1118176 bytes (692239 compressed)
Hash of data verified.
Hard resetting via RTS pin...
```

#### 8. مراقبة Serial Output (اختياري)

```bash
pio device monitor --port COM8 --baud 115200
```

يجب أن ترى:
```
🚀 M5StickC Plus2 Gravity Experiment
🔧 [Auto-Test] GPIO 26 State: HIGH (solenoid ON for 1 second)
📍 G0 Monitoring: HIGH ✅ (clear)
```

### ✅ انتهى التثبيت!

الآن يمكنك:
1. الاتصال بشبكة WiFi: `M5Template` (كلمة المرور: `12345678`)
2. فتح المتصفح على: `192.168.4.1`
3. إعداد WiFi الخاص بك
4. بدء التجارب!

</div>

---

## Troubleshooting / حل المشاكل

### Build Errors

**Error: `M5Unified.h: No such file`**
- Solution: Wait for PlatformIO to install dependencies
- Or manually install: PlatformIO Home → Libraries → Search "M5Unified"

**Error: `espressif32@x.x.x platform not found`**
- Solution: PlatformIO will auto-install on first build

### Upload Errors

**Error: `Serial port not found`**
- Check USB cable connection
- Try different USB port
- Windows: Check Device Manager
- Install CH340 driver if needed

**Error: `Permission denied` (Linux/Mac)**
```bash
sudo chmod 666 /dev/ttyUSB0
# Or add user to dialout group:
sudo usermod -a -G dialout $USER
```

**Error: `A fatal error occurred: Failed to connect`**
- Hold RESET button on M5StickC Plus2
- Click Upload
- Release RESET when "Connecting..." appears

---

## Next Steps

After successful installation:

1. **Hardware Setup:** [WIRING_GUIDE.md](WIRING_GUIDE.md)
2. **Usage Instructions:** [README.md](README.md#usage)
3. **Web Interface:** Connect to device WiFi and configure

---

**Need Help?**
- 📞 Contact: +968 99848382 (Ahmed Al-Qasabi)
- 📧 Open an issue on GitHub

---

Made with ❤️ by Ahmed Al-Qasabi
