// ============================================================================
//  CS1002 Programming Fundamentals - Semester Project: Pac-Man (SFML 3)
//  Team: Muhammad Murtaza (26L-2584) & Abdullah Ali Asif (26L-2518)
// ============================================================================
//
//  HOW TO READ THIS FILE  (only two kinds of markers exist)
//
//     1) NOT MY BUSINESS            -> already written (SFML / drawing / UI).
//                                      
//     2) >>> YOUR OWN CODE HERE <<< -> code inserted by team.
//
//  - THE ONLY 15 FUNCTIONS WE HAD TO WRITE  (all are near the
//  bottom of this file, under the big "OUR CODE" banner)
//
//     Feature 2  - loadMaze()
//     Feature 7  - startNewGame()
//     Feature 3  - movePlayer()
//     Feature 4  - eatPellet()
//     Feature 5  - moveGhosts(), activateBlueMode(), updateBlueTimer(),
//                  checkCollisions()
//     Feature 6  - loseLife(), resetPositions(), checkWinLose()
//     Feature 8  - saveGame(), loadGame(), clearSaveFile()
//     Bonus (+5) - buildDistanceMap()
//
//  Everything else in this file is "NOT MY BUSINESS."
//
//  FILES NEEDED in the project folder (next to main.cpp):
//     maze.txt   - first line "21 19", then the 21 maze rows (sample in the PDF)
//     arial.ttf  - any font (or it falls back to C:/Windows/Fonts/arial.ttf)
// ============================================================================

#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include <fstream>
#include <iostream>
#include <cstdlib>   
#include <ctime>     

using namespace std;

// ----------------------------------------------------------------------------
//  NOT MY BUSINESS: Constants (values come from the "Game values" table in the PDF)
// ----------------------------------------------------------------------------
const int   ROWS = 21;
const int   COLS = 19;
const float TILE = 30.f;                  // one cell = 30 x 30 pixels
const float HUD_HEIGHT = 50.f;            // HUD strip at the top of the window
const int   WINDOW_W = (int)(COLS * TILE);                    // 570
const int   WINDOW_H = (int)(ROWS * TILE + HUD_HEIGHT);       // 680
const int   FPS = 60;

const int PLAYER_SPEED_FRAMES = 8;        // player moves 1 cell every 8 frames
const int GHOST_SPEED_FRAMES = 10;       // ghost moves 1 cell every 10 frames
const int BLUE_SPEED_FRAMES = 16;       // blue ghost: 1 cell every 16 frames
const int BLUE_DURATION_FRAMES = 5 * FPS; // 5 seconds of blue time (300 frames)

const int START_LIVES = 3;
const int PELLET_POINTS = 10;
const int POWER_POINTS = 50;
const int GHOST_POINTS = 200;
const int NUM_GHOSTS = 4;

// Movement Directions: 
const int NONE = 0, UP = 1, DOWN = 2, LEFT = 3, RIGHT = 4;

// Game states:
const int MENU = 0, PLAYING = 1, GAME_OVER = 2;

// Menu options:
const int MENU_NEW_GAME = 0, MENU_CONTINUE = 1, MENU_EXIT = 2;
const int MENU_ITEMS = 3;

// ----------------------------------------------------------------------------
//  NOT MY BUSINESS: Global Variables. Think of them as the "memory" of the game.
// ----------------------------------------------------------------------------
char maze[ROWS][COLS];          // the maze. Symbols: # wall, - empty, . pellet, o power pellet
// (P and G cells become '-' after you read their positions)

int gameState = MENU;           // MENU / PLAYING / GAME_OVER
int menuChoice = MENU_NEW_GAME; // highlighted menu item (used only by the menu code)
bool noSavedGameMsg = false;    // menu code: true -> shows "No saved game"
bool mazeLoadError = false;     // menu code: true -> shows "maze.txt not found"
bool playerWon = false;         // YOU set this in checkWinLose(): true = "YOU WIN", false = "GAME OVER"

int score = 0;                  // shown in the HUD automatically
int lives = START_LIVES;        // shown in the HUD automatically
int pelletsLeft = 0;            // number of '.' AND 'o' still in the maze. When 0 -> win

// Player Data:
int playerRow = 0, playerCol = 0;           // current cell of the player
int playerStartRow = 0, playerStartCol = 0; // where the P was in the file
int playerDir = NONE;           // direction the player is moving in right now
int requestedDir = NONE;        // last direction key the player pressed (set by pre-written input code)
int playerFrameCounter = 0;     // for you: count frames until the next player step
int oldPlayerRow = 0, oldPlayerCol = 0;

