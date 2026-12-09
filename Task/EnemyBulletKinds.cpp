#include "stdafx.h"
#include "EnemyBulletKinds.h"


void EnemyBulletKinds::Update()
{

	//弾の更新
	for (auto& bullet : enemyBullets)
	{
		bullet.Update();
	}

	//消滅した弾を削除
	enemyBullets.erase(std::remove_if(enemyBullets.begin(),enemyBullets.end(),
	[](const EnemyBullet& bullet){return bullet.IsDead();}),enemyBullets.end());

	//連射処理
	if (isRapid)
	{

		rapidTimer += Scene::DeltaTime();

		if (rapidTimer >= rapidInterval)
		{

			rapidTimer = RapidCountReset;
			AimAttack();
			rapidCount++;

			if (rapidCount >= bulletCount)
			{
				isRapid = false;
			}
		}
	}
}


void EnemyBulletKinds::Draw() const
{
	for (const auto& bullet : enemyBullets)
	{
		bullet.Draw();
	}
}

//初期設定
void EnemyBulletKinds::Initialize(BossType boss)
{

	bossType = boss;

	enemyBullets.reserve(MaxBulletCount);//弾の保存領域を事前確保

	SetAttackData();
}

//攻撃種類の設定
void EnemyBulletKinds::SetAttackType(AttackType type)
{

	attackType = type;

	SetAttackData();
}

//攻撃性能の設定
void EnemyBulletKinds::SetAttackData()
{

	//初期化
	damage = DefaultDamage;
	bulletSpeed = DefaultBulletSpeed;

	bulletCount = DefaultBulletCount;
	spreadAngle = DefaultSpreadAngle;
	rapidInterval = DefaultRapidInterval;

	//ボスT1
	if (bossType == BossType::BossT1)
	{

		switch (attackType)
		{
		case AttackType::Aim:

			damage = AimDamageT1;
			break;

		case AttackType::Spread:

			damage = SpreadDamageT1;
			bulletCount = SpreadCountT1;
			spreadAngle = SpreadAngleT1;
			break;

		case AttackType::Rapid:

			damage = RapidDamageT1;
			bulletCount = RapidCountT1;
			rapidInterval = RapidIntervalT1;
			break;

		default:
			break;
		}
	}

	//ボスT2
	else if (bossType == BossType::BossT2)
	{

		switch (attackType)
		{
		case AttackType::Aim:

			damage = AimDamageT2;
			break;

		case AttackType::Spread:

			damage = SpreadDamageT2;
			bulletCount = SpreadCountT2;
			spreadAngle = SpreadAngleT2;
			break;

		case AttackType::Rapid:

			damage = RapidDamageT2;
			bulletCount = RapidCountT2;
			rapidInterval = RapidIntervalT2;
			break;

		default:
			break;
		}
	}
}

//攻撃分岐処理
void EnemyBulletKinds::ExecuteAttack()
{

	switch (attackType)
	{
	case AttackType::Aim:
		AimAttack();
		break;

	case AttackType::Spread:
		SpreadAttack();
		break;

	case AttackType::Rapid:
		RapidAttack();
		break;

	default:
		break;
	}
}

//狙い撃ち攻撃
void EnemyBulletKinds::AimAttack()
{

	Vec2 direction = (playerPos - bossPos).normalized();
	enemyBullets.emplace_back(bossPos,direction, bulletSpeed, damage,AimImageID);
}

//拡散攻撃
void EnemyBulletKinds::SpreadAttack()
{

	Vec2 baseDirection = (playerPos - bossPos).normalized();

	double halfAngle = spreadAngle / SpreadAngleDivision;

	for (int i = 0; i < bulletCount; i++)
	{
		double angle = -halfAngle;

		if (bulletCount > SpreadCountDivision)
		{
			angle += spreadAngle * i / (bulletCount - SpreadCountDivision);
		}

		Vec2 direction = baseDirection.rotated(angle * DegreesToRadians);
		enemyBullets.emplace_back(bossPos,direction,bulletSpeed,damage,SpreadImageID);
	}
}

//連射攻撃
void EnemyBulletKinds::RapidAttack()
{

	if (!isRapid)
	{

		isRapid = true;
		rapidCount = RapidCountReset;
		rapidTimer = RapidCountReset;

		//最初の1発を即座に発射
		AimAttack();
		rapidCount++;

		//必要な弾数を撃ち終わったら終了
		if (rapidCount >= bulletCount)
		{
			isRapid = false;
		}
	}
}

//弾数取得
int EnemyBulletKinds::GetBulletCount() const
{
	return bulletCount;
}

//ダメージ取得
int EnemyBulletKinds::GetDamage() const
{
	return damage;
}

//弾速取得
double EnemyBulletKinds::GetBulletSpeed() const
{
	return bulletSpeed;
}

//拡散角度取得
double EnemyBulletKinds::GetSpreadAngle() const
{
	return spreadAngle;
}

//連射間隔取得
double EnemyBulletKinds::GetRapidInterval() const
{
	return rapidInterval;
}

//ボスの種類取得
EnemyBulletKinds::BossType EnemyBulletKinds::GetBossType() const
{
	return bossType;
}

//攻撃種類取得
EnemyBulletKinds::AttackType EnemyBulletKinds::GetAttackType() const
{
	return attackType;
}

void EnemyBulletKinds::SetBossPos(Vec2 pos)
{
	bossPos = pos;
}

void EnemyBulletKinds::SetPlayerPos(Vec2 pos)
{
	playerPos = pos;
}

const std::vector<EnemyBullet>& EnemyBulletKinds::GetBullets() const
{
	return enemyBullets;
}
