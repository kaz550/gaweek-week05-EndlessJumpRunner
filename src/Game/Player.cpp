#include "Player.h"
#include "../Input/Input.h"
#include "DxLib.h"

Player::Player()
{
}

void Player::Reset(float x, float groundY)
{
    m_x = x;
    m_groundY = groundY;
    m_y = m_groundY - m_height;
    m_vy = 0.0f;
    m_isGrounded = true;
}

void Player::Update(float dt, const Input& input)
{
    HandleJump_(input);
    ApplyGravity_(dt);
    UpdatePosition_(dt);
    ClampToGround_();
}

void Player::Draw() const
{
    const int left = static_cast<int>(m_x);
    const int top = static_cast<int>(m_y);
    const int right = static_cast<int>(m_x + m_width);
    const int bottom = static_cast<int>(m_y + m_height);

    DrawBox(left, top, right, bottom, GetColor(255, 80, 80), TRUE);
    DrawBox(left + 8, top + 8, right - 8, top + 18, GetColor(255, 220, 220), TRUE);
}

void Player::HandleJump_(const Input& input)
{
    if (m_isGrounded && CheckHitKey(KEY_INPUT_SPACE))
    {
        m_vy = m_jumpVelocity;
        m_isGrounded = false;
    }
}

void Player::ApplyGravity_(float dt)
{
    if (!m_isGrounded)
    {
        m_vy += m_gravity * dt;
    }
}

void Player::UpdatePosition_(float dt)
{
    m_y += m_vy * dt;
}

void Player::ClampToGround_()
{
    const float footY = m_y + m_height;

    if (footY >= m_groundY)
    {
        m_y = m_groundY - m_height;
        m_vy = 0.0f;
        m_isGrounded = true;
    }
    else
    {
        m_isGrounded = false;
    }
}