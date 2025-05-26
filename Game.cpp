#include "Game.hpp"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <ostream>
#include "utils/Terminal.hpp"

#include "Enums.hpp"
#include "cell/Home.hpp"


Game::Game(std::string levelName)
{
    this->levelName = levelName;  // ex) "levels/1-sokoban.txt"
}


Game::~Game()
{
    //////////     TODO     ////////////////////////////////////
    /** Modify the destructor if needed.
     */


    //////////   TODO END   ////////////////////////////////////
}


/// @brief Run the game and start the event loop.
void Game::Run()
{
    Start();
    do
    {
        Update();
    } while (this->gameState != GameState::GAMEOVER);
    End();
}


/// @brief Initialize ncurses environment (if interactive mode is enabled) and load the map.
void Game::Start()
{
    Terminal::InitConsole();
    LoadFromFile(this->levelName);
    this->map->PrintAll();
    gameState = GameState::PLAYING;
}


/// @brief End the ncurses environment (if interactive mode is enabled).
void Game::End()
{
    Terminal::EndConsole();
}


/// @brief Run the event loop.
void Game::Update()
{
    Command cmd = Terminal::GetCommand();
    if (this->gameState == GameState::PLAYING)
    {
        switch (cmd)
        {
            case Command::UP:
            case Command::LEFT:
            case Command::DOWN:
            case Command::RIGHT:
                Move((Direction)((int)cmd - (int)Command::UP));
                break;
            case Command::UNDO:
                Undo();
                break;
            case Command::RESTART:
                LoadFromFile(this->levelName);
                break;
            case Command::EXIT:
                AskExit();
                if (this->gameState == GameState::GAMEOVER) return;
                break;
            default:
                return;
        }
    }
    else if (this->gameState == GameState::CLEARED)
    {
        switch (cmd)
        {
            case Command::UNDO:
                this->gameState = GameState::PLAYING;
                Terminal::ClearMessage();
                Undo();
                break;
            case Command::RESTART:
                this->gameState = GameState::PLAYING;
                Terminal::ClearMessage();
                LoadFromFile(this->levelName);
                break;
            case Command::EXIT:
                this->gameState = GameState::GAMEOVER;
                return;
            default:
                return;
        }
    }

    if (this->gameState == GameState::CLEARED)
    {
        Terminal::PrintMessage(
            "Victory!\n"
            "  q: exit\n"
            "  z: undo\n"
            "  r: restart\n"
        );
    }

    this->map->PrintAll();
}


/// @brief Load the map from txt file. Also used for restarting the game.
/// @param filename filename of the level file
void Game::LoadFromFile(std::string filename)
{
    std::ifstream ifs { filename };
    if (!ifs.is_open())
        throw std::runtime_error("Could not open the level file.");

    std::stringstream iss;
    iss << ifs.rdbuf();
    std::string serializedMap = iss.str();
    Load(serializedMap);
    this->undoStack = std::stack<std::string>();
}


/// @brief Load the map from a serialized string.
/// @param serializedMap 
void Game::Load(std::string serializedMap)
{
    delete this->map;
    this->map = new Map { this };

    std::istringstream iss { serializedMap };
    int rowsize, colsize;
    iss >> rowsize >> colsize;
    iss.ignore();  // ignore next '\n' for getline

    this->map->Initialize(rowsize, colsize, iss);

    // make ghosts
    // this->map->SpawnGhosts();

    if (this->map->IsCleared())
        this->gameState = GameState::CLEARED;
}


/// @brief Save the current map state to undo stack.
void Game::Save()
{
    std::ostringstream oss;
    this->map->Serialize(oss);
    std::string serializedMap = oss.str();
    this->undoStack.push(serializedMap);
}


/// @brief Ask the user if they want to exit the game.
void Game::AskExit()
{
    Terminal::PrintMessage(
        "Wanna quit?\n"
        "  q: quit\n"
        "  z: resume\n"
    );
    this->map->PrintAll();
    //////////     TODO     ////////////////////////////////////
    /** Implement 'exiting state'.
     *  Press ‘Q’ again to quit the game.
     *    - do not quit immediately; just set gameState to GAMEOVER.
     *  Press ‘Z’ to resume the game and clear the terminal message.
     */
    while (true) {
        Command cmd = Terminal::GetCommand();
        if (cmd == Command::EXIT)
        {
            this->gameState = GameState::GAMEOVER;
            return;
        }
        else if (cmd == Command::UNDO)
        {
            Terminal::ClearMessage();
            return;
        }
    }

    //////////   TODO END   ////////////////////////////////////
}


/// @brief Move the player in the given direction.
/// @param dir
void Game::Move(Direction dir)
{
    //////////     TODO     ////////////////////////////////////
    /** Implement move.
     *  1. Push current map state to undo stack.
     *  2. Remove every ghost.
     *  3. Try push and move every player in the given direction.
     *    - the moving order is important
     *  4. Spawn ghosts.
     *  5. Check if the game’s clear condition is met, and change the game state.
     */

    //3
    // 1. Save current map state to undo stack
    Save();

    // 2. Remove every ghost

    // this->map->RemoveGhosts();

    // 3. Sort players before movement
    auto& players = this->map->objects[ObjectType::PLAYER];

    std::sort(players.begin(), players.end(), [dir](CellObjBase* a, CellObjBase* b) {
        int ar = a->parent->row, ac = a->parent->col;
        int br = b->parent->row, bc = b->parent->col;

        switch (dir) {
            case Direction::UP:
                return ar < br;  // 위에 있는 플레이어 먼저
            case Direction::DOWN:
                return ar > br;  // 아래에 있는 플레이어 먼저
            case Direction::LEFT:
                return ac < bc;  // 왼쪽에 있는 플레이어 먼저
            case Direction::RIGHT:
                return ac > bc;  // 오른쪽에 있는 플레이어 먼저
            default:
                return false;
        }
    });

    // 4. Move every player in order
    for (CellObjBase* obj : players) {
        Player* player = dynamic_cast<Player*>(obj);
        if (player) {
            player->TryPush(dir);
        }
    }

    // 5. Spawn ghosts

    // this->map->SpawnGhosts();

    // 6. Check clear condition
    if (this->map->IsCleared()) {
        this->gameState = GameState::CLEARED;
    }

    //////////   TODO END   ////////////////////////////////////
}


/// @brief Undo the last move.
void Game::Undo()
{
    //////////     TODO     ////////////////////////////////////
    /** Implement undo feature.
     *  1. Check if the undo stack is empty.
     *    - if empty, return.
     *  2. Pop the undo stack and retrieve previous map state.
     *  3. Load the map.
     */
    if (undoStack.empty()) return;
    std::string prev = undoStack.top();
    undoStack.pop();
    Load(prev);

    //////////   TODO END   ////////////////////////////////////
}
