
#include <iostream>
#include <vector>
#include <string>
#include <array>
#include <deque>
#include <random>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <sstream>
#include <chrono>
#include <thread>
#include <cctype>

using namespace std;



//TERMINAL COLORS 
const string RESET   = "\033[0m";
const string RED     = "\033[91m";
const string GREEN   = "\033[92m";
const string YELLOW  = "\033[93m";
const string BLUE    = "\033[94m";
const string MAGENTA = "\033[95m";
const string CYAN    = "\033[96m";
const string WHITE   = "\033[97m";
const string GRAY    = "\033[90m";

const string BOLD    = "\033[1m";
const string DIM     = "\033[2m";

// GAME SETTINGS 
constexpr int SIZE = 10;

mt19937 rng(
    static_cast<unsigned int>(
        chrono::steady_clock::now().time_since_epoch().count()
    )
);

// DATA STRUCTURES

struct Ship
{
    string name;
    char symbol;
    int size;
    int hits = 0;
};

struct Board
{
    char grid[SIZE][SIZE];
    bool shots[SIZE][SIZE];
    vector<Ship> fleet;

    Board()
    {
        for (int r = 0; r < SIZE; r++)
        {
            for (int c = 0; c < SIZE; c++)
            {
                grid[r][c] = '.';
                shots[r][c] = false;
            }
        }
    }
};

struct Position
{
    int r;
    int c;
};

struct EnemyAI
{
    deque<Position> targets;
};

struct GameStats
{
    int playerHits = 0;
    int playerMisses = 0;
    int enemyHits = 0;
    int enemyMisses = 0;
    int scansUsed = 0;
    int turns = 0;
};

// UTILITY FUNCTIONS

void wait(int ms){
    this_thread::sleep_for(chrono::milliseconds(ms));
}

void clearScreen()
{
    cout<<"\033[2J\033[H";
}

void line(char ch = '=', int length = 65)
{
    cout << GRAY;

    for (int i = 0; i < length; i++)
        cout << ch;

    cout << RESET << "\n";
}

void pauseScreen()
{
    cout << "\n" << DIM << "Press ENTER to continue..." << RESET;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int randomInt(int low, int high)
{
    uniform_int_distribution<int> dist(low, high);
    return dist(rng);
}

string coordName(int r, int c)
{
    string result;
    result += char('A' + r);
    result += to_string(c + 1);
    return result;
}

bool validPosition(int r, int c)
{
    return r >= 0 && r < SIZE && c >= 0 && c < SIZE;
}

// GRAPHICS AND INTRO

void printLogo()
{
    cout << CYAN << BOLD;

    cout << R"(
     ____  ____   ___  _   _ _____
    |  _ \|  _ \ / _ \| \ | | ____|
    | | | | |_) | | | |  \| |  _|
    | |_| |  _ <| |_| | |\  | |___
    |____/|_| \_\\___/|_| \_|_____|

             C O M M A N D
    )";

    cout << RESET;
}

void loadingBar(string label)
{
    cout << "\n" << CYAN << label << RESET << "\n\n";

    cout << "  [";

    for (int i = 0; i < 30; i++)
    {
        cout << GREEN << "#" << RESET << flush;
        wait(22);
    }

    cout << "] " << GREEN << "100%" << RESET << "\n";
}

void radarAnimation()
{
    clearScreen();

    cout << CYAN << BOLD;
    cout << "\n          INITIALIZING RADAR SYSTEM\n\n";
    cout << RESET;

    const string frames[] = {
        "       . . . . . . . . .",
        "       . . . / . . . . .",
        "       . . /   . . . . .",
        "       . /     . . . . .",
        "       /       . . . . .",
        "      /        . . . . .",
        "     /         . . . . .",
        "    /          . . . . ."
    };

    for (int i = 0; i < 8; i++)
    {
        cout << "\033[5A";

        cout << GREEN << BOLD;

        for (int j = 0; j < 8; j++)
            cout << frames[(i + j) % 8] << "\n";

        cout << RESET;
        wait(110);
    }
}

