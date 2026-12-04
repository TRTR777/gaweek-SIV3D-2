#pragma once
#include <Siv3D.hpp>


enum class BossType
{
	BossT1,
	BossT2
};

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

//弾の種類を管理するクラス
class EnemyBulletKinds
{
public:

	enum class BulletType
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

    // ボスの種類を設定
	void SetBossType(BossType type);
	void SetType(BulletType type);

	BulletType GetType() const;

	double GetSpeed() const;

	//攻撃性能
	int GetBulletCount() const;
	double GetSpreadAngle() const;
	double GetFireInterval() const;

private:

	BulletType bulletType = BulletType::Aim;
	BossType bossType = BossType::BossT1;

	//ボス1の弾スピード	
	static constexpr int AimSpT1 = 600;
	static constexpr int SpreadSpT1 = 500;
	static constexpr int RapidSpT1 = 800;
	static constexpr int TentacleSp = 1000;
	static constexpr int FlaemSp = 300;
	static constexpr int MeteoriteSp = 1100;

	//ボス2の弾スピード	
	static constexpr int AimSpT2 = 500;
	static constexpr int SpreadSpT2 = 400;
	static constexpr int RapidSpT2 = 700;
	static constexpr int FlotsamSp = 600;
	static constexpr int RazerSp = 1000;

	static constexpr int BaseSpeed = 500;
};
