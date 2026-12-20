# Smart Home Controller (ATmega32)

Automatic fan, lighting and fire alarm for a room, on one ATmega32. Two analogue sensors share the ADC; a PWM-driven DC motor acts as the fan. Simulated in Proteus.

## Behaviour

**Fan (LM35 temperature sensor → PWM motor via L293D)**

| Temperature | Fan speed |
| --- | --- |
| ≥ 40 °C | 100 % |
| ≥ 35 °C | 75 % |
| ≥ 30 °C | 50 % |
| ≥ 25 °C | 25 % |
| < 25 °C | Off |

**Lighting (LDR light sensor → 3 LEDs):** the darker the room, the more LEDs turn on (three below 15 % light, two below 51 %, one below 71 %).

**Fire alarm (flame sensor):** if a flame is detected the LCD shows "Critical alert!" and the buzzer sounds until the flame is gone.

The 16×2 LCD shows the fan state, temperature and light intensity.

## Software structure

Layered drivers: GPIO, ADC (with a shared ADC set-up service so it is initialised once for both sensors), PWM → DC motor, LM35, LDR, flame sensor, LED, buzzer, LCD.

```
src/         Application.c, adc, adc_setup, pwm, motor, lm35, ldr, flame, led, buzzer, lcd, gpio
simulation/  Mini Project 3.pdsprj (Proteus 8)
```

## Tools

Embedded C · AVR-GCC (Eclipse) · Proteus 8 · ATmega32

## Credits

Mini project of the Embedded C course (Edges for Training), July 2025. The LCD driver comes from the course material; the rest is my own work.