void intro()
{
    clearScreen();

    cout << CYAN;
    cout << "\n\n";
    line('=', 65);

    printLogo();

    line('=', 65);

    cout << YELLOW << BOLD;
    cout << "\n        OPERATION SKY SHIELD\n";
    cout << RESET;

    cout << WHITE;
    cout << "\n        TACTICAL DRONE WARFARE SIMULATOR\n";
    cout << DIM << "        SINGLE PLAYER  |  STRATEGY  |  SURVIVAL\n";
    cout << RESET;

    cout << "\n";
    line('-', 65);

    cout << GREEN << "  SYSTEM STATUS : ONLINE\n";
    cout << GREEN << "  RADAR         : ACTIVE\n";
    cout << GREEN << "  SATELLITE LINK: ESTABLISHED\n";
    cout << GREEN << "  AI DEFENCE    : STANDBY\n";
    cout << RESET;

    line('-', 65);

    wait(400);

    loadingBar("  Establishing secure command connection...");
    wait(300);

    radarAnimation();

    clearScreen();

    cout << GREEN << BOLD;
    cout << "\n\n       ALL SYSTEMS OPERATIONAL\n";
    cout << RESET;

    wait(500);
}

// FLEET MANAGEMENT

vector<Ship> createFleet()
{
    return {
        {"STRIKER UAV", 'S', 5, 0},
        {"EYE RECON",   'E', 4, 0},
        {"RAVEN SCOUT", 'R', 3, 0},
        {"NIGHT OWL",   'N', 3, 0},
        {"SWIFT MICRO", 'M', 2, 0}
    };
}

bool canPlace(
    const Board& b,
    int r,
    int c,
    int length,
    char direction
)
{
    for (int i = 0; i < length; i++)
    {
        int nr = r;
        int nc = c;

        if (direction == 'H')
            nc += i;
        else
            nr += i;

        if (!validPosition(nr, nc))
            return false;

        if (b.grid[nr][nc] != '.')
            return false;
    }

    return true;
}

void placeShip(
    Board& b,
    int index,
    int r,
    int c,
    char direction
)
{
    Ship ship = b.fleet[index];

    for (int i = 0; i < ship.size; i++)
    {
        int nr = r;
        int nc = c;

        if (direction == 'H')
            nc += i;
        else
            nr += i;

        b.grid[nr][nc] = ship.symbol;
    }
}

void deployPlayerFleet(Board& b)
{
    b.fleet = createFleet();

    clearScreen();

    cout << CYAN << BOLD;
    cout << "\n       COMMAND CENTRE : FLEET DEPLOYMENT\n";
    cout << RESET;

    line();

    cout << WHITE;
    cout << "\nDeploy your five UAV units on the 10 x 10 battlefield.\n";
    cout << "Coordinates: A1 to J10\n";
    cout << "Orientation: H = Horizontal, V = Vertical\n";
    cout << RESET;

    for (int i = 0; i < static_cast<int>(b.fleet.size()); i++)
    {
        bool placed = false;

        while (!placed)
        {
            cout << "\n" << YELLOW << BOLD
                 << "UNIT " << i + 1 << " : "
                 << b.fleet[i].name
                 << RESET << "\n";

            cout << "Size: " << b.fleet[i].size << "\n";

            string coordinate;
            char direction;

            cout << "Enter deployment (example A1 H): ";

            cin >> coordinate >> direction;

            if (coordinate.size() < 2)
            {
                cout << RED << "Invalid coordinate.\n" << RESET;
                continue;
            }

            direction = static_cast<char>(
                toupper(static_cast<unsigned char>(direction))
            );

            char rowChar = static_cast<char>(
                toupper(static_cast<unsigned char>(coordinate[0]))
            );

            int r = rowChar - 'A';
            int c = -1;

            try
            {
                c = stoi(coordinate.substr(1)) - 1;
            }
            catch (...)
            {
                cout << RED << "Invalid coordinate.\n" << RESET;
                continue;
            }

            if (!validPosition(r, c) ||
                (direction != 'H' && direction != 'V'))
            {
                cout << RED << "Invalid position or direction.\n" << RESET;
                continue;
            }

            if (!canPlace(b, r, c, b.fleet[i].size, direction))
            {
                cout << RED
                     << "Deployment blocked. Choose another position.\n"
                     << RESET;
                continue;
            }

            placeShip(b, i, r, c, direction);

            placed = true;

            cout << GREEN << "  >> UNIT DEPLOYED SUCCESSFULLY\n"
                 << RESET;
        }

        clearScreen();

        cout << CYAN << BOLD;
        cout << "\n       FLEET DEPLOYMENT IN PROGRESS\n";
        cout << RESET;

        // Show the current player fleet during deployment.
        cout << "\n";
        line();

        cout << "  DEPLOYED UNITS: " << i + 1
             << " / " << b.fleet.size() << "\n";

        line();

        for (int j = 0; j <= i; j++)
        {
            cout << GREEN << "  [ONLINE] " << RESET
                 << b.fleet[j].name << "\n";
        }
    }

    cout << "\n" << GREEN << BOLD
         << "  ALL UAV UNITS DEPLOYED.\n"
         << RESET;

    wait(700);
}

