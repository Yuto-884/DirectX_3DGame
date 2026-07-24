#pragma once

#include <UniDx.h>

using namespace UniDx;

namespace UniDx
{
    class Scene;
    class TextMesh;
}

class MainGame : public UniDx::Singleton<MainGame>
{
public:
    virtual ~MainGame();

    void AddScore(int n);
    void Clear();

    bool IsClear()
    {
        return isClear;
    }

    unique_ptr<UniDx::Scene> CreateScene();


protected:
    int score = 0;
    bool isClear = false;
    unique_ptr<UniDx::GameObject> mapObj;
    UniDx::TextMesh* scoreTextMesh;

    void createMap();
};