import serial
import csv
import time

PORT = 'COM7'      # Change to your actual COM port
BAUD = 115200
CSV_FILE = 'sensor_data.csv'

# Open serial connection
ser = serial.Serial(PORT, BAUD, timeout=1)
print(f"Connected to {PORT} at {BAUD} baud.")

# Open CSV for appending
with open(CSV_FILE, mode='a', newline='') as file:
    writer = csv.writer(file)

    # Write headers if the file is empty
    if file.tell() == 0:
        writer.writerow(['Timestamp', 'IR', 'RED', 'Temperature'])

    while True:
        try:
            line = ser.readline().decode('utf-8', errors='ignore').strip()
            if line and "IR:" in line and "RED:" in line and "Temp:" in line:
                print("Live:", line)  # ✅ Print live data

                # Parse the values
                parts = line.replace("IR:", "").replace("RED:", "").replace("Temp:", "").replace("°C", "").split(',')
                if len(parts) == 3:
                    ir = parts[0].strip()
                    red = parts[1].strip()
                    temp = parts[2].strip()
                    timestamp = time.strftime("%Y-%m-%d %H:%M:%S")
                    writer.writerow([timestamp, ir, red, temp])
                    file.flush()  # Save immediately

        except KeyboardInterrupt:
            print("\nStopped by user.")
            break
        except Exception as e:
            print("Error:", e)
