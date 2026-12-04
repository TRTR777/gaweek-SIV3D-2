#include "stdafx.h"
#include "EnemyBulletKinds.h"

void EnemyBulletKinds::SetType(BulletType type)
{
	bulletType = type;
}

EnemyBulletKinds::BulletType EnemyBulletKinds::GetType() const
{
	return bulletType;
}

void EnemyBulletKinds::SetBossType(BossType type)
{
	bossType = type;
}

//ボスごとの弾速
double EnemyBulletKinds::GetSpeed() const
{
	if (bossType == BossType::BossT1)
	{
		switch (bulletType)
		{
		case BulletType::Aim:
			return AimSpT1;

		case BulletType::Spread:
			return SpreadSpT1;

		case BulletType::Rapid:
			return  RapidSpT1;

		case BulletType::Tentacle:
			return TentacleSp;

		case BulletType::Flame:
			return FlaemSp;

		case BulletType::Meteorite:
			return MeteoriteSp;

		default:
			return BaseSpeed;
		}
	}

	if (bossType == BossType::BossT2)
	{
		switch (bulletType)
		{
		case BulletType::Aim:
			return AimSpT2;

		case BulletType::Spread:
			return SpreadSpT2;

		case BulletType::Rapid:
			return RapidSpT2;

		case BulletType::Flotsam:
			return FlotsamSp;

		case BulletType::Razer:
			return RazerSp;

		default:
			return BaseSpeed;
		}
	}

	return BaseSpeed;
}
