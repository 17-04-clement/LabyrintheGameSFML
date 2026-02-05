#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <cmath>

using namespace sf;

#ifdef DEV
const std::string resPath = "../resources/";
#else
const std::string resPath = "./resources/";
#endif

// ====================
// Constantes labyrinthe
// ====================

const int PADDING   = 50;
const int MAP_ROWS  = 32;
const int MAP_COLS  = 32;
const int CASE_SIZE = 20;
const int SPEED_PLAYER = 100;
const int VICTORY_TEXT_SIZE = 40;
const int REPLAY_TEXT_SIZE = 15;
const int MENU_TEXT_SIZE = 35;
const float VICTORY_Y_OFFSET = 50.f;
const float REPLAY_BUTTON_OFFSET_Y = 20.f;
const Vector2f REPLAY_BUTTON_SIZE{120.f, 50.f};
const Vector2f RETURN_BUTTON_SIZE{120.f, 50.f};
const Vector2f PLAY_BUTTON_SIZE{150.f, 70.f};
const Vector2f EXIT_BUTTON_SIZE{150.f, 70.f};

const Color COLOR_WALL(44,117,255);
const Color COLOR_EMPTY(220,220,220);
const Color COLOR_GOAL(80,255,80);
const Color COLOR_BUTTON_NORMAL(200,200,200);
const Color COLOR_BUTTON_HOVER(50,150,255);
const Color COLOR_MESSAGE_VICTORY(Color::Yellow);
const Color COLOR_REPLAY_TEXT(Color::Black);
const Color COLOR_PLAY_TEXT(Color::Black);
const Color COLOR_TIMER_TEXT(Color::Black);
const Color COLOR_PLAYER(Color::Red);

const int LAB_WIDTH  = MAP_COLS * CASE_SIZE;
const int LAB_HEIGHT = MAP_ROWS * CASE_SIZE;

const int WINDOW_WIDTH  = LAB_WIDTH + 2 * PADDING;
const int WINDOW_HEIGHT = LAB_HEIGHT + 2 * PADDING;

const Vector2f PLAYER_SIZE{12.5f, 12.5f};
const Vector2f SPEED{SPEED_PLAYER, SPEED_PLAYER};
const Vector2f PLAYER_START_POS{PADDING + CASE_SIZE + (CASE_SIZE - PLAYER_SIZE.x) / 2.f, PADDING + CASE_SIZE + (CASE_SIZE - PLAYER_SIZE.y) / 2.f};

// ====================
// ENUMS
// ====================

enum class Tile {
    Empty = 0,
    Wall  = 1,
    Goal  = 2
};

enum class GameState {
    Menu,
    Playing,
    Victory
};

enum class VictoryAction {
    None,
    Replay,
    ReturnToMenu
};

// ====================
// Structures
// ====================

struct Game {
    RectangleShape player;
    Clock timerClock;
    float elapsedTime = 0.f;
    GameState state = GameState::Menu;
};

struct VictoryUI {
    Text message;
    RectangleShape replayButton;
    Text replayText;
    RectangleShape returnButton;
    Text returnText;

    VictoryUI(Font& font): message(font, "Bravo !", VICTORY_TEXT_SIZE), replayText(font, "Rejouer", REPLAY_TEXT_SIZE), returnText(font, "Retour au Menu", REPLAY_TEXT_SIZE) {
        message.setFillColor(COLOR_MESSAGE_VICTORY);
        message.setStyle(Text::Bold);

        FloatRect rect = message.getLocalBounds();
        message.setOrigin(Vector2f{rect.size.x / 2, rect.size.y / 2});
        message.setPosition(Vector2f{WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f - VICTORY_Y_OFFSET});

        replayButton.setSize(REPLAY_BUTTON_SIZE);
        replayButton.setFillColor(COLOR_BUTTON_NORMAL);
        replayButton.setOrigin(Vector2f{ replayButton.getSize().x / 2.f, replayButton.getSize().y / 2.f });
        replayButton.setPosition(Vector2f{ WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f + REPLAY_BUTTON_OFFSET_Y });
        replayText.setFillColor(COLOR_REPLAY_TEXT);

        FloatRect t = replayText.getLocalBounds();
        replayText.setOrigin(Vector2f{t.size.x / 2, t.size.y / 2});
        replayText.setPosition(replayButton.getPosition());

        returnButton.setSize(RETURN_BUTTON_SIZE);
        returnButton.setFillColor(COLOR_BUTTON_NORMAL);
        returnButton.setOrigin(Vector2f{ returnButton.getSize().x / 2.f, returnButton.getSize().y / 2.f });
        returnButton.setPosition(Vector2f{ WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f + REPLAY_BUTTON_OFFSET_Y + REPLAY_BUTTON_SIZE.y + 20.f });
        returnText.setFillColor(COLOR_REPLAY_TEXT);

        FloatRect e = returnText.getLocalBounds();
        returnText.setOrigin(Vector2f{e.size.x / 2, e.size.y / 2});
        returnText.setPosition(returnButton.getPosition());
    }
};

