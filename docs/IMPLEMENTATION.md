# Servo quadruped gait prototype
Reconstructed Arduino-compatible implementation, assuming eight servos (hip and knee per leg). Not a validated stable locomotion system. Controller assumption is Arduino Mega; actual hardware may differ.
Serial command -> four-phase diagonal gait -> joint angle limits -> Servo PWM -> actuators.
Install Arduino Servo library, open firmware/quadruped/quadruped.ino, select board, compile and upload. Use pins 2–9 for signals, separate appropriately rated regulated servo supply and common ground. Never power eight servos from MCU regulator. Test suspended with mechanical travel limits and emergency power disconnect.
Serial 115200: f forward, b backward, l/r turn, s neutral; repeat command within 1.5s or neutral timeout. Calibrate neutral and mirror signs for actual geometry. Test each joint independently before gait. No stability or hardware results claimed.
