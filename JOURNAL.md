# Working Hours Total (21)

## 2026-11-29 - Sunday

### What I did : (Working Hours: 4 )
I did some research with the aid of ai to find sutable components to use for the pcb, then i revised and checked each datasheet to make sure each
component was vaiable, then i inserted the first section of the schematic which consists of the USB-C port, the CH224K (USB PD chip), the 
SMBJ24A diode to regulate voltage spikes.
Then, I started by connecting all the 20V VBuses together with a net, and the same for all grounds and the type-c shell pins to keep them
organized, then connected the cathode of the diode with the 20v bus and anode with GND, for the connections between the CH224K and the type-c port
VDD is connected to 20VBus with a 1k 0.5Watt resistor and a 1uf capasitor to smooth and drop the exess voltage, then a 10K resistor is connected
between the two VBuses on both components, CFG2 and CFG3 are unconnected per the datasheet same for DP,DM,DP1,DP2 and CFG1 is connected to ground
to set voltage to 20, PG is wired to an LED to show if the 20v calibration was sucessful, this was all in sheet1.
In sheet 2, it is dedicated to the 5V supply which steps down the 20V bus to power the XIAO ESP32-C3 and the logic side of the board. I started
by inserting the TPS54302 buck converter along with a 10uH inductor and the input, output, and feedback passives from the datasheet. Then, I
connected VIN to the 20V VBus net with a 10uF and a 0.1uF capacitor going to GND to filter out input noise, and tied the GND pin directly to
ground. For the EN pin, I left it unconnected per the datasheet since it has an internal pull-up that turns the regulator on automatically and
tying it to 20V would exceed its 7V limit. Next, I connected a 0.1uF capacitor directly between the BOOT and SW pins so the chip can drive its 
internal high-side switch, then wired SW to one side of the 10uH inductor to average the switching pulses into steady DC. The other side of the 
inductor was connected to the 5V net along with two 22uF capacitors to GND to smooth out the remaining voltage ripple. Finally, I wired the FB
 pin with a voltage divider made of a 100k resistor to the 5V net and a 13.7k resistor to GND to set the output right around 4.95V.

Sheet 1 :


<img width="700" height="668" alt="image" src="https://github.com/user-attachments/assets/40947769-8dfc-4d23-855c-9c3b5b9461e4" />


Sheet 2 :


<img width="607" height="362" alt="image" src="https://github.com/user-attachments/assets/d2a3cf4e-5280-4dda-b8eb-020475f9dc20" />


## 2026-12-2 - Wednesday

### What I did : (Working Hours: 4 )

In sheet 3, the high-side cutoff switch and the variable buck converter that adjusts the output voltage are shown. I first placed the AO4407A
P-channel MOSFET, the MMBT3904 NPN transistor and the 12V BZT52C12 Zener diode to control the 20V rail from the XIAO. I connected the AO4407A 
source pins to VBus_20V with a 10k pull-up resistor and the Zener diode cathode. Then I wired the gate of the AO4407A to the anode of the Zener 
diode and through a 10k resistor to the collector of the MMBT3904. The base of the MMBT3904 is driven through a 10k resistor from PWR_SW_EN. The
emitter of the MMBT3904 goes to GND. Next I routed the drain pins of the AO4407A to VBUS_SW so that the second TPS54302 buck converter can be 
fed. I added a 10uF and a 0.1uF input capacitor to GND. I put a 0.1uF bootstrap capacitor between BOOT and SW. The SW pin is then connected 
through a 10uH inductor to the VOUT_RAW net. Two 22uF output capacitors are tied to GND. A 100k pull-down resistor on BUCK_EN keeps the converter
off while the microcontroller boots. Finally I mounted the MCP4725 I2C DAC, powered it from 3V3 and tied its A0 pin to GND. I connected the SDA 
and SCL pins of the MCP4725 to the shared I2C bus. I wired VOUT through a resistor into the TPS54302 FB node. I added a 100k resistor between the 
FB node and VOUT_RAW and a 4.12k resistor to GND, so that the output voltage can be controlled digitally.

Sheet 3 :

<img width="1142" height="631" alt="image" src="https://github.com/user-attachments/assets/5b73e9c9-fc68-4759-926a-d6989f75105d" />


## 2026-12-3 - Thursday

### What I did : (Working Hours: 3.5 )

