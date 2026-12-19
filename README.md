# ENV III

Shows the temperature, humidity and air pressure from an M5Stack ENV III Unit on an M5Stack CoreS3.

## Hardware

- M5Stack CoreS3 or CoreS3 SE.
- M5Stack ENV III Unit on Port A. It has an SHT30 for temperature and humidity (I2C address 0x44) and a QMP6988 for pressure (0x70).

## Using it

The screen shows the temperature in °C, the humidity in % and the pressure in hPa, updated once a second.

If the ENV III Unit isn't plugged in, the screen says "Plug the ENV III Unit into Port A". It checks once a second, so plugging it in brings the readings back.

## Checking it

Over USB serial:

- `env` prints the readings;
- `shot` sends the screen as RGB565 rows.

## Build

```bash
cd firmware
pio run -t upload
```

## Credits

- Libraries: [M5Unified](https://github.com/m5stack/M5Unified), [M5Unit-ENV](https://github.com/m5stack/M5Unit-ENV).

## Licence

MIT. See [LICENSE](LICENSE).
