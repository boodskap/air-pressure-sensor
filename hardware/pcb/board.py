"""Air pressure difference sensor board. It fills the radio's half of the case, up to the pressure sensor.
x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
b = Board("air_pressure", "Air pressure sensor board", date="2026-12-26",
          outline=[(-13.6, 41.7), (31.8, 41.7), (31.8, 70.7), (-13.6, 70.7)],
          radius=0.6, holes=[(-11.0, 43.9, 2.2), (29.2, 43.9, 2.2), (-11.0, 68.4, 2.2)],
          texts=[("+", -2.0, 46.3), ("-", 6.0, 44.9), ("1 = SCL", -10.2, 47.9, {"size": 0.8})] +
                [(t, -6.6, 53.6 + 2.5 * i, {"size": 0.8, "back": True}) for i, t in enumerate(("SCL", "VDD", "GND", "SDA"))],  # no room beside the socket on the front
          notes=["Pins as in air_pressure.ino: D0 powers the pressure sensor (HIGH = on), D6 SCL, D7 SDA.",
                 "The bare SDP810 has no pull-up resistors. R2 and R3 pull SCL and SDA up to its own supply, so nothing flows while it is off.",
                 "The socket J2 has the sensor's own pin order: 1 SCL, 2 VDD, 3 GND, 4 SDA."])
b.core(xiao=(3.4, 58.2), wio=(22.0, 58.2), rot=0, d0="SENSOR_VIN", d6="SCL", d7="SDA")
b.battery(plug=(1.4, 44.9), fet=(18.5, 65.4), res=(23.3, 65.4))
b.radio_caps(c10u=(18.5, 61.6), c100n=(23.3, 61.6))
B = "Pressure sensor (SDP810)"
b.jst("J2", "XH", 4, "SENSOR", {1: "SCL", 2: "SENSOR_VIN", 3: "GND", 4: "SDA"}, (-10.6, 53.6), 90, None, B)
b.res("R2", "10k", {1: "SENSOR_VIN", 2: "SCL"}, (18.5, 57.8), block=B)
b.res("R3", "10k", {1: "SENSOR_VIN", 2: "SDA"}, (23.3, 57.8), block=B)
b.cap("C3", "100nF", {1: "SENSOR_VIN", 2: "GND"}, (18.5, 54.0), block=B)
run(b)