// Ghosts Data: ghost number i is described by index i in every array
int ghostRow[NUM_GHOSTS], ghostCol[NUM_GHOSTS];             // current cells
int ghostDir[NUM_GHOSTS];                                   // current directions
int ghostStartRow[NUM_GHOSTS], ghostStartCol[NUM_GHOSTS];   // the G cells from the file
bool ghostBlue[NUM_GHOSTS];     // true = this ghost is blue (drawing code reads this to colour it)
int ghostFrameCounter = 0;      // for you: count frames until the next ghost step
int oldGhostRow[NUM_GHOSTS], oldGhostCol[NUM_GHOSTS];
int ghostTimer[NUM_GHOSTS];
int blueFramesLeft = 0;         // for you: frames of blue time remaining (0 = not blue)

// Bonus: distance map
int dist[ROWS][COLS];           // walking distance from every cell to the player
bool showDistanceMap = false;   // toggled with the M key (pre-written)

sf::Font gFont;                 // font used for all text (pre-written)

// ----------------------------------------------------------------------------
//  NOT MY BUSINESS: function declarations (so the order of functions below doesn't matter)
// ----------------------------------------------------------------------------
bool loadFont();
void handleInput(sf::RenderWindow& window);
void updateGame();
void drawGame(sf::RenderWindow& window);
void drawText(sf::RenderWindow& window, const string& str, float x, float y,
    unsigned int size, sf::Color color, bool centered = false);
void drawMenu(sf::RenderWindow& window);
void drawMaze(sf::RenderWindow& window);
void drawPlayer(sf::RenderWindow& window);
void drawGhosts(sf::RenderWindow& window);
void drawHUD(sf::RenderWindow& window);
void drawEndScreen(sf::RenderWindow& window);
void drawDistanceMap(sf::RenderWindow& window);

// These are the ones we write (definitions are at the bottom of the file)
bool loadMaze();            // Feature 2
bool startNewGame();        // Feature 7
void movePlayer();          // Feature 3
void eatPellet();           // Feature 4
void moveGhosts();          // Feature 5
void activateBlueMode();    // Feature 5
void updateBlueTimer();     // Feature 5
void checkCollisions();     // Feature 5
void loseLife();            // Feature 6
void resetPositions();      // Feature 6
void checkWinLose();        // Feature 6
bool saveGame();            // Feature 8
bool loadGame();            // Feature 8
void clearSaveFile();       // Feature 8
void buildDistanceMap();    // Bonus

// ============================================================================
//  NOT MY BUSINESS: main() module, which does the following: window + game loop (Feature 1)
//  The loop: input -> update -> draw, 60 times per second.
// ============================================================================
int main()
{
    srand((unsigned int)time(0));   // seeds rand() once - your wanderer ghosts can now use rand()

    sf::RenderWindow window(sf::VideoMode({ (unsigned int)WINDOW_W, (unsigned int)WINDOW_H }), "Pac-Man");
    window.setFramerateLimit(FPS);

    if (!loadFont())
    {
        cerr << "Could not load a font. Put arial.ttf next to the project." << endl;
        return 1;
    }

    while (window.isOpen())
    {
        handleInput(window);   // 1. read keys / window events
        updateGame();          // 2. move things, check collisions, score
        drawGame(window);      // 3. clear, draw everything, display
    }
    return 0;
}

// ============================================================================
//  NOT MY BUSINESS: font loading
// ============================================================================
bool loadFont()
{
    if (gFont.openFromFile("arial.ttf")) return true;
    if (gFont.openFromFile("C:/Windows/Fonts/arial.ttf")) return true;
    return false;
}

