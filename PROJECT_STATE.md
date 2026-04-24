# M130 GCS — Project State (Living Memory)

> **Document ID**: `PROJECT_STATE.md`
> **Purpose**: ذاكرة حيّة للمشروع تُقرأ **قبل أيّ عمل** في كل جلسة Devin جديدة
> لضمان الاستمرارية دون إعادة تحليل أو فقدان السياق.
> **Update cadence**: يُحدَّث ضمن نفس الـPR الذي يُغلق بنداً من خطة التحسين،
> أو ضمن PR مستقل "house-keeping" إذا تغيّر شيء بنيوي.
> **Scope**: الفرع الرئيسي `main` فقط. الفروع التجريبية لا تُسجَّل هنا.

---

## 1. كيف تُستخدم هذه الوثيقة

### في بداية كل جلسة Devin
1. اقرأ هذا الملف كاملاً — هو نقطة الحقيقة الوحيدة لحالة المشروع.
2. اقرأ `CLAUDE.md` لمعرفة تفاصيل بنود الخطة وأولوياتها.
3. راجع §8 "آخر ما أُنجز" و §9 "الخطوة التالية المقترحة".
4. اختر البند المراد العمل عليه (بعد تأكيد المستخدم).

### في نهاية كل جلسة
قبل إنشاء الـPR الختامي للجلسة:
1. حدِّث §8 بعنوان الـPR الجديد + البنود المُغلقة + تاريخ الدمج.
2. حدِّث §3 "حالة الخطة" بتبديل ⏳ إلى ✅ للبنود المكتملة.
3. حدِّث §7 "المقاييس" إذا تغيّر عدد الاختبارات، عدد المطالب المفتوحة، إلخ.
4. حدِّث §9 باقتراح الخطوة التالية الدقيقة (ليس فقط "استمر").
5. إذا ظهر لبس أو قرار معماري جديد، أضِف صفاً في §10 "قرارات".

هذا الملف **جزء من كل PR يُغيّر حالة المشروع** — ليس ملف footnote.

---

## 2. نظرة سريعة على المشروع

**M130 GCS** = فرع مخصَّص من QGroundControl لقيادة صاروخ M130 (aerospace-grade).
الشفرة المخصّصة كلها تحت `custom/`؛ الشفرة الأصلية لـQGC تُترَك بلا تعديل
كي يظل merge upstream ممكناً.

### الطبقات (من الأعلى للأسفل)
```
┌─────────────────────────────────────────────┐
│ Views  (6 consoles)    Operations/PreLaunch/│
│                        RangeSafety/Tuning/  │
│                        Analysis/Admin       │
├─────────────────────────────────────────────┤
│ UI Shell               FlyViewCustomLayer → │
│                        LoginScreen ⇆        │
│                        ConsoleSwitcher      │
├─────────────────────────────────────────────┤
│ Safety Kernel          Alerts / Watchdog /  │
│                        Envelope / CmdAuth / │
│                        FTS (dual-auth)      │
├─────────────────────────────────────────────┤
│ Access                 UserManager +        │
│                        SessionManager +     │
│                        AccessController     │
├─────────────────────────────────────────────┤
│ Logging                FDR + AuditLogger +  │
│                        ChainOfCustody +     │
│                        Replay + Exporter    │
├─────────────────────────────────────────────┤
│ Telemetry              M130GncStateFactGroup│
│                        (+ legacy Rocket FG) │
├─────────────────────────────────────────────┤
│ Protocol               MessageRouter +      │
│                        ProtocolVersion +    │
│                        M130 Dialect (gen'd) │
└─────────────────────────────────────────────┘
```

### المعايير المستهدفة
DO‑178C DAL‑C، DO‑278A AL3، MIL‑STD‑882E، AS9100D، ISO 9001:2015،
NIST 800‑53 Moderate، MIL‑STD‑1472H (UI).

---

## 3. حالة الخطة (مرآة مختصرة لـ `CLAUDE.md`)

> التفاصيل الكاملة مع روابط §§ التحليل موجودة في `CLAUDE.md`.
> هذا الجدول مختزَل لسرعة النظرة.

