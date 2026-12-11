#include "stdafx.h"
#include "Enemy.h"


void Enemy::Update()
{

	//ボスとプレイヤーの位置を攻撃管理側に渡す
	bulletKinds.SetBossPos(bossPos);
	bulletKinds.SetPlayerPos(playerPos);

	UpdateAttack();//攻撃処理
	bulletKinds.Update();//弾の更新
}

void Enemy::Draw()const
{

	if (BossType1)
	{
		BossT1.scaled(sizeBoosT1).drawAt(bossPos);
	}

	else if(BossType2)
	{
		BossT2.scaled(sizeBoosT2).drawAt(bossPos);
	}

	bulletKinds.Draw();//弾の描写
}

//ボスの種類に応じて弾の種類を初期化
void Enemy::Initialize()
{

	if (BossType1)
	{
		bulletKinds.Initialize(EnemyBulletKinds::BossType::BossT1);
	}
	else if (BossType2)
	{
		bulletKinds.Initialize(EnemyBulletKinds::BossType::BossT2);
	}
}

//ダメージ処理
void Enemy::onDamage(int damage)
{

	//HP最低を0に設定
	onHealth -= damage;

	if (onHealth < minHealth)
	{
		onHealth = minHealth;
	}
}

//当たり判定
RectF Enemy::GetCollision() const
{

	//画像に合わせた当たり判定
	if (BossType1)
	{
		const Vec2 imageSize = BossT1.size() * sizeBoosT1;//画像計算BossT1

		return RectF{ bossPos.x - imageSize.x / Division,bossPos.y - imageSize.y / Division,imageSize.x,imageSize.y };
	}

	if (BossType2)
	{
		const Vec2 imageSize = BossT2.size() * sizeBoosT2;//画像計算BossT2

		return RectF{ bossPos.x - imageSize.x / Division,bossPos.y - imageSize.y / Division,imageSize.x,imageSize.y };
	}
	
	return RectF{ bossPos,Vec2{Reset,Reset} };
}

//死亡判定
bool Enemy::onDead() const
{

	return (onHealth <= minHealth);
}

//攻撃処理
void Enemy::UpdateAttack()
{

	attackTimer += Scene::DeltaTime();

	//インターバル終了後攻撃再抽選
	if (attackTimer>=attackInterval)
	{
		attackTimer = AttackTimerReset;

		ExecuteAttack();
	}
}

void Enemy::ExecuteAttack()
{

	if (BossType1)
	{
		SelectBossAttackT1();
	}
	else if (BossType2)
	{
		SelectBossAttackT2();
	}

	bulletKinds.SetAttackType(selectedAttack);//攻撃種類を渡す
	bulletKinds.ExecuteAttack();//攻撃実行
}

//BossT1の攻撃抽選
void Enemy::SelectBossAttackT1()
{

	const int randomValue = Random(1, TotalProbabilityT1);

	if (randomValue <= AimT1)
	{
		selectedAttack = EnemyBulletKinds::AttackType::Aim;
	}
	else if (randomValue <= AimT1 + SpreadT1)
	{
		selectedAttack = EnemyBulletKinds::AttackType::Spread;
	}
	else if (randomValue <= AimT1 + SpreadT1 + RapidT1)
	{
		selectedAttack = EnemyBulletKinds::AttackType::Rapid;
	}
	else if (randomValue <= AimT1 + SpreadT1 + RapidT1 + Tentacle)
	{
		selectedAttack = EnemyBulletKinds::AttackType::Tentacle;
	}
	else if (randomValue <= AimT1 + SpreadT1 + RapidT1 + Tentacle + Flaem)
	{
		selectedAttack = EnemyBulletKinds::AttackType::Flame;
	}
	else
	{
		selectedAttack = EnemyBulletKinds::AttackType::Meteorite;
	}
}

//BossT2の攻撃抽選
void Enemy::SelectBossAttackT2()
{

	const int randomValue = Random(1, TotalProbabilityT2);

	if (randomValue <= AimT2)
	{
		selectedAttack = EnemyBulletKinds::AttackType::Aim;
	}
	else if (randomValue <= AimT2 + SpreadT2)
	{
		selectedAttack = EnemyBulletKinds::AttackType::Spread;
	}
	else if (randomValue <= AimT2 + SpreadT2 + RapidT2)
	{
		selectedAttack = EnemyBulletKinds::AttackType::Rapid;
	}
	else if (randomValue <= AimT2 + SpreadT2 + RapidT2 + Flotsam)
	{
		selectedAttack = EnemyBulletKinds::AttackType::Flotsam;
	}
	else if (randomValue <= AimT2 + SpreadT2 + RapidT2 + Flotsam+AimEX)
	{
		selectedAttack = EnemyBulletKinds::AttackType::AimEX;
	}
	else if (randomValue <= AimT2 + SpreadT2 + RapidT2 + Flotsam + AimEX+SpreadEX)
	{
		selectedAttack = EnemyBulletKinds::AttackType::SpreadEX;
	}
}


//プレイヤーの位置を受け取る
void Enemy::SetPlayerPos(Vec2 pos)
{
	playerPos = pos;
}