// ============================================================================
//  NOT MY BUSINESS: INPUT (keys + menu navigation)
//  It only stores key presses in variables and calls OUR functions at the marked lines.
// ============================================================================
void handleInput(sf::RenderWindow& window)
{
    while (const std::optional event = window.pollEvent())
    {
        // Closing the window with the X button ends the program properly
        if (event->is<sf::Event::Closed>())
        {
            window.close();
            continue;
        }

        const auto* key = event->getIf<sf::Event::KeyPressed>();
        if (!key) continue;

        switch (gameState)
        {
            // ---------------------------- MENU -------------------------------
        case MENU:
            if (key->code == sf::Keyboard::Key::Up || key->code == sf::Keyboard::Key::W)
            {
                menuChoice = (menuChoice + MENU_ITEMS - 1) % MENU_ITEMS;
                noSavedGameMsg = false;
            }
            else if (key->code == sf::Keyboard::Key::Down || key->code == sf::Keyboard::Key::S)
            {
                menuChoice = (menuChoice + 1) % MENU_ITEMS;
                noSavedGameMsg = false;
            }
            else if (key->code == sf::Keyboard::Key::Enter)
            {
                if (menuChoice == MENU_NEW_GAME)
                {
                    // calls YOUR function startNewGame(). If it returns false
                    // (maze.txt missing) the menu shows the error message.
                    mazeLoadError = !startNewGame();
                    if (!mazeLoadError)
                        gameState = PLAYING;
                }
                else if (menuChoice == MENU_CONTINUE)
                {
                    mazeLoadError = false;
                    // calls YOUR function loadGame(). If it returns false
                    // (nothing saved) the menu shows "No saved game".
                    if (loadGame())
                        gameState = PLAYING;
                    else
                        noSavedGameMsg = true;
                }
                else if (menuChoice == MENU_EXIT)
                {
                    window.close();
                }
            }
            break;

            // --------------------------- PLAYING -----------------------------
        case PLAYING:
            // Only REMEMBERS the key. YOUR movePlayer() decides if the move is allowed.
            if (key->code == sf::Keyboard::Key::Up || key->code == sf::Keyboard::Key::W)
                requestedDir = UP;
            else if (key->code == sf::Keyboard::Key::Down || key->code == sf::Keyboard::Key::S)
                requestedDir = DOWN;
            else if (key->code == sf::Keyboard::Key::Left || key->code == sf::Keyboard::Key::A)
                requestedDir = LEFT;
            else if (key->code == sf::Keyboard::Key::Right || key->code == sf::Keyboard::Key::D)
                requestedDir = RIGHT;
            else if (key->code == sf::Keyboard::Key::M)
                showDistanceMap = !showDistanceMap;     // bonus debug view
            else if (key->code == sf::Keyboard::Key::Escape)
            {
                saveGame();             // calls YOUR function, then goes back to the menu
                gameState = MENU;
            }
            break;

            // -------------------------- GAME OVER / WIN ----------------------
        case GAME_OVER:
            if (key->code == sf::Keyboard::Key::Enter)
                gameState = MENU;       // (YOUR checkWinLose() already emptied the save file)
            break;
        }
    }
}

// ============================================================================
//  NOT MY BUSINESS: UPDATE skeleton (already done)
//  Every frame while PLAYING it calls OUR functions in this order.
// ============================================================================
void updateGame()
{
    switch (gameState)
    {
    case MENU:
        break;                  // nothing to update in the menu

    case PLAYING:
        movePlayer();           // runs every frame -> YOU decide when it actually moves (every 8 frames)
        moveGhosts();           // runs every frame -> YOU decide when they actually move
        updateBlueTimer();      // runs every frame -> YOU count the 5 seconds down
        checkCollisions();      // runs every frame -> YOU detect player/ghost meetings
        checkWinLose();         // runs every frame -> YOU check pellets == 0 / lives == 0
        break;

    case GAME_OVER:
        break;                  // nothing to update on the end screen
    }
}

// ============================================================================
//  NOT MY BUSINESS: DRAWING (everything below until the big OUR CODE banner)
//  Draws whatever is in your variables (maze[][], playerRow/Col, ghostRow/Col,
//  ghostBlue[], score, lives). If your variables are right, the screen is right.
// ============================================================================
void drawGame(sf::RenderWindow& window)
{
    window.clear(sf::Color(10, 10, 30));

    switch (gameState)
    {
    case MENU:
        drawMenu(window);
        break;

    case PLAYING:
        drawHUD(window);
        drawMaze(window);
        if (showDistanceMap) drawDistanceMap(window);
        drawPlayer(window);
        drawGhosts(window);
        break;

    case GAME_OVER:
        drawEndScreen(window);
        break;
    }

    window.display();
}

// NOT MY BUSINESS: helper that draws one line of text
void drawText(sf::RenderWindow& window, const string& str, float x, float y,
    unsigned int size, sf::Color color, bool centered)
{
    sf::Text text(gFont, str, size);
    text.setFillColor(color);
    if (centered)
    {
        sf::FloatRect b = text.getLocalBounds();
        text.setOrigin({ b.position.x + b.size.x / 2.f, 0.f });
    }
    text.setPosition({ x, y });
    window.draw(text);
}

// NOT MY BUSINESS
void drawMenu(sf::RenderWindow& window)
{
    float cx = WINDOW_W / 2.f;
    drawText(window, "PAC-MAN", cx, 120.f, 64, sf::Color(255, 221, 0), true);

    const string items[MENU_ITEMS] = { "New Game", "Continue", "Exit" };
    for (int i = 0; i < MENU_ITEMS; i++)
    {
        bool selected = (i == menuChoice);
        string label = selected ? "> " + items[i] + " <" : items[i];
        drawText(window, label, cx, 280.f + i * 60.f, 32,
            selected ? sf::Color::White : sf::Color(130, 130, 160), true);
    }

    if (noSavedGameMsg)
        drawText(window, "No saved game", cx, 500.f, 24, sf::Color(255, 80, 80), true);
    if (mazeLoadError)
        drawText(window, "ERROR: maze.txt not found!", cx, 540.f, 24, sf::Color(255, 80, 80), true);

    drawText(window, "Arrows / W A S D to move  -  Esc to save & quit to menu",
        cx, 630.f, 14, sf::Color(130, 130, 160), true);
}

