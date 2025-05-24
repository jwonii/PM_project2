#ifndef GAME_HPP_INCLUDED
#define GAME_HPP_INCLUDED

#include <memory>
#include <stack>

#include "Map.hpp"
#include "Enums.hpp"
#include "cellobj/Player.hpp"

class Game
{
private:
    Map* map = nullptr;

    std::string levelName;

    void Start();
    void Update();
    void End();

    void LoadFromFile(std::string filename);
    void Load(std::string serializedMap);
    void Save();
    void AskExit();

    void Move(Direction dir);
    void Undo();

    std::stack<std::string> undoStack;

public:
    GameState gameState = GameState::GAMEOVER;

    Game(std::string levelName);
    ~Game();

    void Run();
};

#endif  // GAME_HPP_INCLUDED
