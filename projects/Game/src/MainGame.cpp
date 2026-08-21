// CreateDefaultScene.cpp
// デフォルトのシーンを生成します

#include <numbers>

#include <UniDx.h>
#include <UniDx/Scene.h>
#include <UniDx/PrimitiveRenderer.h>
#include <UniDx/GltfModel.h>
#include <UniDx/Canvas.h>
#include <UniDx/TextMesh.h>
#include <UniDx/Font.h>
#include <UniDx/Image.h>
#include <UniDx/LightManager.h>

#include "CameraController.h"
#include "Player.h"
#include "LightController.h"

#include <thread>
#include "MainGame.h"


using namespace std;
using namespace UniDx;


void MainGame::createMap()
{
    // マテリアルの作成
    auto wallMat = std::make_shared<Material>();
    auto floorMat = std::make_shared<Material>();
    auto coinMat = std::make_shared<Material>();

    auto goalMat = std::make_shared<Material>();

    // シェーダを指定してコンパイル
    wallMat->shader->compile<VertexPNT>(u8"resource/AlbedoShadeSpec.hlsl");
    floorMat->shader->compile<VertexPNT>(u8"resource/AlbedoShadeSpec.hlsl");
    floorMat->color = Color(0.85f, 0.8f, 0.85f);

    coinMat->shader->compile<VertexPNT>(u8"resource/AlbedoShadeSpec.hlsl");
    coinMat->color = Color(1.0f, 0.9f, 0.1f);

    goalMat->shader->compile<VertexPNT>(u8"resource/AlbedoShadeSpec.hlsl");
    goalMat->color = Color(0.2f, 1.0f, 0.2f);

    // 床テクスチャ作成
    auto floorTex = std::make_shared<Texture>();
    floorTex->Load(u8"resource/floor.png");
    floorMat->AddTexture(std::move(floorTex));


    // マップ親
    auto map = make_unique<GameObject>();


    // 足場生成関数
    auto createPlatform = [&](Vector3 pos, Vector3 scale)
        {
            auto platform = make_unique<GameObject>(
                u8"足場",
                CubeRenderer::create<VertexPNT>(floorMat),
                make_unique<AABBCollider>()
            );

            platform->transform->localPosition = pos;
            platform->transform->localScale = scale;

            Transform::SetParent(move(platform), map->transform);
        };

    // スタート地点の床

    createPlatform(
        Vector3(0, -0.5f, 0),
        Vector3(5, 1, 5)
    );


    // アスレチック足場

    createPlatform(
        Vector3(2, 1, 5),
        Vector3(2, 0.5f, 2)
    );

    createPlatform(
        Vector3(-3, 1.5f, 9),
        Vector3(2, 0.5f, 2)
    );

    createPlatform(
        Vector3(1, 2.5f, 13),
        Vector3(2, 0.5f, 2)
    );

    createPlatform(
        Vector3(4, 3, 17),
        Vector3(2, 0.5f, 2)
    );

    createPlatform(
        Vector3(-2, 4, 21),
        Vector3(2, 0.5f, 2)
    );

    createPlatform(
        Vector3(-5, 5, 25),
        Vector3(2, 0.5f, 2)
    );

    createPlatform(
        Vector3(-1, 6, 29),
        Vector3(2, 0.5f, 2)
    );

    createPlatform(
        Vector3(3, 7, 33),
        Vector3(2, 0.5f, 2)
    );

    createPlatform(
        Vector3(5, 8, 37),
        Vector3(2, 0.5f, 2)
    );

    createPlatform(
        Vector3(1, 9, 41),
        Vector3(2, 0.5f, 2)
    );

    createPlatform(
        Vector3(-3, 10, 45),
        Vector3(2, 0.5f, 2)
    );

    createPlatform(
        Vector3(2, 11, 49),
        Vector3(3, 0.5f, 3)
    );


    // ゴール
    auto goal = make_unique<GameObject>(
        u8"Goal",
        CubeRenderer::create<VertexPNT>(goalMat),
        make_unique<AABBCollider>()
    );

    goal->transform->localPosition = Vector3(0, 12, 55);
    goal->transform->localScale = Vector3(3, 0.5f, 3);

    Transform::SetParent(move(goal), map->transform);

    // コイン生成関数
    auto createCoin = [&](Vector3 pos)
        {
            auto rb = make_unique<Rigidbody>();
            rb->gravityScale = 0;
            rb->mass = numeric_limits<float>::infinity();

            auto coin = make_unique<GameObject>(
                u8"Coin",
                CubeRenderer::create<VertexPNT>(coinMat),
                move(rb),
                make_unique<SphereCollider>()
            );

            coin->transform->localPosition = pos;
            coin->transform->localScale = Vector3(0.5f, 0.5f, 0.5f);

            Transform::SetParent(move(coin), map->transform);
        };

    // コイン
    createCoin(Vector3(2, 2.0f, 5));
    createCoin(Vector3(-3, 2.5f, 9));
    createCoin(Vector3(1, 3.5f, 13));
    createCoin(Vector3(4, 4.0f, 17));
    createCoin(Vector3(-2, 5.0f, 21));
    createCoin(Vector3(-5, 6.0f, 25));
    createCoin(Vector3(-1, 7.0f, 29));
    createCoin(Vector3(3, 8.0f, 33));
    createCoin(Vector3(5, 9.0f, 37));
    createCoin(Vector3(1, 10.0f, 41));
    createCoin(Vector3(-3, 11.0f, 45));

    mapObj = move(map);
}