void deployEnemyFleet(Board& b)
{
    b.fleet = createFleet();

    for (int i = 0; i < static_cast<int>(b.fleet.size()); i++)
    {
        bool placed = false;

        while (!placed)
        {
            int r = randomInt(0, SIZE - 1);
            int c = randomInt(0, SIZE - 1);

            char direction = randomInt(0, 1) == 0 ? 'H' : 'V';

            if (canPlace(b, r, c, b.fleet[i].size, direction))
            {
                placeShip(b, i, r, c, direction);
                placed = true;
            }
        }
    }
}

// BATTLEFIELD DISPLAY

void drawLegend()
{
    cout << "\n";
    cout << GREEN << "  [#] YOUR DRONE  " << RESET;
    cout << RED << " [X] HIT  " << RESET;
    cout << GRAY << " [o] MISS  " << RESET;
    cout << CYAN << " [.] UNKNOWN\n" << RESET;
}

void drawBoard(const Board& b, bool reveal)
{
    cout << "\n      ";

    for (int c = 1; c <= SIZE; c++)
        cout << setw(3) << c;

    cout << "\n";

    line('-', 43);

    for (int r = 0; r < SIZE; r++)
    {
        cout << "   " << CYAN << char('A' + r)
             << RESET << " |";

        for (int c = 0; c < SIZE; c++)
        {
            char symbol = b.grid[r][c];

            if (b.shots[r][c])
            {
                if (symbol == '.')
                {
                    cout << GRAY << " o " << RESET;
                }
                else
                {
                    cout << RED << BOLD << " X " << RESET;
                }
            }
            else if (reveal && symbol != '.')
            {
                cout << GREEN << BOLD << " # " << RESET;
            }
            else
            {
                cout << CYAN << " . " << RESET;
            }
        }

        cout << "|\n";
    }

    line('-', 43);
}

void drawBattlefield(const Board& player, const Board& enemy)
{
    clearScreen();

    cout << CYAN << BOLD;
    cout << "\n              LIVE TACTICAL DISPLAY\n";
    cout << RESET;

    line('=', 65);

    cout << "\n";
    cout << WHITE << BOLD;
    cout << "       YOUR AIRSPACE                 ENEMY AIRSPACE\n";
    cout << RESET;

    // The two grids are displayed vertically for reliable
    // rendering in narrow terminal windows.
    cout << GREEN << "\n  FRIENDLY FLEET\n" << RESET;
    drawBoard(player, true);

    cout << RED << "\n  HOSTILE SECTOR\n" << RESET;
    drawBoard(enemy, false);

    drawLegend();

    cout << "\n";
    line('=', 65);
}

// COMBAT SYSTEM
bool isDestroyed(const Board& b, char symbol)
{
    for (int r = 0; r < SIZE; r++)
    {
        for (int c = 0; c < SIZE; c++)
        {
            if (b.grid[r][c] == symbol && !b.shots[r][c])
                return false;
        }
    }

    return true;
}

bool fleetDestroyed(const Board& b)
{
    for (const auto& ship : b.fleet)
    {
        if (!isDestroyed(b, ship.symbol))
            return false;
    }

    return true;
}

string shipName(const Board& b, char symbol)
{
    for (const auto& ship : b.fleet)
    {
        if (ship.symbol == symbol)
            return ship.name;
    }

    return "UNKNOWN UNIT";
}

