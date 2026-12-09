# include <Siv3D.hpp> // Siv3D v0.6.16
# include "Game.h"
#include"Player.h"
#include"Bullet.h"
#include "EnemyBulletTexture.h"


void Main()
{
	Window::Resize(1920, 1080);

	Bullet::InitializeTextures();//弾画像を事前読み込み
	EnemyBulletTexture::Initialize();//敵弾画像を事前読み込み

	Game game;

	while (System::Update())
	{
		game.Update();
		game.Draw();
	}
}