unique_ptr<UniDx::Scene> MainGame::CreateScene()
{
    // -- プレイヤー --
    auto playerObj = make_unique<GameObject>(u8"プレイヤー",
        make_unique<GltfModel>(),
        make_unique<Rigidbody>(),
        make_unique<SphereCollider>(Vector3(0, 0.5f, 0)),
        make_unique<Player>()
        );
    auto model = playerObj->GetComponent<GltfModel>(true);
    model->Load<VertexSkin>(
        u8"resource/ModularCharacterPBR.glb",
        u8"resource/SkinBasic.hlsl");
    playerObj->transform->localPosition = Vector3(0, 0, 0);
    playerObj->transform->localRotation = Quaternion::Euler(0, 180, 0);

    // -- カメラ --
    auto cameraBehaviour = make_unique<CameraController>();
    cameraBehaviour->player = playerObj->GetComponent<Player>(true);

    // -- ライト --
    LightManager::getInstance()->ambientColor = Color(0.4f, 0.4f, 0.4f, 1.0f);
    auto light = make_unique<GameObject>(u8"ディレクショナルライト", make_unique<Light>());
    light->transform->localPosition = Vector3(4, 3, -3);
    light->transform->localRotation = Quaternion::Euler(30, 60, 0.0f);

    // -- UI --
    auto font = make_shared<Font>();
    font->Load(u8"resource/M PLUS 1.spritefont");
    auto textMesh = make_unique<TextMesh>();
    textMesh->font = font;
    textMesh->text = u8"WASD:いどう\nIJKL:カメラ";

    auto textObj = make_unique<GameObject>(u8"テキスト", textMesh);
    textObj->transform->localPosition = Vector3(100, 20, 0);
    textObj->transform->localScale = Vector3(0.6f, 0.6f, 1.0f);

    auto scoreMesh = make_unique<TextMesh>();
    scoreMesh->font = font;
    scoreMesh->text = u8"Reach the Goal!";
    scoreTextMesh = scoreMesh.get();

    auto scoreTextObj = make_unique<GameObject>(u8"スコア", scoreMesh);
    scoreTextObj->transform->localPosition = Vector3(480, 20, 0);

    auto canvas = make_unique<Canvas>();
    canvas->LoadDefaultMaterial(u8"resource");

    // -- マップデータ --
    createMap();

    // シーンを作って戻す
    return make_unique<Scene>(

        make_unique<GameObject>(u8"オブジェクトルート",
            move(playerObj),
            move(mapObj)
        ),

        move(light),

        make_unique<GameObject>(u8"カメラルート", Vector3(0, 3, -5),
            make_unique<Camera>(),
            move(cameraBehaviour)
        ),

        make_unique<GameObject>(u8"UI",
            move(canvas),
            move(textObj),
            move(scoreTextObj)
        )
    );
}


MainGame::~MainGame()
{
}


void MainGame::AddScore(int n)
{
    score += n;
    scoreTextMesh->text = ToString(score);
}

void MainGame::Clear()
{
    isClear = true;
    scoreTextMesh->text = u8"CLEAR!";
}
