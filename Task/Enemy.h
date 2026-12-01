#pragma once
#include <Siv3D.hpp>
#include "EnemyBullet.h"
#include <vector>

enum class BossAttackTypeT1
{
	Aim,      //狙撃弾
	Spread,   //拡散弾
	Rapid,    //連射弾
	Tentacle, //触手
	Flaem,    //炎
	Meteorite //隕石
};

enum class BossAttackTypeT2
{
	Aim,      //狙撃弾
	Spread,   //拡散弾
	Rapid,    //連射弾
	Flotsam,  //漂流物
	Razer,    //レイザー
};

class Enemy
{
public:

	void Update();
	void Draw()const;
	void onDamage(int damage);
	

	RectF GetCollision() const;

	bool onDead()const;

	BossAttackTypeT1 SelectAttackT1() const;
	BossAttackTypeT2 SelectAttackT2() const;

	void SetPlayerPos(Vec2 pos);//プレイヤーの位置を受け取る

private:

	Texture BossT1{ U"Image/BossT1.png" };
	Texture BossT2{ U"Image/BossT2.png" };

	Vec2 bossPos{ 1300,450};//Bossの位置

	static constexpr double Division = 2.0;//当たり判定計算用

	int maxHealth=100;
	int onHealth=100;

	static constexpr double minHealth = 0;
	static constexpr double Reset = 0;

	double bossDet = 100;
	double sizeBoosT1 = 0.4;//ボスサイズ
	double sizeBoosT2 = 0.4;//2体目のボスサイズ

	bool BossType1=true;
	bool BossType2=false;


	//攻撃用//

	double attackTimer = 0.0;//攻撃経過時間
	double attackInterval = 1.5;//攻撃間隔

	static constexpr double origin = 0;

	//攻撃の初期値
	BossAttackTypeT1 currentAttackT1 = BossAttackTypeT1::Aim;
	BossAttackTypeT2 currentAttackT2 = BossAttackTypeT2::Aim;



	//BossT1 攻撃確率
	static constexpr int AimT1 = 45;
	static constexpr int SpreadT1 = 35;
	static constexpr int RapidT1 = 30;
	static constexpr int Tentacle = 15;
	static constexpr int Flaem = 20;
	static constexpr int Meteorite = 10;

	//BossT2 
	static constexpr int AimT2 = 45;
	static constexpr int SpreadT2 = 35;
	static constexpr int RapidT2 = 30;
	static constexpr int Flotsam = 5; 
	static constexpr int Razer = 15;

	//攻撃確率の基本設定
	static constexpr int MinProbability = 1;
	
	//攻撃確率の合計
	static constexpr int TotalProbabilityT1 =AimT1 + SpreadT1 + RapidT1 +Tentacle + Flaem+ Meteorite;
	static constexpr int TotalProbabilityT2 =AimT2 + SpreadT2 + RapidT2 +Flotsam + Razer;

	//敵弾管理
	std::vector<EnemyBullet> enemyBullets;

	//プレイヤーの位置
	Vec2 playerPos;

	void FireBullet(double speed = 500);//弾発射
	void UpdateBullets();//弾の更新
	void DrawBullets() const;//弾の描写
	
	void UpdateAttack();//攻撃の更新
	void ExecuteAttack();//実行
	void ExecuteAttackT1();//BossT1攻撃処理
	void ExecuteAttackT2();//BossT1攻撃処理

};

