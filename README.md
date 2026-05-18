# Dual-core
A custom robotics architecture that offloads wireless communication (WiFi/Bluetooth) to an ESP32 while an Arduino Mega handles real-time motor control. By physically isolating network tasks from actuation, this design eliminates latency jitter, delivering smoother, more responsive rover movement compared to single-controller setups.