struct Level {
    Tile tiles[MAP_ROWS][MAP_COLS];

    Tile get(int row, int col) const {
        if (row < 0 || row >= MAP_ROWS || col < 0 || col >= MAP_COLS)
            return Tile::Wall;
        return tiles[row][col];
    }

    bool isWall(int row, int col) const {
        return get(row, col) == Tile::Wall;
    }

    bool isGoal(int row, int col) const {
        return get(row, col) == Tile::Goal;
    }
};

struct MenuUI {

    RectangleShape playButton;
    Text playText;
    RectangleShape exitButton;
    Text exitText;

    MenuUI(Font& font) : playText(font, "Play", MENU_TEXT_SIZE), exitText(font, "Exit", MENU_TEXT_SIZE) {
        playButton.setSize(PLAY_BUTTON_SIZE);
        playButton.setFillColor(COLOR_BUTTON_NORMAL);

        exitButton.setSize(EXIT_BUTTON_SIZE);
        exitButton.setFillColor(COLOR_BUTTON_NORMAL);

        playButton.setOrigin(Vector2f{ playButton.getSize().x / 2.f, playButton.getSize().y / 2.f });
        playButton.setPosition(Vector2f{ WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.3f });

        exitButton.setOrigin(Vector2f{ exitButton.getSize().x / 2.f, exitButton.getSize().y / 2.f });
        exitButton.setPosition(Vector2f{ WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.3f + PLAY_BUTTON_SIZE.y + 30.f});

        playText.setFillColor(COLOR_PLAY_TEXT);
        FloatRect t = playText.getLocalBounds();
        playText.setOrigin(Vector2f{ t.position.x + t.size.x / 2.f, t.position.y + t.size.y / 2.f });
        playText.setPosition(playButton.getPosition());

        exitText.setFillColor(COLOR_PLAY_TEXT);
        FloatRect e = exitText.getLocalBounds();
        exitText.setOrigin(Vector2f{ e.position.x + e.size.x / 2.f, e.position.y + e.size.y / 2.f });
        exitText.setPosition(exitButton.getPosition());
    }
};

struct MapRenderer {

    RectangleShape wall;
    RectangleShape empty;
    RectangleShape goal;

    MapRenderer(){
        wall.setSize({CASE_SIZE, CASE_SIZE});
        empty.setSize({CASE_SIZE, CASE_SIZE});
        goal.setSize({CASE_SIZE, CASE_SIZE});

        wall.setFillColor(COLOR_WALL);
        empty.setFillColor(COLOR_EMPTY);
        goal.setFillColor(COLOR_GOAL);
    }

    RectangleShape get(Tile tile) const {
        if(tile == Tile::Wall) return wall;
        if(tile == Tile::Goal) return goal;
        return empty;
    }

};

// ====================
// Fonctions
// ====================

// fonction utilitaire pour obtenir le chemin complet d'une ressource (dossier "resources")
std::string getResourcePath(const std::string& subpath) {
    return resPath + subpath; 
}

// Chargement du niveau à partir d'un fichier
bool loadLevelFromFile(const std::string& filename, Level& level) {
    std::ifstream file(filename);
    if (!file.is_open())
        return false;

    std::string line;
    int row = 0;

    int goalCount = 0;

    while (std::getline(file, line) && row < MAP_ROWS) {
        if ((int)line.size() < MAP_COLS)
            return false;

        for (int col = 0; col < MAP_COLS; ++col) {
            char c = line[col];

            switch (c) {
                case '#': level.tiles[row][col] = Tile::Wall; break;
                case '.': level.tiles[row][col] = Tile::Empty; break;
                case 'G': level.tiles[row][col] = Tile::Goal; goalCount++; break;
                default:  level.tiles[row][col] = Tile::Empty; break;
            }
        }
        row++;
    }

    return row == MAP_ROWS && goalCount == 1;
}

// Initialisation du jeu
void initGame(Game& game) {
    game.player.setSize(PLAYER_SIZE);
    game.player.setFillColor(COLOR_PLAYER);
    game.player.setPosition(PLAYER_START_POS);

    game.timerClock.restart();
    game.elapsedTime = 0.f;
    game.state = GameState::Playing;
}

