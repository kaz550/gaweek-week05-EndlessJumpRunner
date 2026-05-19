#pragma once
#include "IScene.h"
#include "SceneContext.h"
#include "../Game/Player.h"

class SceneManager;
class Input;

class GameScene : public IScene
{
public:
    explicit GameScene(SceneManager* mgr);

    void Enter() override;
    void Update(float dt, const Input& input) override;
    void Draw() override;

private:
    void UpdateGame_(float dt, const Input& input);
    void RequestGameOver_();

private:
    static constexpr int SCREEN_W = 1280;
    static constexpr int SCREEN_H = 720;
    static constexpr int GROUND_Y = 620;
    static constexpr float PLAYER_START_X = 220.0f;

private:
    SceneManager* m_mgr = nullptr;

    Player m_player;

    float m_distance = 0.0f;
    bool m_isGameOver = false;
};