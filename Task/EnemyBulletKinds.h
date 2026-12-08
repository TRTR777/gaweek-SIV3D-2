#pragma once
#include "stdafx.h"

class EnemyBulletKinds
{

public:

	//ボスの種類
	enum class BossType
	{
		BossT1,
		BossT2
	};

	//攻撃の種類
	enum class AttackType
	{
		Aim,
		Spread,
		Rapid,
		Tentacle,
		Flame,
		Meteorite,
		Flotsam,
		Razer
	};

public:

	void Initialize(BossType boss);//初期設定
	void SetAttackType(AttackType type);//攻撃種類の設定
	void SetAttackData();//性能設定

	int GetBulletCount() const;//弾数取得
	int GetDamage() const;//ダメージ取得

	double GetBulletSpeed() const;
	double GetSpreadAngle() const;
	double GetRapidInterval() const;

	//データ取得
	BossType GetBossType() const;
	AttackType GetAttackType() const;

private:

	double rapidInterval = DefaultRapidInterval;//連射の発射間隔
	double bulletSpeed = DefaultBulletSpeed;//弾の速さ
	double spreadAngle = DefaultSpreadAngle;//拡散角度

	int damage = DefaultDamage;//ダメージ
	int bulletCount = DefaultBulletCount;//弾数

	BossType bossType = BossType::BossT1;
	AttackType attackType = AttackType::Aim;


private:

	//共通設定 
	static constexpr double DefaultRapidInterval = 0.1;
	static constexpr double DefaultBulletSpeed = 300.0;
	static constexpr double DefaultSpreadAngle = 0.0;

	static constexpr int DefaultDamage = 1;
	static constexpr int DefaultBulletCount = 1;

	//BossT1弾の性能設定
	static constexpr int AimDamageT1 = 10;
	static constexpr int SpreadDamageT1 = 8;
	static constexpr int RapidDamageT1 = 5;

	static constexpr int SpreadCountT1 = 5;
	static constexpr int RapidCountT1 = 3;

	static constexpr double SpreadAngleT1 = 45.0;
	static constexpr double RapidIntervalT1 = 0.1;

	//BossT2弾の性能設定
	static constexpr int AimDamageT2 = 12;
	static constexpr int SpreadDamageT2 = 8;
	static constexpr int RapidDamageT2 = 5;

	static constexpr int SpreadCountT2 = 5;
	static constexpr int RapidCountT2 = 3;

	static constexpr double SpreadAngleT2 = 60.0;
	static constexpr double RapidIntervalT2 = 0.1;
};
