#pragma once
#include <Siv3D.hpp>
#include <array>

class EnemyBulletTexture
{
public:

	static void Initialize();
	static const Texture& GetImage(int imageID);

private:

	static constexpr size_t TextureCount = 7;

	//Textureを取得するための配列
	static std::array<Texture, TextureCount>& GetTextures();
};
