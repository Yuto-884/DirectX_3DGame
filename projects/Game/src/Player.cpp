#pragma once

#include "Player.h"

#include <UniDx/Input.h>
#include <UniDx/Collider.h>
#include <UniDx/Time.h>
#include <UniDx/PrimitiveRenderer.h>

#include "MainGame.h"

using namespace DirectX;
using namespace UniDx;

const float fallGravity = 2.0f;


namespace
{
    const StringId CoinName = StringId::intern("Coin");
    const StringId GoalName = StringId::intern("Goal");
    const float jumpSpeed = 6.0f;
}


void Player::OnEnable()
{
    rb = GetComponent<Rigidbody>(true);
    assert(rb != nullptr);

    GetComponent<Collider>(true)->bounciness = 0.0f;

    // 初期位置保存
    startPosition = rb->position;
}


void Player::Update()
{
    if (MainGame::getInstance()->IsClear())
    {
        rb->linearVelocity = Vector3::zero;
        return;
    }

    const float moveSpeed = 5;

    // 操作方向
    Vector3 cont = Vector3::zero;
    if (Input::GetKey(Keyboard::A))
    {
        cont.x = -1.0f;
    }
    else if (Input::GetKey(Keyboard::D))
    {
        cont.x = 1.0f;
    }
    else
    {
        cont.x = 0.0f;
    }

    if (Input::GetKey(Keyboard::S))
    {
        cont.z = -1.0f;
    }
    else if (Input::GetKey(Keyboard::W))
    {
        cont.z = 1.0f;
    }
    else
    {
        cont.z = 0.0f;
    }
    cont = cont.normalized();

    // カメラ方向を考慮して速度ベクトルを計算
    Vector3 camF = Camera::main->transform->forward;
    float camAngle = std::atan2(camF.x, camF.z) * UniDx::Rad2Deg;
    Vector3 velocity = cont * moveSpeed * Quaternion::AngleAxis(camAngle, Vector3::up);
    float vAngle = std::atan2(velocity.x, velocity.z) * UniDx::Rad2Deg;

    //ジャンプ
    if (Input::GetKeyDown(Keyboard::Space) && isGrounded)
    {
        velocity.y = jumpSpeed;
        isGrounded = false;
    }
    else
    {
        velocity.y = rb->linearVelocity.y;

        // 落下中は少し早く落とす
        if (velocity.y < 0)
        {
            velocity.y -= fallGravity * Time::deltaTime;
        }
    }

    rb->linearVelocity = velocity;

    // 移動している方向を向く
    if (cont != Vector3::zero)
    {
        rb->rotation = Quaternion::Euler(0, vAngle, 0);
    }


    // 落下したらリスポーン
    Vector3 pos = transform->position;

    if (pos.y < -10.0f)
    {
        rb->position = startPosition;
        rb->linearVelocity = Vector3::zero;

        isGrounded = false;
    }
}


void Player::OnTriggerEnter(Collider* other)
{
}


void Player::OnTriggerStay(Collider* other)
{
}


void Player::OnTriggerExit(Collider* other)
{
}


// コライダーに当たったときのコールバック
void Player::OnCollisionEnter(const Collision& collision)
{
    Debug::Log("Hit");

    if (collision.collider->name == CoinName)
    {
        MainGame::getInstance()->AddScore(1);
        Destroy(collision.collider->gameObject);
    }
    else if (collision.collider->name == GoalName)
    {
        MainGame::getInstance()->Clear();
    }
}


void Player::OnCollisionStay(const Collision& collision)
{
    isGrounded = true;
}

void Player::OnCollisionExit(const Collision& collision)
{
}

