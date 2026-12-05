import path from "node:path";
import { promises as fs } from "fs";
import { fileURLToPath } from "node:url";

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

const color_map = "roygbv";

function calculate_travel_distance(waypoints: string): number {
  let total_travel = 0;
  let color_pos = 0;

  for (const waypoint of waypoints) {
    if (waypoint === color_map[color_pos]) {
      total_travel += 6;
    } else {
      while (waypoint !== color_map[color_pos]) {
        total_travel += 1;
        color_pos = (color_pos + 1) % color_map.length;
      }
    }
  }
  return total_travel;
}

function find_max_distance(
  counter: Map<string, number>,
  position: number,
): string {
  let selected = "";
  let max_distance = -1;

  for (const [color, count] of counter) {
    if (count === 0) continue;

    const target = color_map.indexOf(color);
    const distance = (target - position + 6) % 6 || 6;

    if (distance > max_distance) {
      max_distance = distance;
      selected = color;
    }
  }
  return selected;
}

function sort_waypoints(waypoints: string): string {
  let result = "";
  let position = color_map.indexOf("r");
  const counter = new Map<string, number>();

  for (const color of waypoints) {
    counter.set(color, (counter.get(color) ?? 0) + 1);
  }

  while (result.length < waypoints.length) {
    const selected = find_max_distance(counter, position);

    result += selected.repeat(counter.get(selected)!);
    counter.set(selected, 0);
    position = color_map.indexOf(selected);
  }

  return result;
}

async function main() {
  let filePath = path.join(__dirname, "input");
  let inputFile = await fs.readFile(filePath, "utf-8");
  let waypoints = inputFile.trim();

  let part1 = calculate_travel_distance(waypoints);
  console.log(`Part 1: ${part1}`);

  waypoints = sort_waypoints(waypoints);
  let part2 = calculate_travel_distance(waypoints);
  console.log(`Part 2: ${part2}`);

  return 0;
}

main();
