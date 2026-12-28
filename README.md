# Macropad
A customizable macropad for Windows and Mac, a productivity tool for those who open different apps frequently. This is my first project anything related to Arduino and microprocessors in general. 

This setup uses an Arduino pro micro (5V, 16MHz version), a 4x3 keypad, and a rotary encoder to control and open apps via USB (HID).
This sketch requires HID and HID-Project by NicoHood.
### Configuring shortcuts for each button:
Anyone can configure the buttons 1-9, `*,0,#`  any way they want, to open a link, to use a shortcut they frequently use, or lock, mute, increase or decrease the brightness, etc. 

Button presses are done by the function: `BootKeyboard.press(<insert_key_here>)`. When this function is used, the button remains pressed till it's manually released by the code using: `BootKeyboard.release(<insert_key>)` and `BootKeyboard.releaseAll()` releases all the keys. To launch URLs, one can use the launchUrl function: `launchUrl("<insert_your_URL_here>")`. Note that this function is windows specific and uses Windows+R and types the URLs manually in the run command window. 

When the rotary encoder is turned clockwise, the volume increases and when turned anti clockwise, the volume decreases. Pressing the button on the encoder will mute the sound. 

For further information on how button presses are handled and any incompatibility, please check out: [This library by NicoHood](https://github.com/NicoHood/HID) and its [wiki](https://github.com/NicoHood/HID/wiki). Note that the windows button, alt, control and other buttons of that sort have a different name corresponding to them in this library. 

### Wiring of the setup:

Wiring of the keypad:

| Arduino Pro Micro's pins | Keypad pins |
| ------------------------ | ----------- |
| D3                       | ROW 1       |
| D4                       | ROW 2       |
| D5                       | ROW 3       |
| D6                       | ROW 4       |
| D7                       | COLUMN 1    |
| D8                       | COLUMN 2    |
| D9                       | COLUMN 3    |

Rotary encoder:

| Arduni pro micro's pins | Encoder pin |
| ----------------------- | ----------- |
| A0 (D14)                | CLK         |
| A1 (D15)                | DT          |
| A2 (D16)                | SW          |
| VCC                     | VCC         |
| GND                     | GND         |

Keyboard layout for reference:
```
1  2  3
4  5  6
7  8  9
*  0  #
```
***
### Final end result:

  <img width="500" height="663" alt="image" src="https://github.com/user-attachments/assets/dc00c1e6-6ec5-4066-af04-2fb65543541e" />
