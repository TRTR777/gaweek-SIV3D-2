#include "stdafx.h"
#include "Enemy.h"

void Enemy::Update()
{
	UpdateAttack();
	UpdateBullets();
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

	DrawBullets();
}

void Enemy::onDamage(int damage)
{
	//HP最低を０に設定
	onHealth -= damage;

	if (onHealth < minHealth)
	{
		onHealth = minHealth;
	}
}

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


bool Enemy::onDead() const
{
	return (onHealth <= minHealth);
}




//ボスの攻撃//
BossAttackTypeT1 Enemy::SelectAttackT1() const
{

	int random = Random(MinProbability, TotalProbabilityT1);
	int probability = AimT1;

	if (random <= probability)
		return BossAttackTypeT1::Aim;

	probability += SpreadT1;
	if (random <= probability)
		return BossAttackTypeT1::Spread;

	probability += RapidT1;
	if (random <= probability)
		return BossAttackTypeT1::Rapid;

	probability += Tentacle;
	if (random <= probability)
		return BossAttackTypeT1::Tentacle;

	probability += Flaem;
	if (random <= probability)
		return BossAttackTypeT1::Flaem;

	return BossAttackTypeT1::Meteorite;
}

BossAttackTypeT2 Enemy::SelectAttackT2() const
{

	int random = Random(MinProbability, TotalProbabilityT2);
	int probability = AimT2;

	if (random <= probability)
		return BossAttackTypeT2::Aim;

	probability += SpreadT2;
	if (random <= probability)
		return BossAttackTypeT2::Spread;

	probability += RapidT2;
	if (random <= probability)
		return BossAttackTypeT2::Rapid;

	probability += Flotsam;
	if (random <= probability)
		return BossAttackTypeT2::Flotsam;

	return BossAttackTypeT2::Razer;
}



void Enemy::UpdateAttack()
{
	attackTimer += Scene::DeltaTime();

	//インターバル終了後攻撃再抽選
	if (attackTimer>=attackInterval)
	{
		attackTimer=origin;

		if (BossType1)
		{
			currentAttackT1 = SelectAttackT1();
		}

		else if (BossType2)
		{
			currentAttackT2 = SelectAttackT2();
		}
		ExecuteAttack();
	}
}

void Enemy::ExecuteAttack()
{
	if (BossType1)
	{
		ExecuteAttackT1();
	}
	else if (BossType2)
	{
		ExecuteAttackT2();
	}
}


//ボスの攻撃分岐//
void Enemy::ExecuteAttackT1()
{

	switch (currentAttackT1)
	{
	case BossAttackTypeT1::Aim:
	    break;
	case BossAttackTypeT1::Meteorite:
		break;
	case BossAttackTypeT1::Spread:
		break;
	case BossAttackTypeT1::Tentacle:
		break;
	case BossAttackTypeT1::Flaem:
		break;
	case BossAttackTypeT1::Rapid:
		break;
	}

}
void Enemy::ExecuteAttackT2()
{

	switch (currentAttackT2)
	{
	case BossAttackTypeT2::Aim:
		break;
	case BossAttackTypeT2::Spread:
		break;
	case BossAttackTypeT2::Flotsam:
		break;
	case BossAttackTypeT2::Rapid:
		break;
	case BossAttackTypeT2::Razer:
		break;
	}
}

//弾の発射
void Enemy::FireBullet(double speed)
{
	//プレイヤーの方向を計算
	Vec2 direction = (playerPos - bossPos).normalized();

	//弾を生成
	enemyBullets.emplace_back(bossPos, direction, speed, 0);
}

//弾の更新
void Enemy::UpdateBullets()
{

	for (auto& bullet : enemyBullets)
	{
		bullet.Update();
	}

	//削除フラグが立っている弾を削除
	enemyBullets.erase(std::remove_if(enemyBullets.begin(), enemyBullets.end(),[]
	(const EnemyBullet& bullet) { return bullet.IsDead(); }), enemyBullets.end());
}

//弾の描写
void Enemy::DrawBullets() const
{

	for (const auto& bullet : enemyBullets)
	{
		bullet.Draw();
	}
}

//プレイヤーの位置を受け取る
void Enemy::SetPlayerPos(Vec2 pos)
{
	playerPos = pos;
}