// NOT MY BUSINESS: draws walls, pellets and power pellets with nested loops
void drawMaze(sf::RenderWindow& window)
{
    sf::RectangleShape wallBlock({ TILE, TILE });
    wallBlock.setFillColor(sf::Color(33, 33, 222));
    wallBlock.setOutlineThickness(-1.f);
    wallBlock.setOutlineColor(sf::Color(90, 90, 255));

    sf::CircleShape pellet(3.f);
    pellet.setFillColor(sf::Color(255, 220, 180));
    sf::CircleShape powerPellet(9.f);
    powerPellet.setFillColor(sf::Color(255, 220, 180));

    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            float x = c * TILE;
            float y = r * TILE + HUD_HEIGHT;   // + HUD_HEIGHT because the HUD sits on top

            if (maze[r][c] == '#')
            {
                wallBlock.setPosition({ x, y });
                window.draw(wallBlock);
            }
            else if (maze[r][c] == '.')
            {
                pellet.setPosition({ x + TILE / 2.f - 3.f, y + TILE / 2.f - 3.f });
                window.draw(pellet);
            }
            else if (maze[r][c] == 'o')
            {
                powerPellet.setPosition({ x + TILE / 2.f - 9.f, y + TILE / 2.f - 9.f });
                window.draw(powerPellet);
            }
        }
    }
}

// NOT MY BUSINESS
void drawPlayer(sf::RenderWindow& window)
{
    sf::CircleShape pac(12.f);
    pac.setFillColor(sf::Color(255, 221, 0));
    pac.setPosition({ playerCol * TILE + TILE / 2.f - 12.f,
                      playerRow * TILE + HUD_HEIGHT + TILE / 2.f - 12.f });
    window.draw(pac);
}

// NOT MY BUSINESS: each ghost gets its own colour; blue when ghostBlue[i] is true
void drawGhosts(sf::RenderWindow& window)
{
    const sf::Color ghostColors[NUM_GHOSTS] = {
        sf::Color(255, 60, 80), sf::Color(255, 150, 200),
        sf::Color(60, 230, 255), sf::Color(255, 160, 40)
    };

    for (int i = 0; i < NUM_GHOSTS; i++)
    {
        float x = ghostCol[i] * TILE;
        float y = ghostRow[i] * TILE + HUD_HEIGHT;

        sf::Color body = ghostBlue[i] ? sf::Color(40, 60, 255) : ghostColors[i];

        sf::CircleShape head(12.f);
        head.setFillColor(body);
        head.setPosition({ x + 3.f, y + 3.f });
        window.draw(head);

        sf::RectangleShape lower({ 24.f, 11.f });
        lower.setFillColor(body);
        lower.setPosition({ x + 3.f, y + 15.f });
        window.draw(lower);

        sf::CircleShape eye(3.f);
        eye.setFillColor(sf::Color::White);
        eye.setPosition({ x + 8.f, y + 9.f });
        window.draw(eye);
        eye.setPosition({ x + 17.f, y + 9.f });
        window.draw(eye);
    }
}

// NOT MY BUSINESS: shows score and lives. Updates by itself when YOUR score/lives change.
void drawHUD(sf::RenderWindow& window)
{
    drawText(window, "SCORE " + to_string(score), 15.f, 10.f, 24, sf::Color::White);

    drawText(window, "LIVES", WINDOW_W - 170.f, 14.f, 20, sf::Color::White);
    sf::CircleShape lifeIcon(9.f);
    lifeIcon.setFillColor(sf::Color(255, 221, 0));
    for (int i = 0; i < lives; i++)
    {
        lifeIcon.setPosition({ WINDOW_W - 90.f + i * 26.f, 16.f });
        window.draw(lifeIcon);
    }
}

// NOT MY BUSINESS: "YOU WIN" / "GAME OVER" screen (uses playerWon and score)
void drawEndScreen(sf::RenderWindow& window)
{
    float cx = WINDOW_W / 2.f;
    if (playerWon)
        drawText(window, "YOU WIN", cx, 200.f, 64, sf::Color(80, 255, 120), true);
    else
        drawText(window, "GAME OVER", cx, 200.f, 64, sf::Color(255, 60, 80), true);

    drawText(window, "Final score: " + to_string(score), cx, 330.f, 32, sf::Color::White, true);
    drawText(window, "Press Enter", cx, 420.f, 26, sf::Color(170, 170, 200), true);
}

// NOT MY BUSINESS: bonus debug view. Draws the numbers in dist[][] when M is on.
void drawDistanceMap(sf::RenderWindow& window)
{
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            if (maze[r][c] == '#' || dist[r][c] >= 999) continue;   // walls never get a number
            drawText(window, to_string(dist[r][c]),
                c * TILE + TILE / 2.f, r * TILE + HUD_HEIGHT + 8.f,
                11, sf::Color(0, 255, 120), true);
        }
    }
}


