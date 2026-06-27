import serial
import rtmidi

SERIAL_PORT = '/dev/cu.usbmodem1101'  # keep your port here
BAUD_RATE = 115200

midi_out = rtmidi.MidiOut()
available_ports = midi_out.get_ports()

iac_index = None
for i, port in enumerate(available_ports):
    if 'IAC' in port:
        iac_index = i
        break

if iac_index is None:
    print("ERROR: IAC Driver not found — check Audio MIDI Setup")
    exit()

midi_out.open_port(iac_index)
print(f"Connected to: {available_ports[iac_index]}")

ser = serial.Serial(SERIAL_PORT, BAUD_RATE)
print("Bridge running — press keys\n")

buf = []

while True:
    if ser.in_waiting > 0:
        b = ord(ser.read(1))

        if b >= 0x80:
            # Real-time single-byte messages — skip them, they cause misalignment
            if b in [0xF8, 0xFA, 0xFB, 0xFC, 0xFE, 0xFF]:
                continue
            # New status byte — start a fresh message
            buf = [b]
        else:
            # Data byte — append only if we have a status byte
            if len(buf) > 0:
                buf.append(b)

        # Send once we have a complete 3-byte message
        if len(buf) == 3:
            midi_out.send_message(buf)
            msg_type = buf[0] & 0xF0
            if msg_type == 0x90 and buf[2] > 0:
                print(f"Note ON:  note {buf[1]}, vel {buf[2]}")
            elif msg_type == 0x80 or (msg_type == 0x90 and buf[2] == 0):
                print(f"Note OFF: note {buf[1]}")
            else:
                print(f"MIDI msg: {buf}")
            buf = []