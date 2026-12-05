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

async function main() {
  let filePath = path.join(__dirname, "input");
  let inputFile = await fs.readFile(filePath, "utf-8");
  let waypoints = inputFile.trim();

  let result = calculate_travel_distance(waypoints);
  console.log(`Final result: ${result}`);

  return 0;
}

main();
