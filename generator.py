#!/usr/bin/env python3
import argparse
import json
import random


def generate(seed: int, chaos: int, fmt: str):
    rng = random.Random(seed)
    valid_count = 30
    cars = []

    stats = {
        "SEED": seed,
        "TOTAL": valid_count + chaos,
        "REJECTED": chaos,
        "ELECTRIC": 0,
        "GAS": 0,
        "PEOPLE": 0,
        "ROBOTS": 0,
        "DINING": 0,
        "NOT_DINING": 0,
        "DINING_BY": {"PEOPLE": 0, "ROBOTS": 0},
        "CONSUMPTION": {"ELECTRIC": 0, "GAS": 0},
    }

    for car_id in range(1, valid_count + 1):
        car_type = rng.choice(["ELECTRIC", "GAS"])
        passengers = rng.choice(["PEOPLE", "ROBOTS"])
        is_dining = rng.choice([True, False])
        consumption = rng.randint(15, 45)

        stats[car_type] += 1
        stats[passengers] += 1
        if is_dining:
            stats["DINING"] += 1
            stats["DINING_BY"][passengers] += 1
        else:
            stats["NOT_DINING"] += 1
        stats["CONSUMPTION"][car_type] += consumption

        cars.append((car_id, f"{car_id} {car_type} {passengers} {'true' if is_dining else 'false'} {consumption}", {
            "id": car_id,
            "type": car_type,
            "passengers": passengers,
            "isDining": is_dining,
            "consumption": consumption,
        }))

    broken_templates = [
        lambda cid: f"{cid} HYDROGEN PEOPLE false 50",
        lambda cid: f"{cid} GAS null true 20",
        lambda cid: f"{cid} GAS ROBOTS true -31",
        lambda cid: f"{cid} ELECTRIC PEOPLE 16",
        lambda cid: f"{cid} ELECTRIC PEOPLE true lots",
    ]

    for idx in range(chaos):
        cid = valid_count + idx + 1
        line = broken_templates[idx % len(broken_templates)](cid)
        pos = rng.randint(0, len(cars))
        cars.insert(pos, (cid, line, None))

    if fmt == "lines":
        with open("cars.txt", "w", encoding="utf-8") as f:
            for _, line, _ in cars:
                f.write(line + "\n")
    else:
        with open("cars.json", "w", encoding="utf-8") as f:
            json.dump([obj for _, _, obj in cars if obj is not None], f, indent=2)

    with open("stats.json", "w", encoding="utf-8") as f:
        json.dump(stats, f, indent=2)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--chaos", type=int, default=5)
    parser.add_argument("--format", choices=["lines", "json"], default="lines")
    args = parser.parse_args()
    generate(args.seed, args.chaos, args.format)