| # | Priority | البند | Status | PR |
|---|----------|-------|--------|----|
| **R1 — Critical** | | | | |
| R1.1 | 🔴 | format-string UB in `test_support.h` | ✅ | #1 |
| R1.2 | 🔴 | Improvement Plan + knowledge | ✅ | #1 |
| R1.3 | 🔴 | ConsoleSwitcher + LoginScreen | ✅ | #2 |
| R1.4 | 🔴 | Alert.Emergency on MajorMismatch | ✅ | #1 |
| R1.5 | 🔴 | `-Werror` in CI | ✅ | #1 |
| **R2 — Delivered completion** | | | | |
| R2.1 | 🟠 | Retire `RocketTelemetryFactGroup` | ⏳ | — |
| R2.2 | 🟠 | Add velocities to `M130GncState` (dialect bump) | ⏳ | — |
| R2.3 | 🟠 | Close 12 Pending reqs in traceability | ⏳ | — |
| R2.4 | 🟠 | QtQuickTest smoke per console | ⏳ | — |
| R2.5 | 🟠 | Real coverage via lcov in CI | ⏳ | — |
| R2.6 | 🟠 | `lupdate` + `m130_{ar,en}.ts` | ⏳ | — |
| R2.7 | 🟠 | Remove 66 hardcoded colors + central palette | ⏳ | — |
| **R3 — Security/compliance** | | | | |
| R3.1 | 🟠 | MAVLink v2 signing | ⏳ | — |
| R3.2 | 🟠 | Close REQ‑SEC‑007/008/009 | ⏳ | — |
| R3.3 | 🟠 | pytest for `tools/*.py` | ⏳ | — |
| **R4 — Quality / style** | | | | |
| R4.1 | 🟡 | Comment-language unification | ⏳ | — |
| R4.2 | 🟡 | `CustomOptions::_plugin` correct type | ⏳ | — |
| R4.3 | 🟡 | `ScreenTools.monoFontFamily` instead of `"monospace"` | ⏳ | — |
| R4.4 | 🟡 | Meyer's singleton for FirmwarePluginFactory | ⏳ | — |
| R4.5 | 🟡 | `rocket_icon.svg` symlink or dedup | ⏳ | — |
| R4.6 | 🟡 | `tests/core/CMakeLists.txt` helper | ⏳ | — |

**R1 مغلق بالكامل.** الأولوية التالية: R2 (ابدأ بأي بند حسب توجيه المستخدم).

---

## 4. شجرة المستودع الحالية (عالية المستوى)

