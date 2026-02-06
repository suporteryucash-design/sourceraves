
#define LOTTERY_RUN_TIME 15*60*1000

class LoteriaCoins
{
public:
	static LoteriaCoins * getInstance() { static LoteriaCoins instance; return &instance; };

	void Main();
	void OpenNpcLottery(rsPLAYINFO* lpPlayInfo);
	void RaffleLottery();
	void ActiveLottery(int Active);

};

#define Loteria LoteriaCoins::getInstance()