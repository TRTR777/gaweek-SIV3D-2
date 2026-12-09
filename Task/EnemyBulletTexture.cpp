#include "stdafx.h"
#include "EnemyBulletTexture.h"

//Texture配列を取得
std::array<Texture, EnemyBulletTexture::
TextureCount>&EnemyBulletTexture::GetTextures()
{
	//初めて呼び出されたときに生成
	static std::array<Texture, TextureCount> textures;

	return textures;
}

//初期設定
void EnemyBulletTexture::Initialize()
{
	auto& textures = GetTextures();

	textures[0] = Texture{ U"Image/BossAttackT1.png" };
	textures[1] = Texture{ U"Image/BossAttackT2.png" };
	textures[2] = Texture{ U"Image/BossAttackT3.png" };
	textures[3] = Texture{ U"Image/BossAttackT4.png" };
	textures[4] = Texture{ U"Image/BossAttackT5.png" };
	textures[5] = Texture{ U"Image/BossAttackT6.png" };
	textures[6] = Texture{ U"Image/BossAttackT7.png" };
}

//画像取得
const Texture& EnemyBulletTexture::GetImage(int imageID)
{
	return GetTextures()[imageID - 1];
}
