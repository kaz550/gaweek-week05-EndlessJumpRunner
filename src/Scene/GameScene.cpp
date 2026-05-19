#include "GameScene.h"
#include "SceneManager.h"

#include "../Input/Input.h"
#include "../Audio/Audio.h"
#include "DxLib.h"

GameScene::GameScene(SceneManager* mgr)
    : m_mgr(mgr)
{
}

void GameScene::Enter()
{
    m_distance = 0.0f;
    m_isGameOver = false;

    m_player.Reset(PLAYER_START_X, static_cast<float>(GROUND_Y));
}

void GameScene::Update(float dt, const Input& input)
{
    if (m_isGameOver)
    {
        if (input.Triggered(Action::Decide))
        {
            m_mgr->RequestChange(SceneType::Result);
        }
        return;
    }

    UpdateGame_(dt, input);
}

void GameScene::Draw()
{
    DrawBox(0, 0, SCREEN_W, SCREEN_H, GetColor(20, 20, 30), TRUE);

    DrawBox(0, GROUND_Y, SCREEN_W, SCREEN_H, GetColor(70, 110, 70), TRUE);
    DrawLine(0, GROUND_Y, SCREEN_W, GROUND_Y, GetColor(255, 255, 255));

    for (int x = 0; x < SCREEN_W; x += 64)
    {
        DrawLine(x, GROUND_Y, x + 24, GROUND_Y - 20, GetColor(90, 140, 90));
    }

    m_player.Draw();

    DrawFormatString(24, 24, GetColor(255, 255, 255), "SCORE : %.0f", m_distance);
    DrawString(24, 56, "Week5 Day2 - Variable Jump", GetColor(220, 220, 220));
    DrawString(24, 88, "Space : Jump / Hold to jump higher", GetColor(220, 220, 220));
    DrawString(24, 120, "B : Debug GameOver", GetColor(220, 220, 220));

    DrawFormatString(24, 176, GetColor(180, 180, 180), "PlayerY  : %.1f", m_player.GetY());
    DrawFormatString(24, 208, GetColor(180, 180, 180), "VelocityY: %.1f", m_player.GetVelocityY());
    DrawFormatString(24, 240, GetColor(180, 180, 180), "Grounded : %s", m_player.IsGrounded() ? "true" : "false");
    DrawFormatString(24, 272, GetColor(180, 180, 180), "Holding  : %s", m_player.IsJumpHolding() ? "true" : "false");

    if (m_isGameOver)
    {
        DrawBox(340, 260, 940, 420, GetColor(0, 0, 0), TRUE);
        DrawString(560, 300, "GAME OVER", GetColor(255, 100, 100));
        DrawString(450, 350, "PRESS DECIDE TO RESULT", GetColor(255, 255, 255));
    }
}

void GameScene::UpdateGame_(float dt, const Input& input)
{
    m_player.Update(dt, input);

    // Day2でもまだスクロール速度クラスは用意しないため、仮の速度で距離だけ加算する
    m_distance += 220.0f * dt;

    // Result遷移確認用のデバッグGameOver
    if (CheckHitKey(KEY_INPUT_B))
    {
        RequestGameOver_();
    }
}

void GameScene::RequestGameOver_()
{
    if (m_isGameOver)
    {
        return;
    }

    m_isGameOver = true;

    m_mgr->Context().lastScore = m_distance;
    m_mgr->Context().resultKind = ResultKind::GameOver;
    m_mgr->Context().stageIndex = 0;

    Audio::Instance().PlaySe("hit");
}