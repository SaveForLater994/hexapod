# Hexapod PCB — v1

This is **v1** of my custom PCB, fabricated at home using **copper-clad FR-4 fiberglass** and the **toner transfer method**.

## Known Hardware Issue & Workaround

If you use this board revision, please call `set_pwm` instead of `set_pwms` in your code.

The I2C traces were routed too close together, which causes crosstalk and results in `NACK` errors during burst writes. It took us a huge amount of time to track this down, and we didn't have any spare copper-clad board left to etch a revised version.

## Contact

If anything is unclear about the pinout or what a specific pin is used for, feel free to reach out:

- Email: askjohndoe228@gmail.com
