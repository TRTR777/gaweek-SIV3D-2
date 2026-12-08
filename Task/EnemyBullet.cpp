#include "stdafx.h"
#include "EnemyBullet.h"


EnemyBullet::EnemyBullet(Vec2 launchPos, Vec2 direction, double speed, int damage, int imageID):
	bossBulletPos(launchPos), bossBulletDir(direction.normalized()),
	bossBulletSpeed(speed), bossBulletSize(DefaultBulletSize),
	bossBulletRadius(DefaultBulletRadius),damage(damage), imageID(imageID)
{
}

void EnemyBullet::Update()
{

	if (onDead)
	{
		return;
	}

	bossBulletPos += bossBulletDir * (bossBulletSpeed * Scene::DeltaTime());

	//画面外判定
	if (bossBulletPos.x < -OutFrame || bossBulletPos.x > ScreenWidth + OutFrame || bossBulletPos.y < -OutFrame || bossBulletPos.y > ScreenHeight + OutFrame)
	{
		onDead = true;
	}
}

//描画
void EnemyBullet::Draw() const
{
	if (onDead)
	{
		return;
	}

	switch (imageID)
	{
	case 1:
		bossBulletT1.scaled(bossBulletSize).drawAt(bossBulletPos);
		break;

	case 2:
		bossBulletT2.scaled(bossBulletSize).drawAt(bossBulletPos);
		break;

	case 3:
		bossBulletT3.scaled(bossBulletSize).drawAt(bossBulletPos);
		break;

	case 4:
		bossBulletT4.scaled(bossBulletSize).drawAt(bossBulletPos);
		break;

	case 5:
		bossBulletT5.scaled(bossBulletSize).drawAt(bossBulletPos);
		break;

	case 6:
		bossBulletT6.scaled(bossBulletSize).drawAt(bossBulletPos);
		break;

	case 7:
		bossBulletT7.scaled(bossBulletSize).drawAt(bossBulletPos);
		break;
	}
}

//当たり判定
Circle EnemyBullet::GetCollision() const
{
	return Circle{ bossBulletPos, bossBulletRadius };
}

//ダメージ取得
int EnemyBullet::GetDamage() const
{
	return damage;
}

