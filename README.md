# USB-C Bench Power Supply

A small, adjustable DC bench power supply that runs from a 20V USB-C PD charger. It has a screen, a rotary knob and live readings for voltage and current.


<img width="1185" height="780" alt="Screenshot 2026-12-04 195709" src="https://github.com/user-attachments/assets/e16e980f-6374-4005-a565-c06b538d1f4a" />


I built the case in SolidWorks around the exported 3D PCB model, so everything fits together well. The case holds the board with 4 M3 mounting holes. It also has openings for the USB-C ports on the sides, the knob shaft on top and a slot for the OLED screen and the output button.


<img width="1091" height="767" alt="Screenshot 2026-12-04 195756" src="https://github.com/user-attachments/assets/148a3132-84b8-4ae4-b764-3219bd08dccb" />


## PCB Design

The board is a 2-layer design made in EasyEDA. I ran all the power paths at 1.5mm width on the top layer and used no vias, so they can carry the current without trouble. Regular signals use 0.254mm traces. I also poured GND copper planes on both layers to connect all the ground points

All the PCB and Gerber files are [here](/PCB).


<img width="678" height="510" alt="Screenshot 2026-12-04 183555" src="https://github.com/user-attachments/assets/dbe50568-aeaa-4ae2-8161-104d7e7d1828" />


<img width="710" height="540" alt="Screenshot 2026-12-04 183800" src="https://github.com/user-attachments/assets/54fbdb5c-9ceb-430e-a3bc-e7a0b0463312" />


<img width="968" height="627" alt="Screenshot 2026-12-04 183624" src="https://github.com/user-attachments/assets/85c2a383-4116-4d44-80a2-4c99faef4c12" />


## Schematics

The schematic is broken into 5 sheets to keep it tidy: the 20V USB-C PD input, the 5V logic supply, the side cutoff switch and variable buck, the INA226 current monitor and the XIAO ESP32-C3 control and UI stage.


<img width="700" height="668" alt="Screenshot 2026-12-04 042110" src="https://github.com/user-attachments/assets/f2da7999-dbf3-4988-9f87-757c2d424f16" />


<img width="607" height="362" alt="Screenshot 2026-12-04 042141" src="https://github.com/user-attachments/assets/935e037f-5964-4e2f-94e3-a89146038bd8" />


<img width="1142" height="631" alt="Screenshot 2026-12-04 042316" src="https://github.com/user-attachments/assets/606d32e7-6378-4231-86f6-34be7f188ebc" />


<img width="583" height="345" alt="Screenshot 2026-12-04 042330" src="https://github.com/user-attachments/assets/29ba761f-4188-4629-a5b0-45bdfe80a766" />


<img width="687" height="582" alt="Screenshot 2026-12-04 042343" src="https://github.com/user-attachments/assets/05f02318-66ce-49b3-9c61-35f01e74784d" />

## Why I Made This

I made this for Hack Club Fabricate because I wanted a dependable, adjustable bench power supply for my own electronics work. Powering it from a 20V USB-C PD charger keeps it small and I do not have to deal with risky AC voltage.

## How to Build It

1. Order the PCB with the Gerber files. Gather all the parts from the BOM.

2. Solder the SMD chips and small parts onto the board first. Then solder the through-hole parts like the inductors, knob, button, headers and banana jacks.

3. Before you plug anything in, check for shorts between the power rails and GND with a multimeter.

4. Flash the XIAO ESP32-C3 with the Arduino code in `/CODE`.

5. Screw the board into the 3D-printed case with M3 screws, plug in a 20V USB-C PD charger. It is ready to go.
## BOM