// ############################################################################
// ############################################################################
//
//                        OUR OWN CODE  -  GAME LOGIC

//   SUGGESTED ORDER (so you can test after every step):
//     1. loadMaze + startNewGame + resetPositions   -> maze and characters appear
//     2. movePlayer + eatPellet                     -> you can walk and eat
//     3. moveGhosts (wanderers first, then chasers) -> ghosts move
//     4. checkCollisions + loseLife + checkWinLose  -> lives, win, game over
//     5. activateBlueMode + updateBlueTimer         -> power pellets
//     6. saveGame + loadGame + clearSaveFile        -> Esc and Continue
//     7. buildDistanceMap                           -> bonus
//
//   USEFUL IDEA for movement code: a cell's neighbour is
//        UP    -> (row - 1, col)        DOWN  -> (row + 1, col)
//        LEFT  -> (row, col - 1)        RIGHT -> (row, col + 1)
//   You will need this in the player, the ghosts, and the distance map, so
//   consider writing a small helper function for it (e.g. isWall(row, col)).
//
// ############################################################################
// ############################################################################


// FEATURE 2: Maze from a text file 

//helper functions:
bool isWall(int r, int c)
{
    if ((r < 0) or (r >= 21) or (c < 0) or (c >= 19))
    {
        return true;
    }
    if (maze[r][c] == '#')
    {
        return true;
    }
    else
    {
        return false;
    }
}

void getNextCell(int r, int c, int dir, int& nextR, int& nextC)
{
    nextR = r;
    nextC = c;
    if (dir == UP)
    {
        nextR--;
    }
    else if (dir == DOWN)
    {
        nextR++;
    }
    else if (dir == LEFT)
    {
        nextC--;
    }
    else if (dir == RIGHT)
    {
        nextC++;
    }
}

int getOppositeDir(int dir)
{
    if (dir == UP)
    {
        return DOWN;
    }
    if (dir == DOWN)
    {
        return UP;
    }
    if (dir == LEFT)
    {
        return RIGHT;
    }
    if (dir == RIGHT)
    {
        return LEFT;
    }
    else
    {
        return NONE;
    }
}

//required module:
bool loadMaze()
{

    //Open "maze.txt" with an ifstream. If it did not open, return false:
    ifstream inFile("maze.txt");
    if (not(inFile.is_open()))
    {
        cout << "File could not be opened.";
        return 0;
    }

    //Read the first line: two numbers (rows, cols) = 21 and 19.
    int fileRow, fileCol;
    inFile >> fileRow >> fileCol;

    //setup pelletCount and ghostCount
    pelletsLeft = 0;
    int g = 0;

    //looping through whole file to count types of characters and storing them in maze:
    for (int r = 0; r < ROWS; r++)
    {
        string thisRow;
        inFile >> thisRow; //one complete row extracted from file 

        for (int c = 0; c < COLS; c++)
        {
            char thisChar = thisRow[c];
            if ((thisChar == '.') or (thisChar == 'o'))
            {
                pelletsLeft++;
                maze[r][c] = thisChar;
            }
            else if (thisChar == 'P')
            {
                playerStartRow = r;
                playerStartCol = c;
                maze[r][c] = '-';
            }
            else if (thisChar == 'G')
            {
                if (g < NUM_GHOSTS)
                {
                    ghostStartRow[g] = r;
                    ghostStartCol[g] = c;
                    g++;
                }
                maze[r][c] = '-';
            }
            else
            {
                maze[r][c] = thisChar;
            }
        }
    }
    inFile.close();
    return true;
}

// FEATURE 7: "New Game", to always starts fresh.

//required module:
bool startNewGame()
{
    //initialise stats:
    score = 0;
    lives = START_LIVES;
    playerWon = false;

    //determining loading maze status:
    if (not(loadMaze()))
    {
        return false;
    }

    //initialising ghosts and player.
    resetPositions();
    requestedDir = NONE;

    return true;
}

// FEATURE 3: Player movement 

