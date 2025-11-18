import csv
import argparse

def convert_csv_to_canutils(input_file, output_file, can_interface):
    with open(input_file, newline="") as csvfile, open(output_file, "w") as outfile:
        reader = csv.DictReader(csvfile)

        for row in reader:
            # Convert timestamp (µs → seconds float)
            ts_us = int(row["Time Stamp"])
            ts_s = ts_us / 1_000_000.0

            # CAN ID
            can_id = row["ID"].lstrip("0") or "0"
            is_ext = row["Extended"].lower() == "true"
            direction = row["Dir"].lower()
            dlc = int(row["LEN"])

            # Collect data bytes
            data_bytes = [row[f"D{i}"] for i in range(1, dlc + 1)]
            data_str = "".join(data_bytes)

            # CAN frame formatting
            if is_ext:
                frame = f"{can_id}##{data_str}"
            else:
                frame = f"{can_id}#{data_str}"

            # Only include RX frames (optional)
            if direction != "rx":
                continue

            outfile.write(f"({ts_s:.6f}) {can_interface} {frame}\n")


def main():
    parser = argparse.ArgumentParser(
        description="Convert SavvyCAN CSV to can-utils canplayer format"
    )

    parser.add_argument(
        "-i", "--input",
        required=True,
        help="Path to SavvyCAN CSV input file"
    )

    parser.add_argument(
        "-o", "--output",
        required=True,
        help="Path to output can-utils log file"
    )

    parser.add_argument(
        "-c", "--can",
        default="can0",
        help="CAN interface name (default: can0)"
    )

    args = parser.parse_args()

    convert_csv_to_canutils(args.input, args.output, args.can)
    print(f"Conversion complete → {args.output}")


if __name__ == "__main__":
    main()
