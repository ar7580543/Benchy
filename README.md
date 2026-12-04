#Usb-C Bench Power Supply

I built a custom programmable DC bench power supply for Hack Club Expedition. Programmable USB‑C Bench Power Supply uses a 20‑volt USB‑C PD charger as its source. I wanted a bench power supply for my own electronics projects, so I decided to use that charger. Programmable USB‑C Bench Power Supply can output a voltage that I can adjust digitally, up to 18 volts. It can supply up to three amperes.

##Features & Specs

Input: 20‑volt USB‑C Power Delivery, negotiated automatically by a CH224K chip.
Output: Programmable USB‑C Bench Power Supply can be adjusted from about 1.5 volts to 18 volts, with a maximum of three amperes, delivered through 4‑mm banana jacks.
Digital Control: Programmable USB‑C Bench Power Supply uses a XIAO ESP32‑C3 microcontroller that sets the buck converter voltage through a 12‑bit I2C digital‑to‑analog converter, the MCP4725.
Live Monitoring: Programmable USB‑C Bench Power Supply reads its output voltage, current and power with an INA226 sensor and a 10‑milliohm shunt resistor.
Protection: Programmable USB‑C Bench Power Supply has a cutoff switch on the 20‑volt rail and an INA226 alert interrupt stops the supply if the current is too high. A TVS diode also guards the USB‑C input.
Interface: Programmable USB‑C Bench Power Supply has a SH1106 I2C OLED display that shows the settings, an EC11 rotary encoder that lets me dial the values and a dedicated pushbutton that turns the output on or off.

##How the Hardware Works

I divided the schematic into five sheets in EasyEDA so everything stays organized:
USB‑C PD Input (Sheet 1): This sheet uses a 16‑pin USB‑C port, a CH224K PD chip that asks for 20 volts, an SMBJ24A TVS diode that clamps voltage spikes and a PG status LED that lights when the 20‑volt negotiation succeeds.
5‑V Logic Supply (Sheet 2): A TPS54302 buck converter lowers the 20‑volt bus to 4.95 volts, which powers the XIAO ESP32‑C3. The XIAO then supplies a 3.3‑volt rail for the remaining logic chips.
Cutoff Switch & Variable Buck (Sheet 3): An AO4407A P‑channel MOSFET, driven by an MMBT3904 NPN transistor and a 12‑volt Zener diode, lets the XIAO safely turn the 20‑volt rail on and off. The switched rail feeds a TPS54302 buck converter. The converter’s feedback pin connects to an I2C DAC, so the firmware can change the output voltage.
Current & Voltage Monitor (Sheet 4): An INA226 sensor reads the voltage drop across a 10‑milliohm shunt resistor that sits between VOUT_RAW and VOUT_OUT. From that drop it calculates current and power. The INA226’s ALERT pin triggers over‑current protection.
Controller & UI (Sheet 5): This sheet is built around the XIAO ESP32‑C3. The DAC, INA226 and OLED all share an I2C bus (pins D4 and D5 with 4.7‑kΩ pull‑ups). The rotary encoder, output toggle button and banana jack pads provide the user controls and the output.

##PCB and 3D Enclosure
PCB: The board is a two‑layer design in EasyEDA. I routed all high‑current power lines first, using a width of 1.5 mm and no vias. Signal traces were routed at 0.254 mm. I poured copper on both the top and bottom for ground planes.
Enclosure: I modeled the enclosure in SolidWorks using the exported 3‑D PCB model. The enclosure has cutouts for the USB‑C port, OLED display window, rotary encoder knob, pushbutton and banana jacks.

##Repository Structure
/schematics. Schematic sheets (Sheets 1–5)
/pcb. EasyEDA PCB files and Gerber files for manufacturing
/cad. SolidWorks enclosure files and.step/.stl exports
/firmware. Arduino code for the XIAO ESP32‑C3
bom.csv. Bill of materials with part links and pricing
JOURNAL.md. Full build log (21 hours total)

##Build Log
You can see my day‑by‑day progress, schematic screenshots and PCB iterations in JOURNAL.md.