bool fireAt(
    Board& target,
    int r,
    int c,
    GameStats& stats,
    bool playerAttack
)
{
    if (!validPosition(r, c))
        return false;

    if (target.shots[r][c])
    {
        cout << YELLOW << "Sector already explored!\n" << RESET;
        return false;
    }

    target.shots[r][c] = true;

    if (target.grid[r][c] == '.')
    {
        cout << GRAY << "\n  >> TARGET NOT FOUND : MISS\n"
             << RESET;

        if (playerAttack)
            stats.playerMisses++;
        else
            stats.enemyMisses++;

        return true;
    }

    char symbol = target.grid[r][c];

    cout << RED << BOLD;
    cout << "\n  >> DIRECT IMPACT CONFIRMED : HIT!\n";
    cout << RESET;

    cout << YELLOW << "  >> UNIT IDENTIFIED : "
         << shipName(target, symbol) << "\n";
    cout << RESET;

    if (playerAttack)
        stats.playerHits++;
    else
        stats.enemyHits++;

    if (isDestroyed(target, symbol))
    {
        cout << MAGENTA << BOLD;
        cout << "\n  *** ENEMY DRONE DESTROYED ***\n";
        cout << RESET;
    }

    return true;
}

//ENEMY AI 
void addTarget(EnemyAI& ai, int r, int c, const Board& player)
{
    const int dr[] = {-1, 1, 0, 0};
    const int dc[] = {0, 0, -1, 1};

    for (int i = 0; i < 4; i++)
    {
        int nr = r + dr[i];
        int nc = c + dc[i];

        if (validPosition(nr, nc) && !player.shots[nr][nc])
        {
            bool exists = false;

            for (const auto& p : ai.targets)
            {
                if (p.r == nr && p.c == nc)
                    exists = true;
            }

            if (!exists)
                ai.targets.push_back({nr, nc});
        }
    }
}

Position chooseEnemyTarget(Board& player, EnemyAI& ai)
{
    while (!ai.targets.empty())
    {
        Position p = ai.targets.front();
        ai.targets.pop_front();

        if (!player.shots[p.r][p.c])
            return p;
    }

    while (true)
    {
        int r = randomInt(0, SIZE - 1);
        int c = randomInt(0, SIZE - 1);

        if (!player.shots[r][c])
            return {r, c};
    }
}

void enemyPhase(
    Board& player,
    EnemyAI& ai,
    GameStats& stats
)
{
    cout << "\n" << RED << BOLD;
    cout << "  [ HOSTILE AI TURN ]\n";
    cout << RESET;

    cout << DIM << "  Scanning friendly airspace...\n" << RESET;
    wait(500);

    Position p = chooseEnemyTarget(player, ai);

    cout << YELLOW << "  Enemy targeting sector "
         << coordName(p.r, p.c) << "...\n" << RESET;

    wait(450);

    char before = player.grid[p.r][p.c];

    bool result = fireAt(player, p.r, p.c, stats, false);

    if (result && before != '.')
        addTarget(ai, p.r, p.c, player);
}

// THERMAL SCAN
void thermalScan(const Board& enemy, GameStats& stats)
{
    clearScreen();

    cout << CYAN << BOLD;
    cout << "\n          THERMAL SCANNING SYSTEM\n";
    cout << RESET;

    line();

    string coordinate;

    cout << "\nEnter centre coordinate (example E5): ";
    cin >> coordinate;

    if (coordinate.size() < 2)
    {
        cout << RED << "Invalid coordinate.\n" << RESET;
        wait(800);
        return;
    }

    int r = toupper(static_cast<unsigned char>(coordinate[0])) - 'A';
    int c = -1;

    try
    {
        c = stoi(coordinate.substr(1)) - 1;
    }
    catch (...)
    {
        cout << RED << "Invalid coordinate.\n" << RESET;
        wait(800);
        return;
    }

    if (!validPosition(r, c))
    {
        cout << RED << "Invalid coordinate.\n" << RESET;
        wait(800);
        return;
    }

    cout << "\n" << GREEN << "  Initializing thermal array...\n"
         << RESET;

    wait(600);

    cout << CYAN << BOLD << "\n       THERMAL SCAN RESULT\n"
         << RESET;

    line('-', 40);

    int count = 0;

    for (int i = r - 1; i <= r + 1; i++)
    {
        for (int j = c - 1; j <= c + 1; j++)
        {
            if (validPosition(i, j) &&
                enemy.grid[i][j] != '.' &&
                !enemy.shots[i][j])
            {
                count++;
            }
        }
    }

    cout << "\n  Scan area: " << coordName(r, c) << "\n";

    cout << "  Region: 3 x 3 sectors\n";

    if (count == 0)
    {
        cout << GREEN << "\n  >> NO ACTIVE TARGETS DETECTED\n"
             << RESET;
    }
    else
    {
        cout << RED << "\n  >> THERMAL SIGNATURES DETECTED: "
             << count << "\n" << RESET;
    }

    cout << "\n" << DIM;
    cout << "  Note: Exact enemy locations remain hidden.\n";
    cout << RESET;

    stats.scansUsed++;

    line('-', 40);

    wait(1200);
}