On sheet 4, I put together the part that watches current and voltage. It uses the INA226 sensor and a 10mΩ shunt resistor. I placed the 10mΩ 
shunt between VOUT_RAW and VOUT_OUT, so all the output current runs through it. Then I hooked IN+ to VOUT_RAW and IN- to VOUT_OUT to read the 
voltage drop across the shunt. I also connected VBUS to VOUT_OUT to read the output voltage. I tied A0 and A1 to GND to set the I2C address. I 
added a decoupling capacitor on VS to GND. SDA and SCL go to the I2C bus.. I wired a 10k pull-up resistor to 3V3 on the INA_ALERT pin for 
over-current protection.
On sheet 5, I finished the schematic for the microcontroller and the user interface. It is built around the XIAO ESP32-C3. I connected VBus_5V to 
the 5V pin to power the XIAO. Its 3V3 pin supplies the 3.3V logic rail. I marked all the bottom debug and battery pads as no-connect. I wired D4 
and D5 to I2C_SDA. I2c_scl with 4.7k pull-up resistors to 3V3, so the DAC, INA226 and OLED all share the same bus. Then I connected 
BUCK_EN, PWR_SW_EN and INA_ALERT to D1, D2 and D3. I wired the PEC11R rotary encoder to D6, D7 and D10 with 0.1uF debounce capacitors to GND. I 
added the output toggle pushbutton on D8 with a 10k pull-up resistor to 3V3. Finally, I connected VOUT_OUT and GND to the negative 4mm banana 
jack connectors.

Sheet 4 :


<img width="583" height="345" alt="image" src="https://github.com/user-attachments/assets/4ddda21c-a312-4eae-bd16-b1f8bcfbffa9" />


Sheet 5 :


<img width="687" height="582" alt="image" src="https://github.com/user-attachments/assets/cb6034e3-585c-40bb-ad48-5e24470cd4fe" />


## 2026-12-4 - Friday

### What I did : (Working Hours: 2 )

in every sheet there was an error where instead of having the green X that's built into easyeda that signifies no connection i had created an NC
net which would have created issues when working on the PCB so, I changed them to use the built in green X, and today was the day i made the GitHub
repo so, the previous images are the latest. for to day i decided to create the layout of the board i placed each component according to the 
schematic and of course there will be changes when making the traces but this is the general shape i want.

PCB I1 : 


<img width="830" height="570" alt="image" src="https://github.com/user-attachments/assets/0db78b8c-e374-4316-b4ee-a4c6d2eceda4" />


#### (this was done in another session) : (Working Hours: 4 )

I connected every trace by first connecting first the power traces (1.5mm thickness) to make sure they don't have any vias then, i connected the 
regular connections using vias only when needed and after connecting these regular lines (0.254mm thickness), I created the copper area for the GND
connections, then all nests were checked in design manager and the copper area was changed accordingly to make all ground connections work.

PCB I2 : 


<img width="678" height="510" alt="image" src="https://github.com/user-attachments/assets/a58350a2-6c84-4d06-bcad-e54665c9e56f" />


PCB layer 2 : 


<img width="710" height="540" alt="image" src="https://github.com/user-attachments/assets/a5335fd2-b2f0-4483-9aa0-dc6779d172c0" />


PCB 3D : 


<img width="968" height="627" alt="image" src="https://github.com/user-attachments/assets/fa56c2d0-64bd-4c40-8f65-c6953e4eebba" />


#### (this was done in another session) : (Working Hours: 3.5 )

i designed the enclosure for the PCB, with a stand to separate it from the base of the enclosure with a height of 7.5mm and the enclosure
itself has a thickness of 2mm and cutouts for each component, with the design of the PCB put in an assembly to make those cutouts it was annoying
to create the step for the PCB from easyeda but i got there.

3D Enclosure img1 : 


<img width="1185" height="780" alt="image" src="https://github.com/user-attachments/assets/d3263d43-5d88-4de4-873f-787595ec4298" />


3D Enclosure img2 : 


<img width="1091" height="767" alt="image" src="https://github.com/user-attachments/assets/71acd39e-6341-442e-b477-9973cf3ee787" />


(firmware session) : (Working Hours: 2 )

Today I wrote the Arduino code for the XIAO ESP32-C3 so it can run the power supply. I began by listing all the pins from sheet 5
I made sure BUCK_EN and PWR_SW_EN are set to LOW right when it starts up. That way the output stays off when the board turns on. Next I used the Adafruit
MCP4725 library to drive the DAC. I added the resistor math from sheet 3. So turning the encoder changes the target voltage the right way
even though a higher DAC voltage lowers the buck output. For the INA226, I wrote Wire.h read and write functions to get the live output voltage
and current from the 10mΩ shunt. I also set up its alert register with an interrupt on D3. So if there is a short or the current goes over the limit,
the ESP32 cuts power to both the buck and the MOSFET switch away. Last, I added the SH1106 OLED screen code to show the status, live
voltage, live current and setpoints. The encoder button switches between changing the voltage or the current limit and the main button toggles
the output on and off.