// Dessiner la carte
void drawMap(RenderWindow& window, const Level& level, const MapRenderer& renderer) {
    for (int i = 0; i < MAP_ROWS; ++i) {

        for (int j = 0; j < MAP_COLS; ++j) {

            RectangleShape cell = renderer.get(level.get(i, j));
            cell.setPosition({
                j * float(CASE_SIZE) + PADDING,
                i * float(CASE_SIZE) + PADDING
            });
            window.draw(cell);
        }
    }
}

// Vérification des collisions du joueur avec les murs du labyrinthe
bool checkCollision(const FloatRect& futurePos, const Level& level) {
    int left   = (futurePos.position.x - PADDING) / CASE_SIZE;
    int right  = (futurePos.position.x + futurePos.size.x - PADDING) / CASE_SIZE;
    int top    = (futurePos.position.y - PADDING) / CASE_SIZE;
    int bottom = (futurePos.position.y + futurePos.size.y - PADDING) / CASE_SIZE;

    for (int i = top; i <= bottom; ++i){
        for (int j = left; j <= right; ++j){
            if (level.isWall(i, j))
                return true;
        }
    }
    return false;
}

// Vérification de la victoire (atteindre la cellule but)
bool checkVictory(const FloatRect& bounds, const Level& level) {
    int left   = (bounds.position.x - PADDING) / CASE_SIZE;
    int right  = (bounds.position.x + bounds.size.x - PADDING) / CASE_SIZE;
    int top    = (bounds.position.y - PADDING) / CASE_SIZE;
    int bottom = (bounds.position.y + bounds.size.y - PADDING) / CASE_SIZE;

    for (int i = top; i <= bottom; ++i) {
        for (int j = left; j <= right; ++j) {
            if (level.isGoal(i, j))
                return true;
        }
    }
    return false;
}

// Mise à jour du jeu
void updateGame(Game& game, float dt, const Level& level) {
    if (game.state != GameState::Playing) return;

    game.elapsedTime += dt;

    Vector2f move(0.f, 0.f);
    if (Keyboard::isKeyPressed(Keyboard::Key::Left))  move.x -= SPEED.x * dt;
    if (Keyboard::isKeyPressed(Keyboard::Key::Right)) move.x += SPEED.x * dt;
    if (Keyboard::isKeyPressed(Keyboard::Key::Up))    move.y -= SPEED.y * dt;
    if (Keyboard::isKeyPressed(Keyboard::Key::Down))  move.y += SPEED.y * dt;

    Vector2f pos = game.player.getPosition();

    if (move.x != 0.f && move.y != 0.f)
        move /= std::sqrt(2.f); // normalisation diagonale

    FloatRect futureX(pos + Vector2f(move.x, 0.f), game.player.getSize());
    if (!checkCollision(futureX, level))
        game.player.move(Vector2f{move.x, 0.f});

    FloatRect futureY(game.player.getPosition() + Vector2f(0.f, move.y), game.player.getSize());
    if (!checkCollision(futureY, level))
        game.player.move(Vector2f{0.f, move.y});

    if (checkVictory(game.player.getGlobalBounds(), level))
        game.state = GameState::Victory;
}

// Mise à jour de l'interface de victoire
VictoryAction updateVictory(RenderWindow& window, VictoryUI& ui, Vector2f mousePos, bool mouseClicked) {
    if (ui.replayButton.getGlobalBounds().contains(mousePos))
        ui.replayButton.setFillColor(COLOR_BUTTON_HOVER);
    else
        ui.replayButton.setFillColor(COLOR_BUTTON_NORMAL);

    if (mouseClicked && ui.replayButton.getGlobalBounds().contains(mousePos)) {
        return VictoryAction::Replay; // Rejouer
    }

    if(ui.returnButton.getGlobalBounds().contains(mousePos))
        ui.returnButton.setFillColor(COLOR_BUTTON_HOVER);
    else
        ui.returnButton.setFillColor(COLOR_BUTTON_NORMAL);

    if (mouseClicked && ui.returnButton.getGlobalBounds().contains(mousePos)) {
        return VictoryAction::ReturnToMenu; // Retour au menu
    }

    return VictoryAction::None;
}

// Mise à jour de l'interface du menu
bool updateMenu(RenderWindow& window, MenuUI& menu, Vector2f mousePos, bool mouseClicked) {
    if (menu.playButton.getGlobalBounds().contains(mousePos))
        menu.playButton.setFillColor(COLOR_BUTTON_HOVER);
    else
        menu.playButton.setFillColor(COLOR_BUTTON_NORMAL);

    if (mouseClicked && menu.playButton.getGlobalBounds().contains(mousePos)) {
        return true; // Démarrer le jeu
    }

    if(menu.exitButton.getGlobalBounds().contains(mousePos))
        menu.exitButton.setFillColor(COLOR_BUTTON_HOVER);
    else
        menu.exitButton.setFillColor(COLOR_BUTTON_NORMAL);

    if(mouseClicked && menu.exitButton.getGlobalBounds().contains(mousePos)) {
        window.close(); // Fermer le jeu
    }

    return false;
}

