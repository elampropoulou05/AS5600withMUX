Hardware:
  - The Arduino uses the I2C bus to communicate with a TCA9548A multiplexer.
  - The multiplexer allows multiple I2C devices with the same address
    (AS5600 encoders at address 0x36) to be connected on separate channels.
  - Each AS5600 encoder is connected to a different channel of the multiplexer.

  - The program selects one multiplexer channel at a time and reads the
    raw angular position data from the AS5600 encoder connected to that channel.
  - The raw angle value (0–4095) is converted into degrees (0–360°).

  - The calculated angle for each encoder is:
      • printed to the Serial Monitor for debugging and monitoring purposes

  - The program continuously loops through the multiplexer channels,
    updating the encoder angle readings once per second.

