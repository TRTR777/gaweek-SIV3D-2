#pragma once
#include <Siv3D.hpp>

class EnemyBullet
{
public:

	//弾の初期設定
	EnemyBullet(Vec2 launchPos,Vec2 direction,double speed,int damage,int imageID);

	void Update();
	void Draw() const;
	void SetDead()
	{
		onDead = true;
	}

	//情報取得
	Circle GetCollision() const;
	int GetDamage() const;

	bool IsDead() const
	{
		return onDead;
	}

private:

	//Boss弾画像
	Texture bossBulletT1{ U"Image/BossAttackT1.png" };
	Texture bossBulletT2{ U"Image/BossAttackT2.png" };
	Texture bossBulletT3{ U"Image/BossAttackT3.png" };
	Texture bossBulletT4{ U"Image/BossAttackT4.png" };
	Texture bossBulletT5{ U"Image/BossAttackT5.png" };
	Texture bossBulletT6{ U"Image/BossAttackT6.png" };
	Texture bossBulletT7{ U"Image/BossAttackT7.png" };

	//弾の情報
	Vec2 bossBulletPos;
	Vec2 bossBulletDir;

	double bossBulletSpeed;
	double bossBulletSize;
	double bossBulletRadius;

	int damage;
	int imageID;

	//削除フラグ
	bool onDead = false;

	static constexpr double DefaultBulletSize = 0.1;
	static constexpr double DefaultBulletRadius = 10.0;

	static constexpr double ScreenWidth = 1280.0;
	static constexpr double ScreenHeight = 720.0;
	static constexpr double OutFrame = 100.0;

	static constexpr int MinImageID = 1;
	static constexpr int MaxImageID = 7;
};