//  STATUS DISPLAY
void showStatus(const Board& b, const GameStats& stats)
{
    clearScreen();

    cout << CYAN << BOLD;
    cout << "\n              FLEET STATUS REPORT\n";
    cout << RESET;

    line();

    for (const auto& ship : b.fleet)
    {
        int hits = 0;

        for (int r = 0; r < SIZE; r++)
        {
            for (int c = 0; c < SIZE; c++)
            {
                if (b.grid[r][c] == ship.symbol && b.shots[r][c])
                    hits++;
            }
        }

        string status;

        if (hits == ship.size)
            status = RED + "DESTROYED" + RESET;
        else if (hits > 0)
            status = YELLOW + "DAMAGED" + RESET;
        else
            status = GREEN + "OPERATIONAL" + RESET;

        cout << "\n  " << BOLD << left << setw(17)
             << ship.name << RESET;

        cout << " | " << hits << "/" << ship.size
             << " hits | " << status;
    }

    line();

    cout << "\n  ENEMY TARGETS HIT : " << stats.playerHits;
    cout << "\n  ENEMY TARGETS MISS: " << stats.playerMisses;
    cout << "\n  THERMAL SCANS     : " << stats.scansUsed;

    cout << "\n\n";

    pauseScreen();
}

//HELP SCREEN

void showHelp()
{
    clearScreen();

    cout << CYAN << BOLD;
    cout << "\n                MISSION BRIEFING\n";
    cout << RESET;

    line();

    cout << WHITE << BOLD << "\n  OBJECTIVE\n" << RESET;
    cout << "  Destroy all five hostile UAV units before your fleet\n";
    cout << "  is eliminated.\n";

    cout << WHITE << BOLD << "\n  COMMANDS\n" << RESET;
    cout << GREEN << "  1. ATTACK       " << RESET
         << "Fire at an enemy sector.\n";

    cout << CYAN << "  2. THERMAL SCAN " << RESET
         << "Detect enemy signatures in a 3x3 region.\n";

    cout << YELLOW << "  3. FLEET STATUS " << RESET
         << "Check friendly unit condition.\n";

    cout << MAGENTA << "  4. HELP         " << RESET
         << "View mission instructions.\n";

    cout << RED << "  5. EXIT         " << RESET
         << "Abort the mission.\n";

    cout << WHITE << BOLD << "\n  SYMBOLS\n" << RESET;
    cout << "  # = Friendly drone\n";
    cout << "  X = Hit\n";
    cout << "  o = Miss\n";
    cout << "  . = Unknown sector\n";

    line();

    pauseScreen();
}

//ATTACK INPUT

bool playerAttack(Board& enemy, GameStats& stats)
{
    string coordinate;

    cout << "\n" << YELLOW << BOLD;
    cout << "  ENTER TARGET COORDINATE: ";
    cout << RESET;

    cin >> coordinate;

    if (coordinate.size() < 2)
    {
        cout << RED << "Invalid coordinate.\n" << RESET;
        return false;
    }

    int r = toupper(static_cast<unsigned char>(coordinate[0])) - 'A';
    int c = -1;

    try
    {
        c = stoi(coordinate.substr(1)) - 1;
    }
    catch (...)
    {
        cout << RED << "Invalid coordinate.\n" << RESET;
        return false;
    }

    if (!validPosition(r, c))
    {
        cout << RED << "Coordinate outside battlefield.\n" << RESET;
        return false;
    }

    return fireAt(enemy, r, c, stats, true);
}

//MENU
void showHUD(const GameStats& stats)
{
    cout << "\n";

    line('=', 65);

    cout << CYAN << BOLD;
    cout << "  COMMAND HUD";
    cout << RESET;

    cout << "       TURN: " << stats.turns;

    cout << "       ";
    cout << GREEN << "HITS: " << stats.playerHits;
    cout << RESET << "\n";

    line('=', 65);
}

int commandMenu()
{
    cout << "\n";

    cout << GREEN << "  [1] " << RESET << "FIRE MISSILE / ATTACK\n";
    cout << CYAN << "  [2] " << RESET << "THERMAL SCAN\n";
    cout << YELLOW << "  [3] " << RESET << "FLEET STATUS\n";
    cout << MAGENTA << "  [4] " << RESET << "MISSION HELP\n";
    cout << RED << "  [5] " << RESET << "ABORT MISSION\n";

    cout << "\n  Select command: ";

    int choice;

    if (!(cin >> choice))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1;
    }

    return choice;
}