| Product | Designator | Package / Footprint | Qty | Supplier Part (LCSC) | Unit Price |
| :--- | :--- | :--- | :---: | :---: | :---: |
| Custom 2-Layer PCB | — | 2-Layer FR-4 | 5 (MOQ) | JLCPCB | \$2.00 |
| XIAO ESP32-C3 | `U6` | `CONN-SMD_XIAO_ESP32C3` | 1 | `C19189385` | \$4.26 |
| 1.3" SH1106 I2C OLED | — | 4-Pin I2C Module | 1 | — | \$3.17 |
| OLED 4-Pin Header | `J1` | `HDR-TH_4P-P2.54-V-M` | 1 | `C124378` | \$0.051 |
| TYPE-C-31-M-12 (USB-C Port) | `USBC1` | `USB-C_SMD-TYPE-C-31-M-12_1` | 1 | `C165948` | \$0.189 |
| CH224K (USB-C PD Sink) | `U1` | `ESSOP-10` | 1 | `C970725` | \$0.430 |
| SMBJ24A-E3/52 (TVS Diode) | `D1` | `SMB` | 1 | `C435936` | \$0.127 |
| TPS54302DDCR (5V Buck) | `U2` | `TSOT-23-6` | 1 | `C316459` | \$0.252 |
| TPS54302DDCR (Variable Buck) | `U3` | `SOT-23-6` | 1 | `C311983` | \$0.252 |
| MCP4725A0T-E/CH (12-bit DAC) | `U4` | `SOT-23-6` | 1 | `C144198` | \$0.971 |
| INA226AIDGST (Current Monitor) | `U12` | `VSSOP-10` | 1 | `C2653870` | \$0.842 |
| AO4407A (P-Channel MOSFET) | `Q1` | `SOP-8` | 1 | `C7379957` | \$0.132 |
| MMBT3904T-MS (NPN Transistor) | `U5` | `SOT-523-3` | 1 | `C2914427` | \$0.020 |
| BZT52C12V (12V Zener Diode) | `U10` | `SOD-123` | 1 | `C5182293` | \$0.018 |
| PEC11R-4215F-S0024 (Encoder) | `SW1` | `SW-TH_5P` | 1 | `C143790` | \$2.357 |
| Tactile Pushbutton (6x6mm) | `KEY1` | `SW-SMD_4P` | 1 | `C9900003768` | \$0.44 |
| Red LED (0603) | `LED1` | `LED0603_RED` | 1 | `C72044` | \$0.021 |
| 10uH Inductor | `L1, L2` | `10UH INDUCTOR` | 2 | `C27938` | \$0.33 |
| 10MΩ Shunt Resistor (`MC101821005J`) | `R11` | `RES-SMD_L6.4-W6.4` | 1 | `C4252885` | \$1.529 |
| 4mm Banana Jacks (V+ & V-) | `U9, U13` | `BANANA JACK 4MM` | 2 | — | \$2.00 |
| 0.1uF Capacitor | `C1, C3, C9, C10, C13, C14, C15` | `1206` | 7 | `311-1251-1-ND` | \$0.11 |
| 10uF Capacitor | `C2` | `1206` | 1 | `311-1251-1-ND` | \$0.27 |
| 22uF Capacitor | `C11, C12` | `1206` | 2 | `311-1251-1-ND` | \$0.11 |
| 1uF Capacitor | `C4` | `C0805` | 1 | — | \$0.03 |
| 0.1uF Capacitor | `C5` | `C0805` | 1 | — | \$0.01 |
| 10uF 50V Capacitor | `C6` | `C0805` | 1 | — | \$0.03 |
| 22uF Capacitor | `C7, C8` | `C0805` | 2 | — | \$0.11 |
| 4.7k Resistor | `R1, R13` | `R1210` | 2 | — | \$0.04 |
| 1k Resistor | `R2, R3` | `R1210` | 2 | — | \$0.04 |
| 100k Resistor | `R4, R7, R10` | `R1210` | 3 | — | \$0.06 |
| 13.7k Resistor | `R5` | `R1210` | 1 | — | \$0.02 |
| 10k Resistor | `R6, R12, R14, R15, R16` | `R1210` | 5 | — | \$0.02 |
| 4.12k Resistor | `R8` | `R1210` | 1 | — | \$0.02 |
| 22k Resistor | `R9` | `R1210` | 1 | — | \$0.02 |
| M3 Screws & 3D-Printed Case | — | PLA / PETG | 1 set | Self sourced | \$0.00 |
