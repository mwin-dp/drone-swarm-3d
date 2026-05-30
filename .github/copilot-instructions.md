# Drone Swarm Simulation

**Real-time 3D visualization of multi-agent swarm dynamics with leader-follower control, network latency simulation, and dynamic formation changes.**

## Build & Compile

### Quick build
```bash
clang -std=c99 -Wall -Wextra -lm -lSDL2 *.c -o swarm
```

### Run
```bash
./swarm
```

**Dependencies**: SDL2 (graphics), libm (math).  
**Install SDL2 (macOS)**: `brew install sdl2`  
**Install SDL2 (Ubuntu)**: `apt-get install libsdl2-dev`

## Architecture

### Core Components

**Drone** (`drone.h`, `drone.c`)  
- Represents a single agent with 3D position/velocity
- Each drone has **per-axis PID controllers** for smooth trajectory tracking
- Drone state: `position` (Vec3), `velocity` (Vec3), `pid_x`/`pid_y`/`pid_z` (PID structs)

**Swarm Control** (`swarm.c`, `swarm.h`)  
- **Leader-Follower Model**: Drone 0 is the leader (hard-coded path: circular + helical motion)
- **Follower Coordination**: Drones 1-N follow the leader while maintaining formation
- **Formation Types** (switched every 10 sim seconds):
  - `FORMATION_CIRCLE`: Drones arranged in concentric circle around leader
  - `FORMATION_LINE`: Single-line formation along X-axis
  - `FORMATION_V`: V-shaped formation (wedge)
  - `FORMATION_GRID`: Rectangular grid
- **Obstacle Avoidance**: 3 fixed spherical obstacles; followers repel when within activation radius
- **Physics**: Position integrated via velocity; speed clamped to `MAX_SPEED (3.0)`

**Network Simulation** (`comm.c`, `comm.h`)  
- **Realistic Latency**: Leader position broadcasts with randomized delay (50-250ms)
- **Packet Loss**: 15% loss rate simulated by dropping packets probabilistically
- **Velocity Estimation**: Followers estimate leader velocity from two consecutive packets, enabling predictive control
- **Prediction Lookahead**: 0.2 second prediction window to compensate for latency

**Vector Math** (`vector.c`, `vector.h`)  
- Utility functions: `vec_add`, `vec_sub`, `vec_scale`, `vec_limit`, `vec_length`
- Used throughout swarm dynamics and rendering

**Rendering** (`renderer.c`, `renderer.h`)  
- SDL2-based 2D isometric-style projection of 3D positions
- Draws drones (colored circles), velocity vectors (arrows), obstacles (circles)

**PID Control** (`pid.c`, `pid.h`)  
- Per-axis tuned PID loops: `kp=0.12`, `ki=0.0008`, `kd=0.04`
- Converts target position → velocity command for each drone

### Data Flow (Per Frame)

```
main loop:
  1. update_swarm()
     ├─ network_update() — deliver queued packets, estimate leader velocity
     ├─ Leader moves on hard-coded trajectory
     ├─ broadcast_leader() — add leader position to network queue
     ├─ For each follower:
     │  ├─ Get predicted leader position (network.leader_position + velocity * lookahead)
     │  ├─ Compute formation offset from leader
     │  ├─ PID control → velocity command
     │  ├─ Obstacle avoidance — repel if too close
     │  ├─ Clamp velocity, integrate position
     └─ (repeat swarm update every 0.02 seconds)
  2. renderer_draw() — project drones to screen, render
  3. SDL_Delay(16ms) — maintain ~60 FPS
```

## Key Tuning Parameters

Located in source files (not centralized config):

| Parameter | File | Purpose |
|-----------|------|---------|
| `NUM_DRONES` | `main.c:15` | Swarm size (currently 13) |
| `MAX_SPEED` | `swarm.c:8` | Velocity saturation (3.0) |
| `DT` | `swarm.c:9` | Physics timestep (0.1) |
| `kp, ki, kd` | `main.c:64-66` | PID gains per axis |
| `LATENCY_MIN/MAX` | `comm.c:5-6` | Network delay range (50-250ms) |
| `PACKET_LOSS_RATE` | `comm.c:7` | Dropout probability (0.15) |
| `PREDICTION_LOOKAHEAD` | `comm.c:9` | Velocity extrapolation window (0.2s) |
| Formation radii | `swarm.c:39-84` | Spacing geometry per formation type |

To tune: Edit numeric constants in source, recompile with `clang` command above.

## Code Patterns & Conventions

**Obstacles** — Static array of 3 fixed spheres:
```c
Obstacle obstacles[NUM_OBSTACLES] = {
    {{200, 0, 0}, 80},      // position, radius
    {{-200, 100, 0}, 70},
    {{0, -200, 50}, 90}
};
```

**Formation Generator** — Functions return offset vector from leader for drone `i` out of `count`:
```c
Vec3 formation_circle(int i, int count) { ... }  // used in get_formation_offset()
```

**Network Queue** — FIFO packet ring buffer:
- `MAX_QUEUE = 128` packets max in flight
- Packets become "valid" after delivery time elapsed
- `network_update()` processes valid packets, compacts invalid ones

**PID Struct** — Stores gains + state:
```c
typedef struct {
    double kp, ki, kd;      // coefficients
    double integral;        // accumulated error
    double prev_error;      // for D term
} PID;
```

## Testing & Debugging

**Visual validation**:
1. Run `./swarm` — observe drones form a circle around the leader
2. After ~10 seconds: formation rotates to line
3. After ~20 seconds: V-shape; then grid
4. Verify drones avoid the 3 gray obstacles
5. Close window or press Ctrl+C

**Network simulation effects**:
- Reduce `PREDICTION_LOOKAHEAD` to see lag increase (followers chase further behind)
- Increase `PACKET_LOSS_RATE` to see instability (followers lose leader for longer)

**PID tuning**:
- Increase `kp` → tighter tracking, potential oscillation
- Increase `kd` → damping, reduces overshoot
- Increase `ki` → corrects steady-state error
- If swarm circles the target, check `kd` vs `kp` ratio

**Recompile after changes**:
```bash
clang -std=c99 -Wall -Wextra -lm -lSDL2 *.c -o swarm && ./swarm
```

## File Organization

| File | Role |
|------|------|
| `main.c` | SDL init, main loop, drone array, PID tuning constants |
| `swarm.c` | Formation generators, swarm update, obstacle avoidance logic, network integration |
| `swarm.h` | Obstacle struct, update_swarm() declaration |
| `drone.h/c` | Drone struct definition (minimal) |
| `comm.c/h` | Packet queue, network simulation, velocity estimation |
| `pid.c/h` | PID math |
| `vector.c/h` | Vec3 arithmetic |
| `renderer.c/h` | SDL rendering, isometric projection |
| `config.h` | Unused (configuration lives in source) |

## Troubleshooting

**"undefined reference to SDL_*"**  
→ SDL2 not linked. Check `brew install sdl2` and recompile with `-lSDL2`.

**Drones clustered at origin, not moving**  
→ Check `network.leader_position` initialization (should be set by first broadcast). Verify `broadcast_leader()` is called in update loop.

**Drones moving erratically**  
→ PID gains may be too aggressive. Reduce `kp`, increase `kd`. Check for integer overflow in velocity math.

**Formation not changing**  
→ Verify `currentFormation` is updated by `update_formation()` and read by `get_formation_offset()`.
