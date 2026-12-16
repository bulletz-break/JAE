# Arquitetura do Projeto - Joystick Arcade ESP

## 1. Árvore de Namespaces e Módulos
```text
Controller
├── Manager
└── Buttons
    └── Manager
Network
├── Manager
├── Packet
├── Client
    └── Manager
└── Gateway
    └── Manager
Diagnostics
├── Manager
├── Reporter
├── SerialSink
    └── Manager
└── LedSink
    └── Manager
HID
├── Manager
├── ReportDescriptor
├── USB
    └── Manager
└── BLE
    └── Manager
Power
└── Manager
Storage
├── Manager
└── Schema
Maintenance
├── Manager
├── WebServer
    └── Manager
└── OTA
    └── Manager
```

## 2. Pinout de Referência
### 2.1 Lolin S2 Mini (ESP32-S2 N4R2)
| Botão | GPIO |
| :--- | :---: |
| **Start** | `1` |
| **Select** | `3` |
| **Up** | `4` |
| **Down** | `7` |
| **Right** | `8` |
| **Left** | `11` |
| **A** | `13` |
| **B** | `40` |
| **C** | `37` |
| **D** | `36` |