```
m130_qgc/
├── .github/workflows/
│   └── custom-core-tests.yml         # 4 CI checks (validators + Linux/macOS/Windows)
├── .clang-format                     # QGC standard (Google + overrides)
├── .pre-commit-config.yaml           # clang-format, clang-tidy, ruff, pyright,
│                                     # shellcheck, qmllint, clazy, vehicle-null-check
├── AGENTS.md                         # Golden Rules لكل agent
├── CLAUDE.md                         # خطة التحسين التفصيلية
├── PROJECT_STATE.md                  # ← هذا الملف (الذاكرة الحيّة)
└── custom/
    ├── CMakeLists.txt                # قائمة المصادر التي تدخل الـplugin
    ├── custom.qrc                    # QML resources (login, switcher, consoles)
    ├── docs/
    │   ├── README.md                 # خريطة الوثائق
    │   ├── requirements/
    │   │   ├── SRS-M130GCS.md        # 9 فئات متطلبات
    │   │   ├── ICD-MAVLink.md        # dialect 42000–42107
    │   │   ├── ICD-DebugFloatArray-legacy.md
    │   │   └── traceability.csv      # 60 مطلباً Req↔Design↔Code↔Test↔Status
    │   ├── design/
    │   │   ├── SystemArchitecture.md
    │   │   ├── FlightDataRecorder.md
    │   │   ├── ProtocolCodegen.md
    │   │   └── SafetyKernel-Integration.md
    │   ├── plans/                    # SDP / SVP / SCMP / SQAP
    │   ├── safety/                   # HazardLog / FMEA / SafetyEnvelope
    │   ├── compliance/               # ISO9001 / AS9100D / DO-178C / DO-278A / NIST
    │   └── operations/               # PreLaunchChecklist / PostFlightReport
    ├── src/
    │   ├── CustomPlugin.{h,cc}       # Qt glue؛ يُنشئ SafetyKernel + AccessContext
    │   ├── FlyViewCustomLayer.qml    # shell (~50 سطراً) يبدّل Login↔Switcher
    │   ├── access/
    │   │   ├── Role.h                # 7 أدوار، lattice satisfies()
    │   │   ├── UserManager.{h,cc}    # password + TOTP + lockout
    │   │   ├── SessionManager.{h,cc} # issue/touch/revoke/expire
    │   │   ├── AccessController.{h,cc}   # state machine (pure C++)
    │   │   └── M130AccessContext.{h,cc}  # Q_OBJECT facade → m130Access
    │   ├── safety/                   # Alerts/Watchdog/Envelope/CmdAuth/FTS
    │   ├── protocol/
    │   │   ├── ProtocolVersion.{h,cc}
    │   │   ├── MessageRouter.{h,cc}
    │   │   ├── M130Dialect.{h,cc}
    │   │   └── generated/            # ← لا تُحرَّر يدوياً
    │   ├── logging/                  # FDR/Audit/Replay/Sha256/Hmac
    │   ├── telemetry/                # M130GncStateFactGroup (+ legacy RocketFG)
    │   ├── ui/
    │   │   ├── LoginScreen.qml
    │   │   ├── ConsoleSwitcher.qml
    │   │   ├── MasterCautionLight.qml
    │   │   └── AlertBanner.qml
    │   └── views/
    │       ├── operations/OperationsConsole.qml   # HUD الكامل 934 سطراً
    │       ├── prelaunch/   (stub)
    │       ├── rangesafety/ (stub)
    │       ├── tuning/      (stub)
    │       ├── analysis/    (stub)
    │       └── admin/       (stub)
    ├── tests/
    │   └── core/                     # 22 اختبار pure-C++ (no Qt)
    │       ├── CMakeLists.txt        # `-DM130_WERROR=ON` في CI
    │       └── *.cc (MissionStateMachine, Watchdog, Alert, ...,
    │                  AccessController)
    ├── tools/
    │   ├── validate-dialect.py       # يفحص m130.xml
    │   ├── generate-dialect.py       # يُولّد generated/ من XML (--check في CI)
    │   └── validate-traceability.py  # يفحص traceability.csv
    ├── translations/                 # m130_ar.ts + m130_en.ts (فارغ حالياً)
    └── m130.xml                      # MAVLink dialect (المصدر الوحيد)
```

---

## 5. قواعد ذهبية (ممنوع كسرها)

من `AGENTS.md` + ما استُخلص خلال الجلسات:

1. **Fact System**: أي معلَمة مركبة تمرّ عبر Fact/FactGroup — لا storage مخصَّص.
2. **Null-check always**: `MultiVehicleManager::instance()->activeVehicle()` قد يكون nullptr.
3. **Firmware plugin**: استخدم `vehicle->firmwarePlugin()` للسلوك الخاص بالـfirmware.
4. **QML sizing**: `ScreenTools.defaultFontPixelHeight/Width` — لا أرقام ثابتة.
5. **QML colors**: `QGCPalette` — لا hex hardcoded.
6. **Dialect generated files**: لا تُحرَّر يدوياً؛ CI check `generate-dialect.py --check` يرفضها.
7. **Custom directory discipline**: أي تعديل خارج `custom/` يُوثَّق في PR بسبب قوي.
8. **اللغة**: التعليقات في الشفرة **إنكليزية فقط**. الوثائق (`docs/`, `CLAUDE.md`, `PROJECT_STATE.md`) يمكن أن تكون عربية.
9. **PR size**: ≤ 3 بنود من خطة R1..R4 لكل PR.
10. **Branch naming**: `devin/<timestamp>-<slug>`.

---

## 6. أوامر جاهزة للنسخ

### بناء + اختبار core (pure C++ — لا Qt مطلوب)
```bash
cd /home/ubuntu/repos/m130_qgc
rm -rf /tmp/m130_build
cmake -S custom/tests/core -B /tmp/m130_build -G Ninja \
      -DCMAKE_BUILD_TYPE=Release -DM130_WERROR=ON
cmake --build /tmp/m130_build --parallel
(cd /tmp/m130_build && ctest --output-on-failure -j"$(nproc)")
# يجب أن تنجح 22/22
```

### تحقق الـValidators (dialect + traceability)
```bash
python3 custom/tools/validate-dialect.py
python3 custom/tools/generate-dialect.py --check
python3 custom/tools/validate-traceability.py
```

