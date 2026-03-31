import sys

# key C = lane 0, key B = lane 1, key Bb = lane 2, key A = lane 3, key G = candy note
LANE_MAP = {
    'C': 0,
    'B': 1,
    'Bb': 2,
    'A': 3,
}

CANDY_NOTE = 'G'

def parse_note_name(note_str):

    note_str = note_str.strip()
    if note_str[:2] in ('Bb', 'Eb', 'Ab', 'Db', 'Gb'):
        name = note_str[:2]
    else:
        name = note_str[0]
    return name

def convert(input_file, output_file):
    with open(input_file, 'r') as f:
        lines = f.readlines()

    results = []

    for line in lines:
        line = line.strip()
        if not line or line.startswith('#'):
            continue

        try:
            comma_idx = line.index(',')
            timestamp = float(line[:comma_idx].strip())

            rest = line[comma_idx + 1:].strip()
            note_token = rest.split()[0]

            note_name = parse_note_name(note_token)

            if note_name == CANDY_NOTE:
                results.append((timestamp, 'K'))
            elif note_name in LANE_MAP:
                lane = LANE_MAP[note_name]
                results.append((timestamp, 'L', lane))

        except (ValueError, IndexError) as e:
            print(f"Skipping line (parse error): {line} — {e}")
            continue

    results.sort(key=lambda x: x[0])

    with open(output_file, 'w') as f:
        f.write("# lane notes: lane, hittime\n")
        f.write("# candy notes: x, y, hittime\n\n")

        for entry in results:
            timestamp = entry[0]
            kind = entry[1]

            if kind == 'L':
                lane = entry[2]
                f.write(f"L {lane} {timestamp:.4f}\n")
            elif kind == 'K':
                f.write(f"K X Y {timestamp:.4f}\n")

    print(f"Done — written to {output_file}")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Usage: python convert.py input.txt output.lbdm")
        sys.exit(1)

    convert(sys.argv[1], sys.argv[2])