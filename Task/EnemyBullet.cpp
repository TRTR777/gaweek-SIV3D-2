#include "stdafx.h"
#include "EnemyBullet.h"

EnemyBullet::EnemyBullet(Vec2 launchPos,Vec2 direction,double speed,int imageID):
bossBulletPos(launchPos),bossBulletDir(direction.normalized()),bossBulletSpeed(speed)
{
	SetBulletImage(imageID);
}

void EnemyBullet::Update()
{

	if (onDead)
	{
		return;
	}

	bossBulletPos += bossBulletDir * (bossBulletSpeed * Scene::DeltaTime());

	// 画面外に出たら削除
	if(bossBulletPos.x<-100|| bossBulletPos.x>1380 || bossBulletPos.y<-100 || bossBulletPos.y>820)
	{
		onDead = true;
	}
}

void EnemyBullet::Draw()const
{

	if(!onDead)
	{
		bossBulletT1.scaled(bossBulletSize).drawAt(bossBulletPos);
	}

}

// 当たり判定を返す
Circle EnemyBullet::GetCollision() const
{
	return Circle{ bossBulletPos, bossBulletRadius };
}
