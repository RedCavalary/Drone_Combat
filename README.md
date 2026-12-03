# DRONE COMMAND: Operation Sky Shield

A terminal-based, turn-based drone warfare strategy game written in
**C++17**. Deploy your UAV fleet on a 10×10 battlefield, locate hostile
units, and eliminate the enemy fleet before your own units are
destroyed.

> **Disclaimer:** This is a fictional strategy game. Drone combat,
> radar, thermal scanning, and missile strikes are simulated game
> mechanics. The program does not control real drones or hardware.

## Features

-   ANSI-coloured command-centre interface and startup animation
-   10×10 battlefield with manual fleet deployment
-   Five drone classes with different sizes
-   Turn-based player-versus-computer combat
-   Enemy AI that investigates nearby sectors after a hit
-   Thermal scan of a selected 3×3 region
-   Fleet status and mission statistics
-   Mission debrief with attack accuracy

## Screenshots

The following are **illustrative interface previews** created to show
the intended presentation of the game. They are not direct screenshots
captured from running the C++ executable.

### Startup screen

![Startup screen](screenshots/01_startup.png)

### Fleet deployment

![Fleet deployment](screenshots/02_deployment.png)

### Battlefield

![Battlefield](screenshots/03_battlefield.png)

### Thermal scan

![Thermal scan](screenshots/04_thermal_scan.png)

### Mission debrief

![Mission debrief](screenshots/05_mission_debrief.png)

## Fleet specifications

  Drone          Symbol    Length
  ------------- -------- --------
  STRIKER UAV     `S`           5
  EYE RECON       `E`           4
  RAVEN SCOUT     `R`           3
  NIGHT OWL       `N`           3
  SWIFT MICRO     `M`           2

## Requirements

-   Windows 10/11 recommended
-   C++17-compatible compiler (MinGW-w64/GCC recommended)
-   Windows Terminal or VS Code integrated terminal for ANSI colours
-   No third-party libraries required; the game uses the C++ standard
    library

## Build and run

Open PowerShell in the project directory and compile:

``` powershell
g++ -std=c++17 -O2 -Wall -Wextra drone.cpp -o drone_command.exe
```

Run:

``` powershell
.\drone_command.exe
```

## How to play

### Fleet deployment

For each drone, enter a starting coordinate and orientation:

``` text
A1 H
C4 V
F2 H
```

-   Rows: `A` through `J`
-   Columns: `1` through `10`
-   `H`: horizontal placement (across columns)
-   `V`: vertical placement (down rows)

Units cannot overlap or extend outside the grid.

### Commands

    Key Command        Description
  ----- -------------- ---------------------------------------
    `1` Attack         Fire at an enemy coordinate
    `2` Thermal scan   Count unhit enemy cells in a 3×3 area
    `3` Fleet status   Inspect friendly unit condition
    `4` Help           Display mission instructions
    `5` Abort          End the current mission

### Battlefield symbols

   Symbol  Meaning
  -------- ------------------------------
    `#`    Friendly drone
    `X`    Hit
    `o`    Miss
    `.`    Unknown or unexplored sector

### Thermal scan

Enter a coordinate such as `E5`. The scanner checks the surrounding 3×3
area and reports the number of unhit enemy cells found. It does not
reveal their exact positions. Scanning uses a turn, allowing the enemy
to respond.

### Winning and losing

-   **Victory:** Destroy all five enemy units.
-   **Defeat:** All five friendly units are destroyed.

## Enemy AI

The computer initially chooses unexplored sectors at random. After a
hit, it queues neighbouring unexplored sectors and investigates them,
creating a simple hunt behaviour.

## Project structure

``` text
Drone_Combat/
├── drone.cpp
├── README.md
├── LICENSE
└── screenshots/
    ├── 01_startup.png
    ├── 02_deployment.png
    ├── 03_battlefield.png
    ├── 04_thermal_scan.png
    └── 05_mission_debrief.png
```

## Limitations

-   Single-player, turn-based terminal game
-   Fixed 10×10 battlefield and one computer opponent
-   No multiplayer, persistent leaderboard, real-world maps, or hardware
    integration
-   Text and ANSI-colour interface; not a 3D drone simulator

## Possible future improvements

-   Difficulty levels and improved enemy search
-   Additional drone abilities and mission scenarios
-   Persistent high scores and mission history
-   Enhanced radar animation and combat event log
-   Graphical interface or real-time simulation mode

## License

This project includes the repository's existing `LICENSE` file. Refer to
that file for the applicable license terms.
