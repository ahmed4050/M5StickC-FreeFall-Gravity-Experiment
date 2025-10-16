# 🔌 Wiring Guide / دليل التوصيلات الكهربائية

## English

### Circuit Overview

This experiment requires precise wiring for:
1. **Solenoid Control** (GPIO 26) - Holds and releases the ball
2. **Impact Sensor** (GPIO 0) - Detects ball arrival at ground

### ⚠️ CRITICAL: Impact Sensor Logic

The sensor **MUST** connect to **GND** on impact, NOT to 3.3V!

```
Normal State:  GPIO 0 reads HIGH (3.3V via pulldown)
Impact State:  GPIO 0 reads LOW (sensor pulls to GND)
```

This is why the code uses `pinMode(SENSOR_PIN, INPUT_PULLDOWN)`.

---

## Component Pinout

### M5StickC Plus2 Pins

```
┌─────────────────────────────┐
│     M5StickC Plus2          │
│                             │
│  [GPIO 26] ───────────────→ Solenoid Control
│  [GPIO 0]  ───────────────→ Impact Sensor
│  [GND]     ───────────────→ Common Ground
│  [3.3V]    ───────────────→ Relay Power (optional)
│  [5V]      ───────────────→ Not used
│                             │
└─────────────────────────────┘
```

---

## 🧲 Solenoid Circuit

### Components Needed:
- Electromagnetic solenoid (12V, 1-2A)
- Relay module (5V or 3.3V trigger, 12V load)
- 12V power supply (1.5A minimum)
- Flyback diode (1N4007 or similar)

### Wiring Diagram:

```
M5StickC Plus2               Relay Module
┌──────────────┐           ┌──────────────┐
│  GPIO 26     ├───────────┤ IN           │
│  GND         ├───────────┤ GND          │
│  3.3V        ├───────────┤ VCC          │  (if 3.3V relay)
└──────────────┘           └──────┬───────┘
                                  │
                           ┌──────┴───────┐
                           │ COM          │
                           │ NO  ────┐    │
                           └─────────┼────┘
                                     │
                            ┌────────▼────────┐
                            │  Solenoid (+)   │
12V Power Supply            │                 │
┌──────────────┐            │  Diode ║←─     │
│  12V+        ├────────────┤  (1N4007)       │
│              │            │                 │
│  GND         ├────────────┤  Solenoid (-)   │
└──────────────┘            └─────────────────┘
```

### Detailed Connections:

| From | To | Description |
|------|-----|-------------|
| **M5StickC GPIO 26** | Relay IN | Control signal (HIGH = ON) |
| **M5StickC GND** | Relay GND | Common ground |
| **M5StickC 3.3V** | Relay VCC | Power for relay (if 3.3V type) |
| **12V+ Power** | Relay COM | Power input |
| **Relay NO** | Solenoid (+) | Normally open contact |
| **Solenoid (-)** | 12V GND | Return path |
| **Diode (cathode)** | Solenoid (+) | Flyback protection |
| **Diode (anode)** | Solenoid (-) | Flyback protection |

### Code Behavior:

```cpp
digitalWrite(SOLENOID_PIN, HIGH);  // Solenoid ON → Holds ball
digitalWrite(SOLENOID_PIN, LOW);   // Solenoid OFF → Releases ball
```

---

## 📍 Impact Sensor Circuit

### ⚠️ CRITICAL WIRING REQUIREMENT

**The sensor MUST pull GPIO 0 to GND on impact!**

### Sensor Types:

#### Option A: Touch/Pressure Sensor (Recommended)

```
M5StickC Plus2          Touch Sensor
┌──────────────┐       ┌──────────────┐
│  GPIO 0      ├───────┤ OUT          │
│  GND         ├───────┤ GND          │
└──────────────┘       └──────────────┘

Sensor Operation:
- No contact: OUT = Open (GPIO 0 reads HIGH via pulldown)
- Contact:    OUT = GND  (GPIO 0 reads LOW)
```

