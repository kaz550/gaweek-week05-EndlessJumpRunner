#pragma once

class Input;

class Player
{
public:
    Player();

    void Reset(float x, float groundY);
    void Update(float dt, const Input& input);
    void Draw() const;

    float GetX() const { return m_x; }
    float GetY() const { return m_y; }
    float GetWidth() const { return m_width; }
    float GetHeight() const { return m_height; }
    bool IsGrounded() const { return m_isGrounded; }

private:
    void HandleJump_(const Input& input);
    void ApplyGravity_(float dt);
    void UpdatePosition_(float dt);
    void ClampToGround_();

private:
    float m_x = 0.0f;
    float m_y = 0.0f;
    float m_vy = 0.0f;

    float m_width = 40.0f;
    float m_height = 80.0f;

    float m_gravity = 2200.0f;
    float m_jumpVelocity = -820.0f;

    float m_groundY = 620.0f;
    bool m_isGrounded = false;
};