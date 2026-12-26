# Air Pressure Difference Sensor

A small battery sensor that you can print and build yourself. It measures the difference in air pressure between two hoses. That tells you when an air filter is clogged, whether a fan is running, and whether a clean room still keeps its overpressure.

| Closed | Inside, without lid and battery pack |
|---|---|
| ![The closed sensor with its two hose ports, marked plus and minus](docs/images/closed.png) | ![The case with the pressure sensor at the end wall and the radio](docs/images/inside.png) |

It is 96 × 77 × 24 mm with its hose ports.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

**Where it can help:** air handling in offices, hotels, malls and data centres; clean rooms in medicine, electronics and food making; hospitals and laboratories; dust collectors and paint shops, at the clean end of the system.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes. Companies are welcome to take it further: see [To make this a product](#to-make-this-a-product).

> [!CAUTION]
> **It must not be the alarm that keeps people safe.** Do not use it as the alarm of a fume hood, an isolation room or a gas extraction, and do not let it switch or stop a machine. It reads once a minute, waits some minutes before it warns, and a radio message can get lost. The sensor's maker also says that the part must not be used as a safety or emergency stop device. Keep the certified airflow alarm that such places need, and use this sensor beside it, to see a slow change early.

## What it does

- **Pressure difference** in pascals, every 15 minutes, up to 500 Pa in both directions.
- **Says when a filter is clogged.** It warns when the pressure has stayed above your limit for five minutes. The warning stays while the fan is off, and ends when a clean filter is in.
- **Says when a pressure is too low,** if you switch that on: a fan that stopped, or a room that lost its overpressure.
- **Runs for about a year on one charge,** by our calculation. The battery pack snaps out and charges from a standard USB charger and cable. [More below](#battery).
- **Uses the home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. You can switch later without opening it.

```mermaid
flowchart LR
  A[Air before the filter] -- hose + --> C[Pressure difference sensor]
  B[Air after the filter] -- hose − --> C
  C -- LoRa --> R[Home receiver]
  C -- LoRaWAN --> G[Gateway and network server]
  R -- Wi-Fi --> S[Boodskap]
  G --> S
```

## How it fits together

![Cutaway of the sensor on a wall above an air duct, with one hose before and one after the filter](docs/images/cutaway.png)

![Exploded view of the air pressure difference sensor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified, and the wires, screws, antenna and battery contacts are not drawn. The front of the duct is left out.

## Parts and cost

About **₹5,900** before delivery. More than half of it is the pressure sensor. Prices were in Indian shops' listings in December 2026, some without tax, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Sensirion **SDP810-500Pa** pressure difference sensor (element14, DigiKey, LionCircuits, Tanotis) | 2,800 to 4,000 |
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| Two resistors 10 kΩ and one ceramic capacitor 100 nF. The circuit board has its own | 10 (est.) |
| 2 m of soft silicone hose, 4 mm inside, about 7 mm outside | 100 (est.) |
| M2.5 × 8 mm screws: 3 pan head for the pack, 4 countersunk for the lid | 30 (est.) |
| Wall screws with plugs: two 4 mm pan head, two 3.5 mm countersunk. Four 3 mm self-tapping screws for the duct taps | 30 (est.) |
| About 75 g of PETG or ASA filament | 85 (est.) |
| Wire, heat-shrink tube, foam and mounting tape, epoxy | 150 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

For the small pressures between rooms, the **SDP810-125Pa** reads four times finer and costs about the same. The program finds out by itself which of the two it has. The SDP811 has another address and does not work with this program. Other pressure sensors do not either.

## Printing

> [!TIP]
> Measure the pressure sensor, the spring contacts, the charger board and the battery cell before you print. If yours differ, change `port_gap`, `port_z` and `neck_slot` for the sensor and `contact_l` and `contact_w` for the contacts in [`case.part.txt`](hardware/source/case.part.txt), and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). The pack is made for a cell of 50 × 34 × 10 mm and leaves about 2 mm above it, because these cells vary and swell a little with age. Do not press in a larger one.

Use PETG or ASA with 4 walls and 0.2 mm layers. Print the duct taps solid, with 6 walls, 100% infill and 0.12 mm layers. Nothing needs supports, and the files already lie the right way up. PLA is not a good choice, because the charger gets warm and the latch bends often.

| File in [`hardware/stl`](hardware/stl) | Copies |
|---|---|
| `case.stl`, `lid.stl` | 1 each |
| `duct_tap.stl` | 2 for a duct, none for a room |
| `pack_shell.stl`, `pack_cover.stl` | 1 each, and 1 more of each for a spare pack |

[`air_pressure_sensor_plate.3mf`](hardware/air_pressure_sensor_plate.3mf) holds all the parts together, and [`air_pressure_sensor.step`](hardware/air_pressure_sensor.step) is for changing them in a CAD program.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

There is also a [PDF to print](docs/wiring_diagram.pdf).

### First, cut one pin

**Do this before you join the XIAO and the radio board.** The radio board has a 10 kΩ resistor from D0 to 3V3. This sensor keeps D0 at 0 V while it sleeps, so with that pin connected the resistor would drain about 8 mAh a day.

1. Find D0 on the XIAO. It is the first pin on the left, with the USB socket at the top.
2. Cut that pin flush with its black strip, so that it cannot enter the radio board. If the pin strip is not soldered yet, pull that one pin out of it instead.
3. Solder the wire for the sensor's VDD to D0 on the XIAO itself. Leave its other end free for now.
4. Solder the battery lead to the BAT pads under the XIAO, because the radio board covers them. Then join the two boards.
5. Check with a meter, with no battery and no USB cable connected: measure the resistance between D0 and 3V3 on the XIAO. If it shows about 10 kΩ, D0 still touches the radio board. Take the boards apart and cut the pin shorter.

The sensor also works with the pin left in, so nothing but this check tells you about it, until the battery is empty months too early.

### Then, the wires

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads |
| Pressure sensor pin 1, SCL | D6 |
| Pressure sensor pin 2, VDD | D0, on the XIAO itself |
| Pressure sensor pin 3, GND | GND |
| Pressure sensor pin 4, SDA | D7 |
| Resistor 10 kΩ | between SCL and VDD |
| Resistor 10 kΩ | between SDA and VDD |
| Capacitor 100 nF | between VDD and GND, close to the sensor |

- **The bare sensor has no pull-up resistors,** so it does not answer without the two resistors. They go to VDD and not to 3V3. Otherwise current runs into the sensor while it is switched off.
- Find pin 1 in the maker's [data sheet](https://sensirion.com/products/catalog/SDP810-500Pa), and check it twice. A wrong order can destroy the sensor. Seen from outside, with the lid facing you, the pins behind the end wall run from − to +: SCL, VDD, GND, SDA.
- The pins are only 2 mm apart. Solder quickly with thin, soft wires, and cover each joint with heat-shrink tube. No flux, water or cleaner may get into the ports, so leave them closed with tape until the end.
- The radio board uses D1 to D5 and D8 to D10, so leave those free.

## Circuit board

The pictures of the board are [at the top of this page](#air-pressure-difference-sensor).

The board replaces the wiring above, and the D0 pin is not cut for it. The radio boards are the same bought ones, and the program does not change. You can still wire by hand instead: the case takes both.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/air_pressure_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

It is 45.4 × 29 mm and fills the case up to the pressure sensor. It also holds the two pull-up resistors and the capacitor. A transistor on it is meant to protect the XIAO from a reversed battery. The sensor stays a separate part, because its own ports take the hoses.

| In [`hardware/pcb`](hardware/pcb) | For |
|---|---|
| `air_pressure.kicad_pro`, `.kicad_sch`, `.kicad_pcb`, `lib` | Editing in KiCad 9 |
| [`fabrication/air_pressure_gerbers.zip`](hardware/pcb/fabrication/air_pressure_gerbers.zip) | The board maker: 2 layers, 1.6 mm thick, lead-free finish |
| [Parts list](hardware/pcb/fabrication/air_pressure_parts_list.csv) and [placement](hardware/pcb/fabrication/air_pressure_placement.csv) | Fitting the small parts. The shop numbers are left empty: choose the parts, and check each one's direction |
| [Schematic](hardware/pcb/fabrication/air_pressure_schematic.pdf) and [assembly drawing](hardware/pcb/fabrication/air_pressure_assembly_drawing.pdf) | Building and reviewing |

You also need two 1×7 pin rows (2.54 mm), a 2-pin JST PH lead for the battery, a 4-pin JST XH lead for the sensor, and three M2 × 5 mm screws. A longer screw can come through the case's floor.

1. Solder the small parts, or have the board maker do it: Q1, R1 to R3 and C1 to C3. They lie under the LoRa board. Then solder the two sockets, J1 and J2.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on, with these wires through the two inner holes marked + and −. Check that they touch nothing else. Solder its 14 pins and the two wires.
3. Solder the two pin rows for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. **Never plug it onto the XIAO directly here.** Fit the antenna.
4. Make the sensor's lead. J2 has the sensor's own order: 1 SCL, 2 VDD, 3 GND, 4 SDA. Pin 1 is at the end marked "1 = SCL", and all four names are on the back. Leave out the loose resistors and capacitor. **Measure each of the four wires from end to end before you plug it in.** Cut every pin under the board to 2 mm or less.
5. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
6. Power it from USB first, without the battery, and load the program. The USB socket faces the wall of the case, so do this before the board goes in.
7. Check the battery lead's plus and minus with a meter against the marks beside J1. Take USB off, and then plug the battery in.
8. In the case, three M2 screws hold the board, and its back edge rests on the ledge. The antenna goes along the outer wall, away from the board.

We could not confirm the height of the LoRa board's sockets (8.5 mm assumed), the thickness of the two radio boards or the length of their pins. Measure a kit before you order.

The 3D models of the standard parts in the pictures and the STEP file come from KiCad's library (CC BY-SA 4.0, with an exception for designs).

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**. The pressure sensor needs no library.
3. Open `firmware/air_pressure`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

A green light on the XIAO blinks once when it starts. Five red blinks mean that the radio was not found.

## Putting it together

These steps are for wiring by hand. With the [circuit board](#circuit-board), leave out the cut, and put the board in where step 3 has the radio.

First [cut the D0 pin and check it](#first-cut-one-pin). Then load the firmware and try everything on the table.

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
2. Lower the pressure sensor into its place from above, with its two ports in the slots of the end wall. The wall sits between the sensor's body and the collars of its ports, so it takes the pull of the hoses and not the wires.
3. Stick in the radio with mounting tape, between the round posts, with the antenna flat along the outer wall.
4. Solder everything as in the wiring diagram, and insulate every joint. The battery's wires go through the notch at the top of the inner wall.
5. Screw on the lid. Its two tabs close the slots over the ports. The **+** and **−** on it show which port is which.
6. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself. No screw or wire end may touch the cell.
7. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover.
8. Put the pack's two tabs into the slots, and press the other end down until it clicks.

## Where to put it

The higher pressure goes to **+**. If the reading is negative, the hoses are swapped.

| To watch | Hose to + | Hose to − | Settings to start with |
|---|---|---|---|
| A filter | before the filter | after the filter | `clogged_pa`: the limit that the filter's maker states |
| A clean room that is kept above its surroundings | in the clean room | in the room next to it | `clogged_pa` 0, `low_pa` 10 or your own rule |
| Whether a fan is running | the side it blows to | the side it draws from | `clogged_pa` 0, `low_pa` half of the normal reading |

**Our 250 Pa is only a starting value.** Filters differ a lot, so look up yours. European guidance for making sterile medicines (EU GMP Annex 1) speaks of at least 10 Pa between rooms of different grades. We read that in secondary sources, so check the rule that applies to you.

**On the wall**

- Mount it indoors, dry, and above the two tapping points, so that water in the hoses runs back and not into the sensor.
- Fix it with four screws. Take off the pack and the lid. Two 4 mm pan head screws, with heads under 5 mm high, go behind the pack, 32 mm apart. Two 3.5 mm countersunk screws go into the other half, 53.8 mm apart. Mounting tape alone is not enough here, because the hoses pull on the case.
- Keep the hoses short, and equally long if you can. Longer ones make the sensor read a little low: about 0.7% for 0.5 m of hose in all, 1.5% for 1 m and 5% for 3 m. No kinks, and nothing that squeezes them.
- Clip each hose to the wall within 10 cm of the case, so that a pull ends there.

**On a duct**

1. **Switch the fan off and lock it.** Look at what is behind the sheet before you drill: no cable, cooling coil, heater or filter. Wear gloves and glasses. The cut edge is sharp.
2. Drill a 4 mm hole into the **top** of the duct, about 10 cm before the filter, and another one about 10 cm behind it. Dust and water collect at the bottom. Take the burr off, and catch the chips: none may stay in the duct behind the filter.
3. Put a ring of closed-cell foam tape under each duct tap. Screw it on over the hole with two 3 mm self-tapping screws, 22 mm apart. Tighten them only until the foam is pressed flat.
4. Push the hoses over the taps and over the sensor's ports, about 7 mm deep. **Hold the case with the other hand.** To take a hose off, cut it open lengthwise and do not pull hard.
5. Switch the fan on, and feel or listen for leaks.

Do not drill into a duct that belongs to a fume hood, an isolation room, a kitchen hood, or a fire or smoke system. Ask the company that looks after it.

> [!WARNING]
> **A little air flows through this sensor,** about 0.04 litres a minute at 100 Pa and 0.1 at 500 Pa. The two hoses therefore join the two sides. Do not connect it to air with infectious, toxic, explosive or corrosive content. In dusty air put a small hose filter into each hose, the same in both, or the sensor clogs too.

## Check it

1. Pull both hoses off the duct taps and leave them open. After a minute the reading should be 0, give or take 0.5 Pa. If it is not, set `offset`: −3 takes off 0.3 Pa.
2. Blow **gently** across the end of the + hose from a distance, or lift its end with a little water in it: 10 mm of water height is about 98 Pa. Never let water reach the sensor, and never blow into the hose with your mouth closed around it.
3. With a new filter and the fan running, write the reading down. It is the figure to compare with later.
4. To test the warning, set `clogged_pa` below the present reading and `alarm_delay_min` to 1. Then set both back.
5. Pull one hose off and see what your receiver shows. That is how a fault with a hose will look.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The sensor has its own card there.
2. Open the card's settings to give it a name and to change how it works. The receiver can also warn when the pressure passes limits that you choose there.

| Name | Meaning |
|---|---|
| `pressure_difference_pa` | pressure at + minus pressure at −, in pascals |
| `clogged` | the filter needs changing |
| `alarm` | the pressure has been below `low_pa` for too long |
| `sensor_fault` | the pressure sensor did not answer three times in a row, so look at its wires. The pressure is then left out |
| `battery_mv`, `battery_low` | its battery |

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 900 | Time between reports. A warning is told at once |
| `clogged_pa` | 250 | The filter is clogged above this, in Pa. 0 switches it off |
| `low_pa` | 0 | Warns below this, in Pa. 0 switches it off |
| `alarm_delay_min` | 5 | How long either has to last before it warns |
| `offset` | 0 | Added to the reading, in tenths of a pascal |
| `height_m` | 0 | Your height above the sea in metres. In thin air the sensor reads low, about 10% in Bengaluru, and this corrects it |

`clogged` ends when the pressure has been 10% below the limit for the same delay with the fan running. A limit above the sensor's range warns at the end of the range.

Change them on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. Closing the Serial Monitor starts the sensor again.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"clogged_pa": 300}`. `{"link": "receiver"}` goes back to the home receiver.

## Battery

**Expected life: about a year on one charge.** This is a calculation and not a measurement. It takes about 4 mAh a day from about 1500 usable mAh. The pressure sensor takes about a quarter of that, because it has power for only half a second each minute. A weak radio link and a hot room shorten the life.

> [!IMPORTANT]
> This life needs [the cut at pin D0](#first-cut-one-pin). Without it the sensor takes about 12 mAh a day instead of 4, and one charge lasts only about four months.

There is no solar panel, because plant rooms are too dark for one. To charge:

1. Press the button at the pack's end toward the pack, and lift that end out. The sensor stays on the wall, and the hoses stay on.
2. Plug a standard USB cable and charger into the pack's USB-C socket. It takes two to three hours.
3. Tabs in first, then press the other end down until it clicks.

A second pack avoids the gap. The receiver says when the battery is low. It cannot show that the pack is charging: the light on the charger board does that.

> [!WARNING]
> - Charge where you can see it, on a hard surface, at room temperature. The charger gets warm, so keep its slots open.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Do not use a swollen, dented or unprotected cell.
> - Keep the pack and loose contacts away from small children. The magnets are dangerous if swallowed.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.

## Limits and cautions

- **Not a safety device.** [See above](#air-pressure-difference-sensor). Not for places with explosive gas or dust, and not for breathing or medical equipment.
- **A hose that fell off reads about 0,** like a fan that is off. If your fan always runs, set `low_pa`, so that this warns too. A blocked or kinked hose can also look normal. Look at the hoses whenever you change a filter.
- **A torn or missing filter lowers the pressure.** `clogged` does not notice that. Compare with the figure for a new filter.
- **Clogging depends on the airflow.** A fan that runs slower gives a lower pressure through the same dirty filter. With a fan of changing speed, compare only readings at the same speed.
- **Short changes are missed.** It reads for about half a second once a minute, so it does not see a door that opens for a moment.
- **Accuracy.** The sensor's maker states about 3% of the reading, plus 0.1 Pa at zero. Hoses add their own error. We have not measured it in this case.
- **A restart forgets.** The warnings start again from nothing after the battery pack was out, and need the full delay again.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules. Metal ducts and plant rooms weaken the radio, so try the place before you drill.

## Packaging

![The open box from above, with the air pressure difference sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 230 x 150 x 75 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

What is **untested**: everything on real hardware. That is the fit of the printed parts and of the pressure sensor in its wall, the latch and the contacts, the tightness of the hoses and duct taps, the radio's range, the battery life, the accuracy, and the warnings on a real filter.

The printed parts were only **simulated** on the computer, in PETG at 40 °C and for a short pull:

| Load | Estimated safety factor |
|---|---|
| 40 N (about 4 kg) on both hoses, away from the case | 2.8 |
| 20 N sideways at the hose ports | 2.0 |
| 20 N at the lid | 8 |
| 10 N sideways at the tip of a duct tap | 2.3 |

A poor print can break at these loads, as its layers may hold only a third as much. The first version of the end wall and of the duct tap was too weak in this simulation, so the wall got a thicker foot and a rib, and the tap a stouter neck. Repeated pulls, drops, hotter places, wear, wall plugs and mounting tape were not simulated. The battery pack and its latch are shared with our other indoor sensors. Print one pack first and try the latch, because its release was calculated and not tried.

What to **improve**:

- One circuit board with its own certified radio module, the pressure sensor soldered on and the charger, in place of the bought boards on [today's board](#circuit-board).
- An injection-moulded case with bulkhead hose fittings, and metal or moulded duct taps with a real gasket.
- A sensor without airflow through it, for contaminated air, and a version with a display and a local signal.
- A check that notices a hose that fell off or is blocked, and a warning when a filter is missing.
- An estimate of the days left until the filter is clogged, from the slope over weeks and the fan's speed.
- Calibration of each unit against a reference, with the result kept in the sensor and a yearly check.
- A battery pack with keyed contacts that cannot be shorted by a coin, a charger with a temperature sensor and a slower current, and a real fuel gauge.
- A key for each sensor instead of one for all, encryption on the home link, and signed updates.

**Standards and approvals** to look at with a test laboratory. This list is a starting point and not legal advice:

| Subject | Where to look |
|---|---|
| Radio in India | Equipment type approval from the WPC wing, for the 865 to 868 MHz band |
| Radio elsewhere | RED with EN 300 220 in Europe, FCC Part 15 in the USA, which uses another band |
| Battery | IS 16046 / IEC 62133-2 and India's BIS registration, UN 38.3 for transport |
| Electrical safety and EMC | IEC 62368-1, EN 301 489 |
| Materials and waste | RoHS, and India's e-waste and battery waste rules |
| Connected products | ETSI EN 303 645 for security, LoRaWAN certification by the LoRa Alliance |
| Accuracy claims | Calibration by an accredited laboratory, NABL in India |
| Clean rooms and medicine making | ISO 14644, EU GMP Annex 1, India's Schedule M: a monitoring system there has to be qualified, calibrated and documented as a whole |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/air_pressure`](firmware/air_pressure) | The program. `air_pressure.ino`, `pressure_logic.h` and `sdp_sensor.h` are about the pressure. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the circuit board in `pcb`, and the source of the 3D model in `source` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## Sources

- Sensirion, SDP8xx-Digital data sheet, version 1.1, and the engineering guide for the SDP series: ranges, accuracy, pins, airflow, hose errors and the warning about safety use.
- The current of the radio and the battery's own loss are estimates that all our sensors share.

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license too.
