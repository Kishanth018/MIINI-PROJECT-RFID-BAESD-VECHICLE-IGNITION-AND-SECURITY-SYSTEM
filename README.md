The RFID Vehicle Ignition System is an embedded security project implemented using the LPC2129 Microcontroller and an RFID reader. The system allows a vehicle engine to start only when a valid RFID tag is detected.

When an RFID tag is scanned, the microcontroller reads the tag ID through UART communication and compares it with a pre-stored authorized ID. If the ID matches, the system grants access and turns ON the motor (engine simulation). If the ID does not match, access is denied and an alarm is triggered using a buzzer and LED.

The project demonstrates UART communication, RFID interfacing, GPIO control, motor control, and embedded C programming.