#### Option B: Mechanical Switch

```
M5StickC Plus2          Switch          Impact Plate
┌──────────────┐       ┌─────┐         ┌────────┐
│  GPIO 0      ├───────┤  ●──┼─────────┤  GND   │
│  GND         │       └─────┘         └────────┘
└──────────────┘

Switch Operation:
- No impact: Switch OPEN → GPIO 0 reads HIGH
- Impact:    Switch CLOSED → GPIO 0 connected to GND → reads LOW
```

#### Option C: Conductive Contact

```
        GPIO 0 ────┬──────● Impact Point
                   │
                   ├──> Ball falls here
                   │
        GND ───────┴──────● Ground Plate

Operation:
- Ball in air:  No connection → GPIO 0 reads HIGH
- Ball hits:    Ball bridges GPIO 0 to GND → reads LOW
```

### Code Configuration:

```cpp
#define SENSOR_PIN 0
pinMode(SENSOR_PIN, INPUT_PULLDOWN);  // CRITICAL!

// Detection logic
int sensorState = digitalRead(SENSOR_PIN);
if (sensorState == LOW) {
    // Impact detected! (Sensor connected to GND)
}
```

### Why INPUT_PULLDOWN?

```
Without PULLDOWN:        With INPUT_PULLDOWN:
GPIO 0 = FLOATING        GPIO 0 = HIGH (3.3V)
Unreliable reads!        Stable reads!

On impact:               On impact:
GPIO 0 = ???             GPIO 0 = LOW (GND)
                         Reliable detection!
```

---

## 📐 Physical Setup

### Mounting Diagram:

```
        ╔═══════════════════════════════════╗
        ║      🔝 TOP MOUNTING              ║
        ║                                   ║
        ║   ┌─────────────────────┐         ║
        ║   │   M5StickC Plus2    │         ║
        ║   │   [Display]         │         ║
        ║   └──────────┬──────────┘         ║
        ║              │ GPIO 26            ║
        ║              ↓                    ║
        ║   ┌──────────▼──────────┐         ║
        ║   │    🧲 Solenoid      │         ║
        ║   │    (12V, 1-2A)      │         ║
        ║   └──────────┬──────────┘         ║
        ║              │                    ║
        ║          ⚫ ← Steel Ball           ║
        ║              │                    ║
        ╚══════════════╪═══════════════════╝
                       │
                       │ ← Fall path
                       │    (measure from
                       │     ball center
                       │     to sensor)
                       ↓
        ╔══════════════╪═══════════════════╗
        ║              ↓                    ║
        ║   ┌─────────────────────┐         ║
        ║   │  📍 Impact Sensor   │         ║
        ║   │  (GPIO 0 → GND)     │         ║
        ║   └─────────────────────┘         ║
        ║                                   ║
        ║      🔽 GROUND LEVEL              ║
        ╚═══════════════════════════════════╝
```

### Measurement Guide:

```
┌────────────────────────┐
│    Solenoid            │
│  (Ball center here)    │
└───────┬────────────────┘
        │
        │  ← Measure this
        │     distance (h)
        │     in meters!
        │
        ↓
┌───────────────────────┐
│  Impact Sensor        │
│  (Detection point)    │
└───────────────────────┘
```

**Important:** Measure from the **center of the ball** when held by solenoid to the **sensor surface**.

Example: If ball center is at 41cm above sensor → h = 0.41m

---

## العربية

<div dir="rtl">

# 🔌 دليل التوصيلات الكهربائية

## نظرة عامة على الدائرة

هذه التجربة تتطلب توصيلات دقيقة لـ:
1. **التحكم بالسولنويد** (GPIO 26) - يمسك ويطلق الكرة
2. **حساس الاصطدام** (GPIO 0) - يكتشف وصول الكرة للأرض

## ⚠️ مهم جداً: منطق حساس الاصطدام

