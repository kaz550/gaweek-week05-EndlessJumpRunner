#include "ObstacleManager.h"
#include "DxLib.h"
#include <algorithm>

void ObstacleManager::Reset()
{
    m_obstacles.clear();
    m_spawnTimer = 0.0f;
    m_nextSpawnInterval = CreateNextSpawnInterval_();
}

void ObstacleManager::Update(float dt, float scrollSpeed)
{
    m_spawnTimer += dt;

    if (m_spawnTimer >= m_nextSpawnInterval)
    {
        SpawnObstacle_();
        m_spawnTimer = 0.0f;
        m_nextSpawnInterval = CreateNextSpawnInterval_();
    }

    for (auto& obstacle : m_obstacles)
    {
        obstacle.Update(dt, scrollSpeed);
    }

    RemoveDeadObstacles_();
}

void ObstacleManager::Draw() const
{
    for (const auto& obstacle : m_obstacles)
    {
        obstacle.Draw();
    }
}

bool ObstacleManager::CheckCollision(const Aabb& playerAabb) const
{
    for (const auto& obstacle : m_obstacles)
    {
        if (IsHitAabb(playerAabb, obstacle.GetAabb()))
        {
            return true;
        }
    }

    return false;
}

void ObstacleManager::SpawnObstacle_()
{
    const float height = CreateRandomHeight_();
    const float x = SCREEN_W + 40.0f;

    m_obstacles.emplace_back(x, GROUND_Y, OBSTACLE_WIDTH, height);
}

void ObstacleManager::RemoveDeadObstacles_()
{
    m_obstacles.erase(
        std::remove_if(
            m_obstacles.begin(),
            m_obstacles.end(),
            [](const Obstacle& obstacle)
            {
                return !obstacle.IsAlive();
            }
        ),
        m_obstacles.end()
    );
}

float ObstacleManager::CreateNextSpawnInterval_() const
{
    // 0.9〜1.7秒程度
    return 0.9f + static_cast<float>(GetRand(80)) / 100.0f;
}

float ObstacleManager::CreateRandomHeight_() const
{
    // 40〜110px程度
    return 40.0f + static_cast<float>(GetRand(70));
}