#include "stdafx.h"
#include "EnemyBulletKinds.h"

// 初期設定
void EnemyBulletKinds::Initialize(BossType boss)
{
	bossType = boss;

	SetAttackData();
}

// 攻撃種類の設定
void EnemyBulletKinds::SetAttackType(AttackType type)
{
	attackType = type;

	SetAttackData();
}

// 攻撃性能の設定
void EnemyBulletKinds::SetAttackData()
{
	// 初期値
	damage = 10;
	bulletSpeed = 300.0;

	bulletCount = 1;
	spreadAngle = 0.0;
	rapidInterval = 0.1;

	if (bossType == BossType::BossT1)
	{
		switch (attackType)
		{
		case AttackType::Aim:
			damage = 10;
			bulletCount = 1;
			break;

		case AttackType::Spread:
			damage = 8;
			bulletCount = 5;
			spreadAngle = 45.0;
			break;

		case AttackType::Rapid:
			damage = 5;
			bulletCount = 3;
			rapidInterval = 0.1;
			break;
		}
	}

	else if (bossType == BossType::BossT2)
	{
		switch (attackType)
		{
		case AttackType::Aim:
			damage = 12;
			bulletCount = 1;
			break;

		case AttackType::Spread:
			damage = 8;
			bulletCount = 5;
			spreadAngle = 60.0;
			break;

		case AttackType::Rapid:
			damage = 5;
			bulletCount = 3;
			rapidInterval = 0.1;
			break;
		}
	}
}

//データ取得処理	
EnemyBulletKinds::BossType EnemyBulletKinds::GetBossType() const
{
	return bossType;
}

EnemyBulletKinds::AttackType EnemyBulletKinds::GetAttackType() const
{
	return attackType;
}

int EnemyBulletKinds::GetDamage() const
{
	return damage;
}

double EnemyBulletKinds::GetBulletSpeed() const
{
	return bulletSpeed;
}

int EnemyBulletKinds::GetBulletCount() const
{
	return bulletCount;
}

double EnemyBulletKinds::GetSpreadAngle() const
{
	return spreadAngle;
}

double EnemyBulletKinds::GetRapidInterval() const
{
	return rapidInterval;
}
