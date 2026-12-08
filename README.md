# OOP Lab 3 – The Car Station

## 1. Build
In MSYS2 UCRT64 / Git Bash:

```bash
g++ -std=c++17 -O2 -Wall -Wextra -Isrc src/*.cpp -o station.exe
```

Or run `make`.

## 2. Generate Cars (`cars.txt` and `stats.json` for `--seed 42 --chaos 5` are already included)
```bash
python3 generator.py --seed 42 --chaos 5 --format lines
```

## 3. Run
- Test the three generic queues: `./station.exe --test-queues`
- Run with valid stations: `./station.exe stations-good.conf`
- Run with broken config and limited capacities: `./station.exe stations-broken.conf`
