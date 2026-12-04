#pragma once
#include <Siv3D.hpp>
#include "EnemyBulletKinds.h"

class EnemyBullet
{
public:

	void Update();
	void Draw()const;
	void SetBulletImage(int imageID);
	void SetDead()
	{
		onDead = true;
	}

	Circle GetCollision() const;

    //弾発射受け取り
	EnemyBullet(Vec2 launchPos, Vec2 direction, double speed,int imageID);

	bool IsDead() const
	{
		return onDead;
	}

	

private:

	Texture bossBulletT1{ U"Image/BossAttackT1.png" };
	Texture bossBulletT2{ U"Image/BossAttackT2.png" };
	Texture bossBulletT3{ U"Image/BossAttackT3.png" };
	Texture bossBulletT4{ U"Image/BossAttackT4.png" };
	Texture bossBulletT5{ U"Image/BossAttackT5.png" };
	Texture bossBulletT6{ U"Image/BossAttackT6.png" };
	Texture bossBulletT7{ U"Image/BossAttackT7.png" };
	

	Vec2 bossBulletPos;//弾の位置
	Vec2 bossBulletDir;//弾の方向

	bool onDead = false;//弾削除フラグ

	double bossBulletSpeed = 500;//弾の速さ
	double bossBulletSize = 0.1;//弾の描写サイズ
	double bossBulletRadius = 10;//弾の当たり判定半径


	

};