الحساس **يجب** أن يتصل بـ **GND** عند الاصطدام، وليس بـ 3.3V!

```
الحالة الطبيعية:  GPIO 0 يقرأ HIGH (3.3V عبر pulldown)
حالة الاصطدام:   GPIO 0 يقرأ LOW (الحساس يسحب إلى GND)
```

هذا هو السبب في استخدام `pinMode(SENSOR_PIN, INPUT_PULLDOWN)` في الكود.

---

## 🧲 دائرة السولنويد

### المكونات المطلوبة:
- سولنويد كهرومغناطيسي (12V، 1-2A)
- وحدة ريلاي (تفعيل 3.3V، حمل 12V)
- مصدر طاقة 12V (1.5A على الأقل)
- ديود حماية (1N4007 أو مشابه)

### مخطط التوصيلات:

```
M5StickC Plus2               وحدة الريلاي
┌──────────────┐           ┌──────────────┐
│  GPIO 26     ├───────────┤ IN           │
│  GND         ├───────────┤ GND          │
│  3.3V        ├───────────┤ VCC          │  (إذا كان ريلاي 3.3V)
└──────────────┘           └──────┬───────┘
                                  │
                           ┌──────┴───────┐
                           │ COM          │
                           │ NO  ────┐    │
                           └─────────┼────┘
                                     │
                            ┌────────▼────────┐
                            │  Solenoid (+)   │
مصدر الطاقة 12V             │                 │
┌──────────────┐            │  Diode ║←─     │
│  12V+        ├────────────┤  (1N4007)       │
│              │            │                 │
│  GND         ├────────────┤  Solenoid (-)   │
└──────────────┘            └─────────────────┘
```

### التوصيلات التفصيلية:

| من | إلى | الوصف |
|------|-----|-------------|
| **M5StickC GPIO 26** | Relay IN | إشارة التحكم (HIGH = تشغيل) |
| **M5StickC GND** | Relay GND | الأرضي المشترك |
| **M5StickC 3.3V** | Relay VCC | طاقة الريلاي (إن كان 3.3V) |
| **12V+ Power** | Relay COM | دخل الطاقة |
| **Relay NO** | Solenoid (+) | ملامس مفتوح عادياً |
| **Solenoid (-)** | 12V GND | مسار العودة |
| **Diode (cathode)** | Solenoid (+) | حماية flyback |
| **Diode (anode)** | Solenoid (-) | حماية flyback |

### سلوك الكود:

```cpp
digitalWrite(SOLENOID_PIN, HIGH);  // السولنويد يعمل → يمسك الكرة
digitalWrite(SOLENOID_PIN, LOW);   // السولنويد يتوقف → يحرر الكرة
```

---

## 📍 دائرة حساس الاصطدام

### ⚠️ متطلب توصيل مهم جداً

**الحساس يجب أن يسحب GPIO 0 إلى GND عند الاصطدام!**

### أنواع الحساسات:

#### الخيار أ: حساس لمس/ضغط (موصى به)

```
M5StickC Plus2          حساس اللمس
┌──────────────┐       ┌──────────────┐
│  GPIO 0      ├───────┤ OUT          │
│  GND         ├───────┤ GND          │
└──────────────┘       └──────────────┘

عمل الحساس:
- لا يوجد تلامس: OUT = مفتوح (GPIO 0 يقرأ HIGH عبر pulldown)
- يوجد تلامس:    OUT = GND  (GPIO 0 يقرأ LOW)
```

#### الخيار ب: مفتاح ميكانيكي

```
M5StickC Plus2          المفتاح         لوح الاصطدام
┌──────────────┐       ┌─────┐         ┌────────┐
│  GPIO 0      ├───────┤  ●──┼─────────┤  GND   │
│  GND         │       └─────┘         └────────┘
└──────────────┘

عمل المفتاح:
- لا يوجد اصطدام: المفتاح مفتوح → GPIO 0 يقرأ HIGH
- يوجد اصطدام:    المفتاح مغلق → GPIO 0 متصل بـ GND → يقرأ LOW
```