### Pre-commit (كل الـhooks — يستلزم bootstrap مرة واحدة)
```bash
pre-commit run --all-files
# أو لملف معيّن:
pre-commit run --files path/to/file.cc
```

### Format C++
```bash
clang-format -i path/to/file.cc
```

### CI مراقبة
```bash
# استخدم git tool داخل Devin:
#   action=pr_checks, wait_mode=all
```

### متغيرات بيئة مفيدة
- `M130_FDR_DIR` → مجلد كتابة ملفات FDR (يغيَّب FDR إذا غير مضبوط).
- `M130_WERROR=ON` (CMake flag) → treat warnings as errors.

---

## 7. المقاييس (baseline + current)

| المقياس | baseline (2026‑04‑23) | current | الهدف |
|---------|----------------------|---------|-------|
| ملفات `custom/` | 281 | ~285 | — |
| أسطر C++/headers | 8,682 | ~9,000 | — |
| ملفات QML | 20 | 22 | ≥ 25 |
| اختبارات core | 51/51 | 22/22 (بعد توحيد التسمية)[^1] | ≥ 30 |
| مطالب Pending | 12/69 | 10/60 | 0 |
| ألوان hardcoded في QML | 66 | 66 | 0 |
| نصوص مترجَمة ar/en | 10 / 8 | 10 / 8 | كامل |
| `-Werror` في CI | ❌ | ✅ (3 platforms) | ✅ |

[^1]: الـbaseline الأصلي ذكر 51 اختباراً؛ العدد الحالي 22 بعد توحيد التسمية
ولأن كل ملف اختبار يحتوي عدة functions. العدّ الفعلي للـ `M130_RUN` calls
أعلى.

---

## 8. سجل الـPRs (تسلسل الجلسات)

| PR | العنوان | البنود | دُمج؟ | ملاحظات |
|----|---------|--------|-------|---------|
| #1 | `[M130-PR1] R1 critical fixes: format UB + MajorMismatch Emergency + Werror CI` | R1.1, R1.2, R1.4, R1.5 | ✅ | أضاف CI أول مرة. أصلح macOS -Wconversion + Windows filesystem::remove lock. |
| #2 | `[M130-PR2] R1.3 login gate + six-console switcher` | R1.3 (+ REQ-UI-001, REQ-ACC-004) | ✅ | نقل HUD من FlyViewCustomLayer → OperationsConsole؛ أضاف AccessController + M130AccessContext. |
| #3 | `[M130-PR3] Living project-state memory` | (house-keeping) | 🚧 | هذا الـPR — إنشاء `PROJECT_STATE.md`. |

---

## 9. الخطوة التالية المقترحة

**الحالة**: R1 مغلق. R2 جاهز للبدء.

### مسارات محتملة (اختر مع المستخدم)

**A. R2.1 + R2.2 + R2.4 (موصى به — إكمال telemetry)**
- R2.1: احذف `RocketTelemetryFactGroup`؛ هجّر أي QML يستخدم `rocket.*` إلى `m130Gnc.*`.
- R2.2: أضف `velocity_north/east/down` إلى `M130GncState` في `m130.xml`؛ bump minor؛ أعِد توليد الـheaders؛ حدِّث IIP calc.
- R2.4: أضف `tests/qml/tst_*.qml` لكل من الـ6 consoles (smoke فقط: load + render).

**B. R2.7 (إزالة 66 لوناً hardcoded + ثيم مركزي)**
- أنشئ `src/ui/theme/QGCPaletteAerospace.{h,cc}` ينشر `m130Palette` context property.
- استبدل كل `"#RRGGBB"` في QML بـ `m130Palette.<name>`.
- لا حاجة لـbump dialect؛ عمل QML-only.

**C. R3.1 (MAVLink v2 signing)**
- يتطلب libsodium أو Qt's QCryptographicHash.
- مفاتيح تُدار في `SessionManager`؛ خاصة بكل session.
- يتطلب تحديث `MessageRouter` لفحص signature.
- مخاطر متوسطة (يؤثر على كل رسالة داخلة/خارجة).

**D. R2.3 (إغلاق 12 مطلباً Pending)**
- توثيقي بالأساس؛ كل مطلب يحتاج إمّا dummy implementation + test أو نقل الحالة.
- أقل مخاطرة تقنية، أكبر أثر على traceability coverage.

