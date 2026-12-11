#pragma once
#include "stdafx.h"
#include <vector>
#include "EnemyBullet.h"
#include "EnemyBulletKinds.h"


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
		AimEX,
		SpreadEX
	};

public:


	void Update();
	void Draw() const;
	void Initialize(BossType boss);//初期設定
	void SetAttackType(AttackType type);//攻撃種類の設定
	void SetAttackData();//性能設定

	

	//攻撃処理
	void ExecuteAttack();
	void AimAttack();
	void SpreadAttack();
	void RapidAttack();

	//位置設定
	void SetBossPos(Vec2 pos);
	void SetPlayerPos(Vec2 pos);

	int GetBulletCount() const;//弾数取得
	int GetDamage() const;//ダメージ取得

	double GetBulletSpeed() const;
	double GetSpreadAngle() const;
	double GetRapidInterval() const;

	//拡散弾の設定
	void SetSpreadBullet();

	//拡散タイミングの確認
	bool IsSpreadReady() const
	{
		return onSpreadReady;
	}
	//データ取得
	BossType GetBossType() const;
	AttackType GetAttackType() const;

	const std::vector<EnemyBullet>& GetBullets() const;

private:


	double rapidInterval = DefaultRapidInterval;//連射の発射間隔
	double bulletSpeed = DefaultBulletSpeed;//弾の速さ
	double spreadAngle = DefaultSpreadAngle;//拡散角度

	int damage = DefaultDamage;//ダメージ
	int bulletCount = DefaultBulletCount;//弾数

	BossType bossType = BossType::BossT1;
	AttackType attackType = AttackType::Aim;

	std::vector<EnemyBullet> enemyBullets;//弾管理

	//プレイヤーとボスの位置
	Vec2 playerPos;
	Vec2 bossPos;

	//連射管理,//連射中
	double rapidTimer = 0.0;
	int rapidCount = 0;
	bool isRapid = false;
	

	//共通設定 
	static constexpr double DefaultRapidInterval = 0.1;
	static constexpr double DefaultBulletSpeed = 300.0;
	static constexpr double DefaultSpreadAngle = 0.0;
	static constexpr int DefaultDamage = 1;
	static constexpr int DefaultBulletCount = 1;
	static constexpr double DegreesToRadians = Math::Pi / 180.0;//角度をラジアンに変換するための定数
	static constexpr double RapidIntervalDefault = 0.1;
	static constexpr size_t MaxBulletCount = 500;//弾の最大数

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

	//連射設定
	static constexpr double RapidTimerReset = 0.0;
	static constexpr int RapidCountReset = 0;

	//拡散弾関係BossT1
	bool onSpreadBullet = false;
	bool onSpreadReady = false;

	double spreadTimer = 0.0;
	double spreadInterval = 0.0;

	static constexpr double MinSpreadTime = 1.0;
	static constexpr double MaxSpreadTime = 3.0;

	//拡散設定
	static constexpr double SpreadAngleDivision = 2.0;
	static constexpr int SpreadCountMinimum = 1;
	static constexpr int SpreadCountDivision = 1;

	//画像ID
	static constexpr int AimImageID = 1;
	static constexpr int SpreadImageID = 2;
};
