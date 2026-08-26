# 🍃 تجربة السقوط الحر - قياس عجلة الجاذبية

[![Platform](https://img.shields.io/badge/Platform-M5StickC%20Plus2-blue)](https://m5stack.com/)
[![Language](https://img.shields.io/badge/Language-C++-orange)](https://www.arduino.cc/)
[![Physics](https://img.shields.io/badge/Physics-Free%20Fall-red)](https://en.wikipedia.org/wiki/Free_fall)

## 📋 نظرة عامة

تجربة فيزيائية لقياس عجلة الجاذبية الأرضية (**g**) باستخدام السقوط الحر. تستخدم **M5StickC Plus2** للتحكم في مغناطيس كهرومغناطيسي يحرر كرة فولاذية، ثم قياس وقت السقوط بدقة ميكروثانية.

## 🔬 المبدأ العلمي

```
g = 2h / t²

حيث:
  g = عجلة الجاذبية (m/s²)
  h = ارتفاع السقوط (m)
  t = وقت السقوط (s)
```

## ⭐ المميزات

### 🎯 الدقة العالية
- قياس الوقت بدقة ميكروثانية
- مستشعر تأثير الأرضية (G0)
- حساب g بشكل تلقائي

### 🔧 التحكم المغناطيسي
- مغناطيس كهرومغناطيسي (Solenoid)
- GPIO 26 للتحكم
- تحرير تلقائي للكرة

### 🌐 واجهة الويب
- عرض النتائج في الوقت الحقيقي
- دعم several تجارب
- حساب متوسط النتائج
- حساب نسبة الخطأ

### 📊 التحليل
- مقارنة مع الجاذبية المعيارية (9.81 m/s²)
- حساب نسبة الخطأ
- إحصائيات مفصلة

## 🔌 التوصيل

```
M5StickC Plus2
├── GPIO 26  → المغناطيس الكهرومغناطيسي (via Relay)
├── GPIO 0   → مستشعر تأثير الأرضية (G0)
├── 5V       → طاقة المغناطيس
└── GND      → التأريض المشترك
```

## 🚀 التشغيل

```bash
# استنساخ المستودع
git clone https://github.com/ahmed4050/M5StickC-FreeFall-Gravity-Experiment.git

# فتح في PlatformIO
# رفع الكود على M5StickC Plus2

# الاتصال بالجهاز
# فتح المتصفح: http://m5stack.local
```

## 📐 التخطيط

```
        ┌─────────┐
        │  M5Stick │
        │  Plus2   │
        └────┬────┘
             │
    ┌────────┴────────┐
    │                 │
    ▼                 ▼
┌─────────┐     ┌─────────┐
│Solenoid │     │ Ground  │
│ (Hold)  │     │ Sensor  │
└─────────┘     └─────────┘
    │                 │
    ▼                 ▼
┌─────────┐     ┌─────────┐
│  Steel  │     │ Impact  │
│  Ball   │     │  Pad    │
└─────────┘     └─────────┘
```

## 📏 الإعدادات الموصى بها

- **ارتفاع السقوط:** 0.41 متر
- **نوع الكرة:** كرة فولاذية
- **عدد التجارب:** 10 على الأقل

## 🛠️ المتطلبات

- M5StickC Plus2
- مغناطيس كهرومغناطيسي (5V)
- مستشعر تأثير (Normally Open)
- Relay Module (5V)
- كرة فولاذية

## 📚 المراجع

- [Motion Equations](https://en.wikipedia.org/wiki/Equations_of_motion)
- [Free Fall Experiment](https://www.physicsclassroom.com/class/1dkin/Lesson-6/free-fall)

## 👨‍💻 المؤلف

**Ahmed Al-Qassabi** - [GitHub](https://github.com/ahmed4050)

## 📄 الرخصة

هذا المشروع مرخص بموجب رخصة MIT.