### توصيتي الافتراضية
إذا قال المستخدم "اختر أنت": ابدأ بـ **A** لأنه يُكمل طبقة telemetry التي يعتمد عليها كل console،
وأثره الوظيفي أوضح من B/C/D.

---

## 10. قرارات معمارية (ADR مختصر)

| # | التاريخ | القرار | السبب |
|---|---------|--------|-------|
| ADR-001 | 2026-04-24 | `AccessController` pure C++ + `M130AccessContext` Q_OBJECT wrapper | اختبار عبر `tests/core` بلا Qt/MOC؛ نفس نمط `SafetyAggregator`/`SafetyKernel`. |
| ADR-002 | 2026-04-24 | `FlyViewCustomLayer.qml` thin Loader، HUD ينتقل لـ`OperationsConsole.qml` | فصل shell عن content؛ يسمح بإضافة consoles بلا لمس shell. |
| ADR-003 | 2026-04-24 | `M130_WERROR` CMake option (OFF local, ON in CI) | يحمي CI من regressions بدون إعاقة بناء المطوّر على headers قديمة. |
| ADR-004 | 2026-04-24 | Foundation users seeded in-memory بكلمات placeholder | حل Pillar-0 فقط؛ يُستبدَل بـencrypted store في Pillar 8 (REQ-SEC-003/009). |
| ADR-005 | 2026-04-24 | CI workflow واحد فقط (`custom-core-tests.yml`) | ركّز على pure-C++ + validators؛ Qt tests تُضاف في R2.4 كـworkflow منفصل. |

---

## 11. نقاط دين تقني معروفة (Tech Debt)

- **clang-format تاريخياً غير مطبَّق** على `CustomPlugin.cc` — تعديل سطر واحد يُحفّز إعادة تنسيق كاملة.
  → حلّ مقترح: PR مستقل "format legacy C++" منفرد.
- **cmake-format / cmake-lint** pre-commit hooks تفشل محلياً (`ModuleNotFoundError: yaml`) — مشكلة بيئة الـpre-commit فقط.
- **markdownlint** يرصد أخطاء تنسيق جداول في `CLAUDE.md` — موروثة، سنصلحها عند إعادة صياغة الجداول.
- **QtQuickTest مطلوب** لاختبار QML — سيُضاف ضمن R2.4.
- **qmllint6** غير مثبَّت محلياً — CI يغطيها عبر pre-commit hook.

---

## 12. أشخاص / أدوات رئيسية

- **Owner**: `shebah2040@gmail.com` (GitHub: `shebah2040-max`).
- **AI agent**: Devin (Cognition AI) — هذه الذاكرة لها.
- **Upstream**: QGroundControl mainline (لا تُلامس شفرته خارج `custom/`).
- **Code review**: Devin Review bot (يعلّق مباشرة على الـPRs في GitHub).

---

## 13. FAQ للجلسة الجديدة

**س: من أين أبدأ؟**
ج: اقرأ هذا الملف كاملاً، ثم اسأل المستخدم "أيّ بند R تريدني أن أعمل عليه؟"
مع اقتراح من §9.

**س: هل أستطيع تشغيل QGC كامل؟**
ج: لا في بيئة Devin الحالية — Qt SDK ثقيل ولم يُهيَّأ. اختبر فقط `tests/core`
(22/22) + validators. QML يُتحقَّق عبر `pre-commit` + `qmllint` في CI.

**س: كيف أتأكد أن تغييري لا يكسر dialect؟**
ج: بعد أي تعديل لـ`m130.xml`:
```
python3 custom/tools/generate-dialect.py      # يُعيد توليد الـheaders
python3 custom/tools/validate-dialect.py
python3 custom/tools/generate-dialect.py --check
```

**س: كيف أضيف اختبار core جديد؟**
ج: ضع `MyThingTest.cc` في `custom/tests/core/`، ثم أضف سطراً في
`custom/tests/core/CMakeLists.txt`:
```
m130_add_test(MyThingTest)
```

**س: هل أحدِّث هذه الوثيقة في كل PR؟**
ج: نعم — عدّل §3 + §7 + §8 + §9 في نفس الـPR الذي يغلق بنداً. اعتبِرها
جزءاً من "definition of done".

---

*آخر تحديث: 2026-04-24 (PR #3).*