// -------------------- MISSION DEBRIEF -----------------------

void missionDebrief(
    bool won,
    const GameStats& stats
)
{
    clearScreen();

    cout << CYAN << BOLD;
    cout << "\n\n             MISSION DEBRIEF\n";
    cout << RESET;

    line('=', 65);

    if (won)
    {
        cout << GREEN << BOLD;
        cout << R"(
          __     ___ ____ _____ ___  _______   __
          \ \   / / |  _ \_   _/ _ \| ____\ \ / /
           \ \ / /  | |_) || || | | |  _|  \ V /
            \ V /   |  __/ | || |_| | |___  | |
             \_/    |_|    |_| \___/|_____| |_|
        )";
        cout << RESET;

        cout << GREEN << "\n          HOSTILE FLEET ELIMINATED\n" << RESET;
    }
    else
    {
        cout << RED << BOLD;
        cout << R"(
             MISSION FAILED
          FRIENDLY FLEET LOST
        )";
        cout << RESET;
    }

    line();

    cout << "\n  FINAL STATISTICS\n\n";

    cout << "  Total turns       : " << stats.turns << "\n";
    cout << "  Enemy hits        : " << stats.playerHits << "\n";
    cout << "  Enemy misses      : " << stats.playerMisses << "\n";
    cout << "  Friendly hits     : " << stats.enemyHits << "\n";
    cout << "  Friendly misses   : " << stats.enemyMisses << "\n";
    cout << "  Thermal scans     : " << stats.scansUsed << "\n";

    int totalShots = stats.playerHits + stats.playerMisses;

    double accuracy = totalShots == 0
        ? 0.0
        : (100.0 * stats.playerHits / totalShots);

    cout << fixed << setprecision(1);

    cout << "  Attack accuracy   : " << accuracy << "%\n";

    line();

    cout << "\n  END OF TRANSMISSION.\n";
}

// MAIN FNC
int main()
{
    // Enable ANSI colours in modern Windows terminals.
    // Windows Terminal and VS Code terminal support these codes.

    intro();

    Board player;
    Board enemy;

    GameStats stats;
    EnemyAI ai;

    deployPlayerFleet(player);
    deployEnemyFleet(enemy);

    clearScreen();

    cout << GREEN << BOLD;
    cout << "\n\n       ALL UNITS READY FOR COMBAT\n";
    cout << RESET;

    cout << "\n  Hostile fleet detected in the northern sector.\n";
    cout << "  Commander, your mission starts NOW.\n";

    wait(1200);

    bool missionActive = true;
    bool playerWon = false;

    while (missionActive)
    {
        drawBattlefield(player, enemy);
        showHUD(stats);

        int choice = commandMenu();

        if (choice == 1)
        {
            bool validAttack = playerAttack(enemy, stats);

            if (!validAttack)
            {
                wait(700);
                continue;
            }

            stats.turns++;

            if (fleetDestroyed(enemy))
            {
                playerWon = true;
                missionActive = false;
                break;
            }

            wait(800);

            enemyPhase(player, ai, stats);

            if (fleetDestroyed(player))
            {
                playerWon = false;
                missionActive = false;
                break;
            }

            cout << "\n" << DIM;
            cout << "  Press ENTER for next combat cycle...";
            cout << RESET;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
        else if (choice == 2)
        {
            thermalScan(enemy, stats);

            // Scanning uses the player's turn.
            if (!fleetDestroyed(enemy))
            {
                enemyPhase(player, ai, stats);

                if (fleetDestroyed(player))
                {
                    playerWon = false;
                    missionActive = false;
                }
            }
        }
        else if (choice == 3)
        {
            showStatus(player, stats);
        }
        else if (choice == 4)
        {
            showHelp();
        }
        else if (choice == 5)
        {
            cout << RED << "\n  MISSION ABORTED BY COMMANDER.\n"
                 << RESET;

            missionActive = false;
            playerWon = false;
        }
        else
        {
            cout << RED << "\n  UNKNOWN COMMAND.\n" << RESET;
            wait(700);
        }
    }

    missionDebrief(playerWon, stats);

    cout << "\n";

    return 0;
}