// Called EVERY frame (60 times a second), but the player must only step once
// every PLAYER_SPEED_FRAMES (8) frames.
void movePlayer()  // (code remaining)
{
    //  1. playerFrameCounter++;  If it is still less than PLAYER_SPEED_FRAMES, return
    //     (it is not time to move yet). Otherwise set it back to 0 and continue.
    playerFrameCounter++;
    if (playerFrameCounter < PLAYER_SPEED_FRAMES)
    {
        return;
    }
    playerFrameCounter = 0;
    int nextR, nextC;
    //  2. Turning: look at the cell in the direction of requestedDir.
    //     If it is NOT a wall '#', set playerDir = requestedDir.
    //     If it IS a wall, ignore the key and keep the old playerDir.
    //  3. Moving: look at the cell in the direction of playerDir.
    //     If it is not a wall, change playerRow / playerCol by one cell.
    //     If it is a wall, don't move (the player just stops).
    //     -> The player keeps going without the key being held, because
    //        playerDir stays set until a wall blocks it.
    getNextCell(playerRow, playerCol, requestedDir, nextR, nextC);
    if (requestedDir != NONE && !(isWall(nextR, nextC)))
    {
        playerDir = requestedDir;
    }
    oldPlayerRow = playerRow;
    oldPlayerCol = playerCol;
    getNextCell(playerRow, playerCol, playerDir, nextR, nextC);
    if (playerDir != NONE && !(isWall(nextR, nextC)))
    {
        playerRow = nextR;
        playerCol = nextC;
        eatPellet();
        checkCollisions();
    }
    //  4. After the player has moved: call eatPellet() and checkCollisions().
    //     (Collisions must also be checked when the PLAYER walks into a ghost.)
    //
    // Careful: the outer edge of the maze is all walls, so you don't need to
    // worry about going out of the array - but an if-check doesn't hurt.
}


// FEATURE 4: Pellets and power pellets 

//required module:
void eatPellet()
{
    char thisCell = maze[playerRow][playerCol];
    if (thisCell == '.')
    {
        score += PELLET_POINTS;
        maze[playerRow][playerCol] = '-';
        pelletsLeft -- ;

    }
    else if (thisCell == 'o')
    {
        score += POWER_POINTS;
        maze[playerRow][playerCol] = '-' ;
        pelletsLeft -- ;
        activateBlueMode();
    }
}

// FEATURE 5: Ghosts 

// Called EVERY frame. A ghost moves 1 cell every GHOST_SPEED_FRAMES (10) frames,
// or every BLUE_SPEED_FRAMES (16) frames while it is blue.
void moveGhosts() // (code remaining)
{
    int dirPriority[] = {UP, LEFT, DOWN, RIGHT};
    for(int f1=0; f1<NUM_GHOSTS; f1++) //f1 is ghost pointer. 
    {
        int chosenDir = 0;
        oldGhostRow[f1] = ghostRow[f1];
        oldGhostCol[f1] = ghostCol[f1];
        
        int framesNeeded = GHOST_SPEED_FRAMES;
        if (ghostBlue[f1] == true)
        {
            framesNeeded = BLUE_SPEED_FRAMES;
        }
        ghostTimer[f1]++;
        if (ghostTimer[f1] < framesNeeded)
        {
            continue;
        }
        ghostTimer[f1] = 0;
        
       int opposite = getOppositeDir(ghostDir[f1]), nextR, nextC;
       
       //determining which directions are valid to go in:
       getNextCell(ghostRow[f1], ghostCol[f1], UP, nextR, nextC);
       bool upValid = ((not(isWall(nextR,nextC))) and (UP != opposite));
       getNextCell(ghostRow[f1], ghostCol[f1], LEFT, nextR, nextC);
       bool leftValid = ((not(isWall(nextR,nextC))) and (LEFT != opposite));
       getNextCell(ghostRow[f1], ghostCol[f1], DOWN, nextR, nextC);
       bool downValid = ((not(isWall(nextR,nextC))) and (DOWN != opposite));
       getNextCell(ghostRow[f1], ghostCol[f1], RIGHT, nextR, nextC);
       bool rightValid = ((not(isWall(nextR,nextC))) and (RIGHT != opposite));
       
       int directionCount=0;
       //dealing with dead-ends:
       if (not(upValid) and (not(leftValid)) and (not(downValid)) and (not(rightValid))) 
       {
            if (opposite == UP)    
            {
            upValid = true;
            directionCount++;
            }
            if (opposite == LEFT)    
            {
            leftValid = true;
            directionCount++;
            }
            if (opposite == DOWN)    
            {
            downValid = true;
            directionCount++;
            }
            if (opposite == RIGHT)    
            {
            rightValid = true;
            directionCount++;
            }
        }
        
        //determining ghost type:
        bool isChaser = false, isWanderer = false;
        if (f1 == 0 or f1==2)
        {
            isChaser = true;
        }
        else
        {
            isWanderer = true;
        }
        
        //writing the logic behind ghosts' decision-making behing make turns based on smallest distance:
        int thisDistance, ShortestDistance = ROW + COLS;
        if (ghostBlue[f1] == false and isChaser) //non-blue Chaser
        {
            if (upValid)
            {
                getNextCell(ghostRow[f1], ghostCol[f1], UP, nextR, nextC);
                int rowD = nextR - playerRow;
                int colD = nextC - playerCol;
                if (rowD < 0)
                {
                    rowD = rowD * (-1);
                }
                if (colD < 0)
                {
                    colD = colD * (-1);
                }
                thisDistance = rowD + colD;
                if (thisDistance < ShortestDistance)
                {
                    ShortestDistance = thisDistance;
                    chosenDir = UP;
                }
            }
            
            if (leftValid)
            {
                getNextCell(ghostRow[f1], ghostCol[f1], LEFT, nextR, nextC);
                int rowD = nextR - playerRow;
                int colD = nextC - playerCol;
                if (rowD < 0)
                {
                    rowD = rowD * (-1);
                }
                if (colD < 0)
                {
                    colD = colD * (-1);
                }
                thisDistance = rowD + colD;
                if (thisDistance < ShortestDistance)
                {
                    ShortestDistance = thisDistance;
                    chosenDir = LEFT;
                }
            }
            
             if (downValid)
            {
                getNextCell(ghostRow[f1], ghostCol[f1], DOWN, nextR, nextC);
                int rowD = nextR - playerRow;
                int colD = nextC - playerCol;
                if (rowD < 0)
                {
                    rowD = rowD * (-1);
                }
                if (colD < 0)
                {
                    colD = colD * (-1);
                }
                thisDistance = rowD + colD;
                if (thisDistance < ShortestDistance)
                {
                    ShortestDistance = thisDistance;
                    chosenDir = DOWN;
                }
            }
            
             if (rightValid)
            {
                getNextCell(ghostRow[f1], ghostCol[f1], RIGHT, nextR, nextC);
                int rowD = nextR - playerRow;
                int colD = nextC - playerCol;
                if (rowD < 0)
                {
                    rowD = rowD * (-1);
                }
                if (colD < 0)
                {
                    colD = colD * (-1);
                }
                thisDistance = rowD + colD;
                if (thisDistance < ShortestDistance)
                {
                    ShortestDistance = thisDistance;
                    chosenDir = RIGHT;
                }
            }
            
        } //if chaser
        
        else //wanderer ghost
        {
            int randomNum = rand() % 4;
            if (upValid and randomNum == 0)
            {
                chosenDir = UP;
            }
             if (leftValid and randomNum == 1)
            {
                chosenDir = LEFT;
            }
             if (downValid and randomNum == 2)
            {
                chosenDir = DOWN;
            }
             if (rightValid and randomNum == 3)
            {
                chosenDir = RIGHT;
            }
        }
        int finalR, finalC;
        getNextCell(ghostRow[f1], ghostCol[f1], chosenDir, finalR, finalC);
        ghostRow[f1] = finalR;
        ghostCol[f1] = finalC;
        ghostDir[f1] = chosenDir;
    } //ghost pointer 
    checkCollisions();
} //module 
        
