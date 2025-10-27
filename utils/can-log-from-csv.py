import pandas as pd
import struct
import time
from pathlib import Path

# File paths
csv_path = Path("gps_AIH.csv")
log_path = Path("./output/gps_AIH.log")

# Try to infer correct column names
df = pd.read_csv(csv_path, nrows=5)
columns = [c.strip() for c in df.columns]

# Attempt to find latitude/longitude columns
lat_col = next((c for c in columns if "lat" in c.lower()), None)
lon_col = next((c for c in columns if "lon" in c.lower()), None)
time_col = next((c for c in columns if "time" in c.lower()), None)
print(lat_col)
print(lon_col)
print(time_col)

if not lat_col or not lon_col:
    raise ValueError(f"Could not find latitude/longitude columns in {columns}")

CAN_ID = 0x94

def to_signed_32(value):
    value = int(float(value)*10000000)
    if value >= 2**31:
        value -= 2**32
    return value

# Read CSV again to get all rows
df = pd.read_csv(csv_path)

start_time = time.time()
with open(log_path, "w") as logfile:
    for _, row in df.iterrows():
        lat = to_signed_32(row[lat_col])
        lon = to_signed_32(row[lon_col])
        data = struct.pack(">ii", lat, lon)
        timestamp = start_time + row[time_col]
        logfile.write(f"({timestamp:.6f}) can0 {CAN_ID:03X}#{data.hex().upper()}\n")

