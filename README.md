# Arquitetura do Projeto - Joystick Arcade ESP

## 1. Árvore de Namespaces e Módulos
```text
Controller
├── Input
│   ├── Manager
│   └── Buttons
Network
├── Manager
├── Packet
├── Client
└── Gateway
Diagnostics
├── Manager
├── SerialSink
└── LedSink
HID
├── Manager
├── ReportDescriptor
├── USB
└── BLE
Power
└── Manager
Storage
├── Manager
└── Schema
Maintenance
├── Manager
├── WebServer
└── Ota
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