### إعداد الكود:

```cpp
#define SENSOR_PIN 0
pinMode(SENSOR_PIN, INPUT_PULLDOWN);  // مهم جداً!

// منطق الكشف
int sensorState = digitalRead(SENSOR_PIN);
if (sensorState == LOW) {
    // تم الكشف عن اصطدام! (الحساس متصل بـ GND)
}
```

### لماذا INPUT_PULLDOWN؟

```
بدون PULLDOWN:             مع INPUT_PULLDOWN:
GPIO 0 = عائم              GPIO 0 = HIGH (3.3V)
قراءات غير موثوقة!         قراءات مستقرة!

عند الاصطدام:              عند الاصطدام:
GPIO 0 = ???               GPIO 0 = LOW (GND)
                           كشف موثوق!
```

---

## 📐 الإعداد الفيزيائي

### مخطط التركيب:

```
        ╔═══════════════════════════════════╗
        ║      🔝 القسم العلوي              ║
        ║                                   ║
        ║   ┌─────────────────────┐         ║
        ║   │   M5StickC Plus2    │         ║
        ║   │   [الشاشة]          │         ║
        ║   └──────────┬──────────┘         ║
        ║              │ GPIO 26            ║
        ║              ↓                    ║
        ║   ┌──────────▼──────────┐         ║
        ║   │    🧲 السولنويد     │         ║
        ║   │    (12V, 1-2A)      │         ║
        ║   └──────────┬──────────┘         ║
        ║              │                    ║
        ║          ⚫ ← الكرة الفولاذية     ║
        ║              │                    ║
        ╚══════════════╪═══════════════════╝
                       │
                       │ ← مسار السقوط
                       │    (قس من مركز
                       │     الكرة إلى
                       │     الحساس)
                       ↓
        ╔══════════════╪═══════════════════╗
        ║              ↓                    ║
        ║   ┌─────────────────────┐         ║
        ║   │  📍 حساس الاصطدام  │         ║
        ║   │  (GPIO 0 → GND)     │         ║
        ║   └─────────────────────┘         ║
        ║                                   ║
        ║      🔽 مستوى الأرض               ║
        ╚═══════════════════════════════════╝
```

### دليل القياس:

**مهم:** قس من **مركز الكرة** عندما يمسكها السولنويد إلى **سطح الحساس**.

مثال: إذا كان مركز الكرة على ارتفاع 41سم فوق الحساس → h = 0.41م

</div>

---

## Testing / الاختبار

### 1. Test Solenoid

Open Serial Monitor (115200 baud):
```
🔧 [Auto-Test] GPIO 26 State: HIGH (solenoid ON for 1 second)
🔧 [Auto-Test] GPIO 26 State: LOW (solenoid OFF)
```

If solenoid doesn't activate:
- Check 12V power supply
- Verify relay wiring
- Test relay with multimeter

### 2. Test Impact Sensor

Watch Serial Monitor during experiment:
```
📍 G0 Monitoring: HIGH ✅ (clear)           ← Normal
⏱️ [289000 μs] G0 State: LOW ⚡ (CONTACT→GND)  ← Impact!
```

If sensor doesn't detect:
- **Verify sensor pulls GPIO 0 to GND (not 3.3V!)**
- Check sensor wiring
- Test sensor manually (touch contacts)

---

## Safety Notes / ملاحظات السلامة

1. ⚠️ **12V Power:** Ensure proper insulation
2. ⚠️ **Flyback Diode:** Protects against voltage spikes
3. ⚠️ **Falling Ball:** Keep hands clear of drop zone
4. ⚠️ **Sensor Logic:** MUST connect to GND on impact

---

**Need Help?**
- 📞 Contact: +968 99848382 (Ahmed Al-Qasabi)
- 📧 Open an issue on GitHub

Made with ❤️ by Ahmed Al-Qasabi
