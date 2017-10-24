# Flash

Control the keyboard backlight using DBus/UPower.

## Features

* Get/set the keyboard brightness
* Get the maximum keyboard brightness
* "Breathe" mode, cycle increasing-decreasing the keyboard brightness to create
  a "breathing" effect. Supply the number of times you want this to cycle.

The only way to cancel breathing early is to kill the process through typical means.

## Configuration

Edit the top of the header file "flash.h" to set the cycle speed for breathing.
Currently, there are no other configuration options (but it's free software so
feel free to add something nice ;) )

## Usage

```
flasher -- a minimal program for controlling the keyboard backlight

  -b, --breathe=val          Set the program to "breathe" the keyboard val
                             times
  -g, --get                  Get the current brightness of the keyboard
  -m, --max                  Get the maximum brightness of the keyboard
  -s, --set=val              Set the current brightness to the value
  -?, --help                 Give this help list
      --usage                Give a short usage message
  -V, --version              Print program version
```

## Licence: GPLv3 and later.
