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
    m_scrollSpeed = BASE_SCROLL_SPEED;
    m_scrollOffset = 0.0f;
    m_elapsedTime = 0.0f;
    m_isGameOver = false;

    m_background.Reset();
    m_player.Reset(PLAYER_START_X, static_cast<float>(GROUND_Y));
    m_obstacleManager.Reset();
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
    m_background.Draw();

    DrawGround_();

    m_obstacleManager.Draw();
    m_player.Draw();

    DrawFormatString(24, 24, GetColor(255, 255, 255), "SCORE : %.0f", m_distance);
    DrawString(24, 56, "Week5 Day6 - Parallax", GetColor(220, 220, 220));
    DrawString(24, 88, "Space : Jump / Hold to jump higher", GetColor(220, 220, 220));
    DrawString(24, 120, "Hit obstacle : GameOver", GetColor(220, 220, 220));

    DrawFormatString(24, 176, GetColor(180, 180, 180), "PlayerY       : %.1f", m_player.GetY());
    DrawFormatString(24, 208, GetColor(180, 180, 180), "VelocityY     : %.1f", m_player.GetVelocityY());
    DrawFormatString(24, 240, GetColor(180, 180, 180), "Grounded      : %s", m_player.IsGrounded() ? "true" : "false");
    DrawFormatString(24, 272, GetColor(180, 180, 180), "Holding       : %s", m_player.IsJumpHolding() ? "true" : "false");
    DrawFormatString(24, 304, GetColor(180, 180, 180), "ScrollSpeed   : %.1f", m_scrollSpeed);
    DrawFormatString(24, 336, GetColor(180, 180, 180), "ObstacleCount : %d", m_obstacleManager.GetObstacleCount());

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
    UpdateScroll_(dt);

    m_background.Update(dt, m_scrollSpeed);
    m_obstacleManager.Update(dt, m_scrollSpeed);

    if (m_obstacleManager.CheckCollision(m_player.GetAabb()))
    {
        RequestGameOver_();
    }
}

void GameScene::UpdateScroll_(float dt)
{
    m_elapsedTime += dt;

    m_scrollSpeed = BASE_SCROLL_SPEED + m_elapsedTime * SPEED_UP_RATE;

    if (m_scrollSpeed > MAX_SCROLL_SPEED)
    {
        m_scrollSpeed = MAX_SCROLL_SPEED;
    }

    m_scrollOffset += m_scrollSpeed * dt;

    if (m_scrollOffset >= GROUND_PATTERN_INTERVAL)
    {
        m_scrollOffset -= GROUND_PATTERN_INTERVAL;
    }

    m_distance += m_scrollSpeed * dt;
}

void GameScene::DrawGround_() const
{
    DrawBox(0, GROUND_Y, SCREEN_W, SCREEN_H, GetColor(70, 110, 70), TRUE);
    DrawLine(0, GROUND_Y, SCREEN_W, GROUND_Y, GetColor(255, 255, 255));

    for (float x = -m_scrollOffset; x < SCREEN_W + GROUND_PATTERN_INTERVAL; x += GROUND_PATTERN_INTERVAL)
    {
        const int ix = static_cast<int>(x);
        DrawLine(ix, GROUND_Y, ix + 24, GROUND_Y - 20, GetColor(90, 140, 90));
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