//used in eatPellet() for power-ups:
void activateBlueMode()
{
    blueFramesLeft = BLUE_DURATION_FRAMES;
    for (int f1 = 0; f1 < NUM_GHOSTS;f1++)
    {
        ghostBlue[f1] = true;
    }
}

// Called in every frame from updateGame():
void updateBlueTimer()
{
    if (blueFramesLeft > 0)
    {
        blueFramesLeft--;
        if (blueFramesLeft == 0) //if blue mode has finished, it turns all the status of blue ghosts to false.
        {
            for (int i = 0; i < NUM_GHOSTS; i++)
            {
                ghostBlue[i] = false;
            }
        }
    }
}

// Called every frame from updateGame(), after the player or a ghost moves.
void checkCollisions()
{
    //will loop through ghost array for each ghost:
    for (int f1 = 0; f1 < NUM_GHOSTS; f1++)
    {
        int sameCell = false, swap = false;
        if ((playerRow == ghostRow[f1]) and (playerCol == ghostCol[f1])) //check if ghost and player are at same coordinate.
        {
            sameCell = true;
        }
        if ((playerRow == oldGhostRow[f1]) and (playerCol == oldGhostCol[f1]) and (ghostRow[f1] == oldPlayerRow) and (ghostCol[f1] == oldPlayerCol))
        {
            swap = true;
        }

        if (sameCell or swap)
        {
            if (ghostBlue[f1]) //if player collides with blue ghost
            {
                score += GHOST_POINTS;
                ghostRow[f1] = ghostStartRow[f1];
                ghostCol[f1] = ghostStartCol[f1];
                oldGhostRow[f1] = ghostStartRow[f1];
                oldGhostCol[f1] = ghostStartCol[f1];
                ghostBlue[f1] = false;
                ghostTimer[f1] = 0;
            }
            else //if player collides with normal ghost
            {
                loseLife();
            }
        }
    }
}

// FEATURE 6: Lives, score and winning.

// Called by checkCollisions() when player collides with normal ghost:
void loseLife()
{
    lives--;
    resetPositions();
}