// Formater le temps en secondes
std::string formatTime(float seconds) {
    return std::to_string(static_cast<int>(seconds)) + " s";
}

// Dessiner l'interface de jeu
void drawGameUI(RenderWindow& window, Game& game, Text& timerText, const Level& level, const MapRenderer& mapRenderer) {
    drawMap(window, level, mapRenderer);

    timerText.setString("Temps: " + formatTime((int)game.elapsedTime));

    window.draw(timerText);

    if (game.state == GameState::Playing)
        window.draw(game.player);
}

// Dessiner l'interface de victoire
void drawVictoryUI(RenderWindow& window, VictoryUI& ui) {
    window.draw(ui.message);
    window.draw(ui.replayButton);
    window.draw(ui.replayText);
    window.draw(ui.returnButton);
    window.draw(ui.returnText);
}

// Dessiner l'interface du menu
void drawMenuUI(RenderWindow& window, MenuUI& menu) {
    window.draw(menu.playButton);
    window.draw(menu.playText);
    window.draw(menu.exitButton);
    window.draw(menu.exitText);
}

// ====================
// Main
// ====================
int main() {

    RenderWindow window(VideoMode(Vector2u{WINDOW_WIDTH, WINDOW_HEIGHT}), "Labyrinthe SFML");

    // Charger et définir l'icône de la fenêtre
    Image icon;
    if (!icon.loadFromFile(getResourcePath("images/iconeLabyrinthe.png"))) {
        std::cerr << "Icone manquante\n";
        return -1;
    }
    window.setIcon(icon);

    Font font;
    if (!font.openFromFile(getResourcePath("fonts/arial.ttf"))) {
        std::cerr << "Police manquante\n";
        return -1;
    }

    Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile(getResourcePath("images/Labyrinthe-Background.png"))) {
        std::cerr << "Image de fond manquante\n";
        return -1; // erreur si le fichier n'existe pas
    }

    sf::Sprite backgroundSprite(backgroundTexture);
    backgroundSprite.setScale(Vector2{float(window.getSize().x) / backgroundTexture.getSize().x, float(window.getSize().y) / backgroundTexture.getSize().y});

    Text timerText(font, "Temps: 0s", 15);
    timerText.setFillColor(COLOR_TIMER_TEXT);
    timerText.setPosition({30.f, 20.f});

    MapRenderer mapRenderer;

    MenuUI menuUI(font);

    Game game;
    game.state = GameState::Menu;
    
    VictoryUI victoryUI(font);

    Clock frameClock;

    Level level;
    if (!loadLevelFromFile(getResourcePath("maps/level1.txt"), level)) {
        std::cerr << "Erreur de chargement du niveau\n";
        return -1;
    }

    // Boucle principale du jeu
    while (window.isOpen()) {
        float dt = frameClock.restart().asSeconds();

        bool mouseClicked = false;
        Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));

        while (auto ev = window.pollEvent()) {
            if (ev->is<Event::Closed>())
                window.close();
            
            if (auto* mouseClick = ev->getIf<Event::MouseButtonPressed>()) {
                if (mouseClick->button == Mouse::Button::Left) {
                    mouseClicked = true;
                }
            }
        }

        if (game.state == GameState::Menu) {
            if (updateMenu(window, menuUI, mousePos, mouseClicked)) {
                loadLevelFromFile(getResourcePath("maps/level1.txt"), level);
                initGame(game);
            }
        }
        else if (game.state == GameState::Playing) {
            updateGame(game, dt, level);
        }
        else if (game.state == GameState::Victory) {
            VictoryAction action = updateVictory(window, victoryUI, mousePos, mouseClicked);
            if (action == VictoryAction::Replay) {
                loadLevelFromFile(getResourcePath("maps/level1.txt"), level);
                initGame(game);
            } else if (action == VictoryAction::ReturnToMenu) {
                game.state = GameState::Menu;
            }
        }

        window.clear(sf::Color::Transparent); 
        window.draw(backgroundSprite);

        if (game.state == GameState::Menu) {
            drawMenuUI(window, menuUI);
        }
        else if (game.state == GameState::Playing) {
            drawGameUI(window, game, timerText, level, mapRenderer);
        }
        else if (game.state == GameState::Victory) {
            drawGameUI(window, game, timerText, level, mapRenderer);
            drawVictoryUI(window, victoryUI);
        }

        window.display();
    }

    return 0;
}
