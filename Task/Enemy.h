#pragma once
#include <Siv3D.hpp>
#include "EnemyBulletKinds.h"

class Enemy
{
public:


	void Update();
	void Draw() const;
	void Initialize();
	void onDamage(int damage);//ダメージ処理
	void SetPlayerPos(Vec2 pos);//プレイヤーの位置設定

	void SelectBossAttackT1();
	void SelectBossAttackT2();

	RectF GetCollision() const;//当たり判定取得
	bool onDead() const;

	

private:


	//ボス画像
	Texture BossT1{ U"Image/BossT1.png" };
	Texture BossT2{ U"Image/BossT2.png" };

	//ボスの位置
	Vec2 bossPos{ 1300, 450 };

	//ボスの種類
	bool BossType1 = true;
	bool BossType2 = false;

	//ボスのサイズ
	double sizeBoosT1 = 0.4;
	double sizeBoosT2 = 0.4;

	//ステータス
	static constexpr double Division = 2.0;
	static constexpr double minHealth = 0.0;
	static constexpr double Reset = 0.0;

	int maxHealth = 100;
	int onHealth = 100;
	double bossDet = 100.0;

	//攻撃管理
	double attackTimer = 0.0;
	double attackInterval = 1.5;

	//攻撃確率 T1
	static constexpr int AimT1 = 35;
	static constexpr int SpreadT1 = 15;
	static constexpr int RapidT1 = 20;
	static constexpr int Tentacle = 5;
	static constexpr int Flaem = 15;
	static constexpr int Meteorite = 10;

	//攻撃確率 T2
	static constexpr int AimT2 = 40;
	static constexpr int SpreadT2 = 15;
	static constexpr int RapidT2 = 20;
	static constexpr int Flotsam = 10;
	static constexpr int AimEX = 10;
	static constexpr int SpreadEX = 5;

	//攻撃確率の合計
	static constexpr int TotalProbabilityT1 =AimT1 + SpreadT1 + RapidT1 + Tentacle + Flaem + Meteorite;
	static constexpr int TotalProbabilityT2 =AimT2 + SpreadT2 + RapidT2 + Flotsam + AimEX;

	//攻撃タイマーリセット値
	static constexpr double AttackTimerReset = 0.0;

	Vec2 playerPos;	//プレイヤーの位置
	EnemyBulletKinds bulletKinds;//弾・攻撃管理
	EnemyBulletKinds::AttackType selectedAttack = EnemyBulletKinds::AttackType::Aim;//選択された攻撃種類

	//攻撃選択
	void UpdateAttack();
	void ExecuteAttack();
};