// Used by startNewGame() and loseLife():
void resetPositions()
{
    //initialise player position:
    playerRow = playerStartRow;
    playerCol = playerStartCol;
    oldPlayerRow = playerStartRow;
    oldPlayerCol = playerStartCol;
    playerDir = NONE;
    requestedDir = NONE;
    playerFrameCounter = 0;

    //initialise all the ghosts:
    for (int f1 = 0; f1 < NUM_GHOSTS; f1++)
    {
        ghostRow[f1] = ghostStartRow[f1];
        ghostCol[f1] = ghostStartCol[f1];
        oldGhostRow[f1] = ghostStartRow[f1];
        oldGhostRow[f1] = ghostStartCol[f1];
        ghostDir[f1] = NONE;
        ghostBlue[f1] = false;
        ghostTimer[f1] = 0;
    }

    //initialise ghost frames:
    ghostFrameCounter = 0;
    blueFramesLeft = 0;
}

// Called EVERY frame from updateGame().
void checkWinLose()
{
    if (pelletsLeft == 0)
    {
        playerWon = true;
        clearSaveFile();
        gameState = GAME_OVER;
    }
    else if (lives <= 0)
    {
        playerWon = false;
        clearSaveFile();
        gameState = GAME_OVER;
    }
}



// ----------------------------------------------------------------------------
//  FEATURE 8 - Save and Continue 
// ----------------------------------------------------------------------------
// savegame.txt format (3 lines of numbers + the 21 maze rows):
//   line 1:   score lives                         e.g.  1230 2
//   line 2:   playerRow playerCol                 e.g.  15 12
//   line 3:   g0Row g0Col g1Row g1Col g2Row g2Col g3Row g3Col
//   line 4+:  the 21 rows of maze[][] exactly as they are now (eaten pellets are '-')
// Do NOT save directions or blue mode.

// Called by pre-written code when the player presses Esc while playing.
bool saveGame()
{
    //  1. Opened "savegame.txt" with an ofstream. If it fails, it will return false.
    ofstream out("savegame.txt");
    if (!out.is_open())
    {
        return false;
    }
    //  2. Writing the 3 number lines, then the 21 maze rows (one row per line).
    out << score << " " << lives << endl;
    out << playerRow << " " << playerCol << endl;
    for (int i = 0; i < NUM_GHOSTS; i++)
    {
        out << ghostRow[i] << " " << ghostCol[i] << " ";
    }
    out << endl;
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            out << maze[r][c];
        }
        out << endl;
    }
    //  3. Closing the file and returning true.
    out.close();
    return true;
}

// Called by pre-written code when the player chooses "Continue" in the menu.
// Returns true if a game was loaded, false if there is no saved game.
bool loadGame()
{
    //  1. Open "savegame.txt" with an ifstream. If it cannot be opened, or it is
    //     empty (reading the score fails because the file has nothing in it),
    //     return false -> the menu then shows "No saved game".
    ifstream in("savegame.txt");
    if (!in.is_open())
    {
        return false;
    } 
    int savedScore, savedLives;
    int savedPlayerRow, savedPlayerCol;
    int savedGhostRow[NUM_GHOSTS], savedGhostCol[NUM_GHOSTS];
    string savedMaze[ROWS];
    if (!(in >> savedScore >> savedLives))
    {
        return false;
    }
    in >> savedPlayerRow >> savedPlayerCol;
    for (int i = 0; i < NUM_GHOSTS; i++)
    {
        in >> savedGhostRow[i] >> savedGhostCol[i];
    }
    for (int r = 0; r < ROWS; r++)
    {
        in >> savedMaze[r];
        if (savedMaze[r].length() < COLS)
        {
            return false;
        }
    }
    if (!(loadMaze()))
    {
        return false;
    }
    pelletsLeft = 0;
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            maze[r][c] = savedMaze[r][c];
            if (maze[r][c] == '.' || maze[r][c] == 'o')
            {
                pelletsLeft++;
            }
        }
    }
    score = savedScore, lives = savedLives;
    playerRow = savedPlayerRow, playerCol = savedPlayerCol;
    for (int i = 0; i < NUM_GHOSTS; i++)
    {
        ghostRow[i]=savedGhostRow[i], ghostCol[i]=savedGhostCol[i] ;
    }
    //  5. Everything starts standing still and normal: 
    playerDir = NONE, requestedDir = NONE;
    playerFrameCounter = 0, ghostFrameCounter = 0, blueFramesLeft = 0;
    playerWon = false;
    oldPlayerRow = playerRow, oldPlayerCol = playerCol;
    for (int i = 0; i < NUM_GHOSTS; i++)
    {
        ghostDir[i] = NONE;
        ghostBlue[i] = false;
        ghostTimer[i] = 0;
        oldGhostCol[i] = ghostCol[i];
        oldGhostRow[i] = ghostRow[i];
    }
    //  6. Close the file and return true.
    in.close();
    return true;
}

// Called by YOU from checkWinLose() when the game ends.
void clearSaveFile()
{
    ofstream out("savegame.txt");
    out.close();
}

