#define   SIN_ADD_FIRE			    0x00000001	
#define   SIN_ADD_ICE			    0x00000002	
#define   SIN_ADD_LIGHTNING			0x00000004	
#define   SIN_ADD_POISON			0x00000008	
#define   SIN_ADD_BIO			    0x00000010	
#define   SIN_ADD_CRITICAL			0x00000020	
#define   SIN_ADD_ATTACK_RATE		0x00000040	
#define   SIN_ADD_DAMAGE_MIN		0x00000080	
#define   SIN_ADD_DAMAGE_MAX		0x00000100	
#define   SIN_ADD_ATTACK_SPEED		0x00000200	
#define   SIN_ADD_ABSORB			0x00000400	
#define   SIN_ADD_DEFENCE			0x00000800	
#define   SIN_ADD_BLOCK_RATE		0x00001000	
#define   SIN_ADD_MOVE_SPEED		0x00002000	
#define   SIN_ADD_LIFE			    0x00004000	
#define   SIN_ADD_MANA			    0x00008000	
#define   SIN_ADD_STAMINA			0x00010000	
#define   SIN_ADD_LIFEREGEN			0x00020000 	
#define   SIN_ADD_MANAREGEN		    0x00040000  	
#define   SIN_ADD_STAMINAREGEN		0x00080000  	
#define   SIN_ADD_NUM				1
#define   SIN_ADD_PERCENT			2


//____________________________________ MIX INICIANTE ARMAS ____________________________________

{ 1, {sinWA1, sinWC1, sinWH1, sinWM1, sinWP1, sinWS1, sinWS2, sinWT1}, // Itens compatíveis para o Mix
{ 0,0,3,3,0,0,0,0,0,0,0,0,0,0 }, // Sheltons utilizados 3 Fadeo, 3 Sparky
{ SIN_ADD_ATTACK_RATE, SIN_ADD_DAMAGE_MIN, SIN_ADD_DAMAGE_MAX, SIN_ADD_CRITICAL, SIN_ADD_LIFE, SIN_ADD_MANA,0,0 }, // Define dos atributos do Mix
{ 2,5,5,2,15,15,0,0 }, // Números dos atributos do Mix
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM,0,0 }, // Quantidade de atributos
"Taxa de Ataque +2\rPoder de Ataque Min. +5\rPoder de Ataque Max. +5\rCrítico +2%\rHP +15\rMana +15\r"}, // Texto do Mix finalizado

//____________________________________ MIX INICIANTE ARMADURA\ROBES ____________________________________

{ 1, {sinDA1, sinDA2, sinDA3, sinDA4, 0, 0, 0, 0},
{ 0,0,3,3,0,0,0,0,0,0,0,0,0,0 },
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_BLOCK_RATE, SIN_ADD_LIFE, 0, 0,0,0 },
{ 25,2.0f,1,25,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Defesa +25\rAbsorção +2\rBloqueio +1%\rHP +25\r" }, 

//____________________________________ MIX INICIANTE ESCUDO\ORB ____________________________________

{ 1, {sinDS1, sinOM1, 0, 0, 0, 0, 0, 0},
{ 0,0,3,3,0,0,0,0,0,0,0,0,0,0 },
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_BLOCK_RATE, SIN_ADD_LIFE, 0, 0,0,0 },
{ 20,1.0f,2,10,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Defesa +20\rAbsorção +1\rBloqueio +2%\rHP +10\r" },

//____________________________________ MIX INICIANTE BOTAS ____________________________________

{ 1, {sinDB1, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,3,3,0,0,0,0,0,0,0,0,0,0 },
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_LIFE, SIN_ADD_MOVE_SPEED, 0, 0,0,0 },
{ 15,0.5f,10,1.0f,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Defesa +15\rAbsorção +0.5\rHP +10\rVelocidade +1.0\r" },

//____________________________________ MIX INICIANTE LUVAS ____________________________________

{ 1, {sinDG1, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,3,3,0,0,0,0,0,0,0,0,0,0 },
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_LIFE, 0, 0, 0,0,0 },
{ 15,0.5f,10,0,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0, 0,0,0 },
"Defesa +15\rAbsorção +0.5\rHP +10\r" },

//____________________________________ MIX INICIANTE BRACELETES ____________________________________

{ 1, {sinOA2, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,3,3,0,0,0,0,0,0,0,0,0,0 },
{ SIN_ADD_ATTACK_RATE, SIN_ADD_DEFENCE, SIN_ADD_LIFE, 0, 0, 0,0,0 },
{ 20,15,10,0,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0, 0,0,0 },
"Taxa de Ataque +20\rDefesa +15\rHP +10\r" },


//____________________________________ MIX DEVINE ____________________________________
//____________________________________ MIX DEVINE ARMAS ____________________________________

{ 2, {sinWA1, sinWC1, sinWH1, sinWM1, sinWP1, sinWS1, sinWS2, sinWT1}, // Itens compatíveis para o Mix
{ 0,0,0,0,1,2,3,5,0,0,0,0,0,0 }, // Sheltons utilizados 	5 Devine, 3 Murki , 2 Transparo, 1 Raident
{ SIN_ADD_ATTACK_RATE, SIN_ADD_DAMAGE_MIN, SIN_ADD_DAMAGE_MAX, SIN_ADD_CRITICAL, SIN_ADD_LIFE, SIN_ADD_MANA,0,0 }, // Define dos atributos do Mix
{ 40,6,6,2,25,25,0,0 }, // Números dos atributos do Mix
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM,0,0 }, // Quantidade de atributos
"Taxa de Ataque +40\rPoder de Ataque Min. +6\rPoder de Ataque Max. +6\rCrítico +2%\rHP +25\rMana +25\r" }, // Texto do Mix finalizado

//____________________________________ MIX DEVINE ARMADURA\ROBES ____________________________________

{ 2, {sinDA1, sinDA2, sinDA3, sinDA4, 0, 0, 0, 0},
{ 0,0,0,0,1,2,3,5,0,0,0,0,0,0 },
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_BLOCK_RATE, SIN_ADD_LIFE, 0, 0,0,0 },
{ 50,2.0f,1,50,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Defesa +50\rAbsorção +2\rBloqueio +1%\rHP +50\r" },

//____________________________________ MIX DEVINE ESCUDO\ORB ____________________________________

{ 6, {sinDS1, sinOM1, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,1,2,3,0,0,0,0,0,0,5},
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_BLOCK_RATE, SIN_ADD_LIFE, 0, 0,0,0 },
{ 40,1.0f,2,20,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Defesa +40\rAbsorção +1\rBloqueio +2%\rHP +20\r" },

//____________________________________ MIX DEVINE BOTAS ____________________________________

{ 2, {sinDB1, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,1,2,3,5,0,0,0,0,0,0 },
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_LIFE, SIN_ADD_MOVE_SPEED, 0, 0,0,0 },
{ 30,0.5f,20,1.0f,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Defesa +30\rAbsorção +0.5\rHP +20\rVelocidade +1.0\r" },

//____________________________________ MIX DEVINE LUVAS ____________________________________

{ 2, {sinDG1, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,1,2,3,5,0,0,0,0,0,0 },
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_LIFE, 0, 0, 0,0,0 },
{ 30,0.5f,20,0,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0, 0,0,0 },
"Defesa +30\rAbsorção +0.5\rHP +20\r" },

//____________________________________ MIX DEVINE BRACELETES ____________________________________

{ 2, {sinOA2, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,1,2,3,5,0,0,0,0,0,0 },
{ SIN_ADD_ATTACK_RATE, SIN_ADD_DEFENCE, SIN_ADD_LIFE, 0, 0, 0,0,0 },
{ 40,30,20,0,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0, 0,0,0 },
"Taxa de Ataque +40\rDefesa +30\rHP +20\r" },


//____________________________________ MIX CELESTO ____________________________________
//____________________________________ MIX CELESTO ARMAS ____________________________________

{ 3, {sinWA1, sinWC1, sinWH1, sinWM1, sinWP1, sinWS1, sinWS2, sinWT1}, // Itens compatíveis para o Mix
{ 0,0,0,0,0,1,2,3,5,0,0,0,0,0 }, // Sheltons utilizados 5 Celesto, 3 Devine, 2 Murki , 1 Transparo
{ SIN_ADD_ATTACK_RATE, SIN_ADD_DAMAGE_MIN, SIN_ADD_DAMAGE_MAX, SIN_ADD_CRITICAL, SIN_ADD_LIFE, SIN_ADD_MANA,0,0 }, // Define dos atributos do Mix
{ 80,12,12,5,50,50,0,0 }, // Números dos atributos do Mix
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM,0,0 }, // Quantidade de atributos
"Taxa de Ataque +80\rPoder de Ataque Min. +12\rPoder de Ataque Max. +12\rCrítico +5%\rHP +50\rMana +50\r" }, // Texto do Mix finalizado

//____________________________________ MIX CELESTO ARMADURA\ROBES ____________________________________

{ 3, {sinDA1, sinDA2, sinDA3, sinDA4, 0, 0, 0, 0},
{ 0,0,0,0,0,1,2,3,5,0,0,0,0,0 },
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_BLOCK_RATE, SIN_ADD_LIFE, 0, 0,0,0 },
{ 100,5.0f,2,100,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Defesa +100\rAbsorção +5\rBloqueio +2%\rHP +100\r" },

//____________________________________ MIX CELESTO ESCUDO\ORB ____________________________________

{ 3, {sinDS1, sinOM1, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,0,1,2,3,5,0,0,0,0,0 },
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_BLOCK_RATE, SIN_ADD_LIFE, 0, 0,0,0 },
{ 150,5.0f,7,130,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Defesa +150\rAbsorção +5\rBloqueio +7%\rHP +130\r" },

//____________________________________ MIX CELESTO BOTAS ____________________________________

{ 3, {sinDB1, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,0,1,2,3,5,0,0,0,0,0 },
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_LIFE, SIN_ADD_MOVE_SPEED, 0, 0,0,0 },
{ 60,1.5f,50,1.0f,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Defesa +60\rAbsorção +1.5\rHP +50\rVelocidade +1.0\r" },

//____________________________________ MIX CELESTO LUVAS ____________________________________

{ 3, {sinDG1, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,0,1,2,3,5,0,0,0,0,0 },
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_LIFE, 0, 0, 0,0,0 },
{ 60,1.5f,50,0,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0, 0,0,0 },
"Defesa +60\rAbsorção +1.5\rHP +50\r" },

//____________________________________ MIX CELESTO BRACELETES ____________________________________

{ 3, {sinOA2, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,0,1,2,3,5,0,0,0,0,0 },
{ SIN_ADD_ATTACK_RATE, SIN_ADD_DEFENCE, SIN_ADD_LIFE, 0, 0, 0,0,0 },
{ 100,80,50,0,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0, 0,0,0 },
"Taxa de Ataque +100\rDefesa +80\rHP +50\r" },

//mix ordo bracelete
{ 6, {sinOA2, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,0,0,0,0,0,0,0,0,0,12 },
{ SIN_ADD_ATTACK_RATE, SIN_ADD_DEFENCE, SIN_ADD_LIFE, SIN_ADD_BLOCK_RATE, 0, 0,0,0 },
{ 300,280,140,1,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Taxa de Ataque +300\rDefesa +280\rHP +140\rBloqueio +1%\r" },

//mix purus bracelete
{ 7, {sinOA2, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,8 }, // mix purus
{ SIN_ADD_ATTACK_RATE, SIN_ADD_DEFENCE, SIN_ADD_LIFE, SIN_ADD_BLOCK_RATE, 0, 0,0,0 },
{ 450,330,180,1,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Taxa de Ataque +450\rDefesa +330\rHP +180\rBloqueio +1%\r" },


//____________________________________ MIX Místico ____________________________________
//____________________________________ MIX Místico ARMAS ____________________________________

{ 4, {sinWA1, sinWC1, sinWH1, sinWM1, sinWP1, sinWS1, sinWS2, sinWT1}, // Itens compatíveis para o Mix
{ 0,0,0,0,0,0,0,0,3,3,3,3,0,0 }, // Sheltons utilizados 3 celestos, 3 mirages, 3 inferna, 3 enigmas
{ SIN_ADD_ATTACK_RATE, SIN_ADD_DAMAGE_MIN, SIN_ADD_DAMAGE_MAX, SIN_ADD_CRITICAL, SIN_ADD_LIFE, SIN_ADD_MANA,0,0 }, // Define dos atributos do Mix
{ 90,14,14,7,100,100,0,0 }, // Números dos atributos do Mix
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM,0,0 }, // Quantidade de atributos
"Taxa de Ataque +90\rPoder de Ataque Min. +14\rPoder de Ataque Max. +14\rCrítico +7%\rHP +100\rMana +100\r" }, // Texto do Mix finalizado

//____________________________________ MIX Místico ARMADURA\ROBES ____________________________________

{ 4, {sinDA1, sinDA2, sinDA3, sinDA4, 0, 0, 0, 0},
{ 0,0,0,0,0,0,0,0,3,3,3,3,0,0 },
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_BLOCK_RATE, SIN_ADD_LIFE, 0, 0,0,0 },
{ 200,10.0f,5,150,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Defesa +200\rAbsorção +10\rBloqueio +5%\rHP +150\r" },

//____________________________________ MIX Místico ESCUDO\ORB ____________________________________

{ 4, {sinDS1, sinOM1, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,0,0,0,0,3,3,3,3,0,0 },
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_BLOCK_RATE, SIN_ADD_LIFE, 0, 0,0,0 },
{ 120,3.0f,3,100,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Defesa +120\rAbsorção +3\rBloqueio +3%\rHP +100\r" },

//____________________________________ MIX Místico BOTAS ____________________________________

{ 4, {sinDB1, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,0,0,0,0,3,3,3,3,0,0 },
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_LIFE, SIN_ADD_MOVE_SPEED, 0, 0,0,0 },
{ 90,3.0f,80,1.0f,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Defesa +90\rAbsorção +3.0\rHP +80\rVelocidade +1.0\r" },

//____________________________________ MIX Místico LUVAS ____________________________________

{ 4, {sinDG1, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,0,0,0,0,3,3,3,3,0,0 },
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_LIFE, 0, 0, 0,0,0 },
{ 90,3.0f,80,0,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0, 0,0,0 },
"Defesa +90\rAbsorção +3.0\rHP +80\r" },

//____________________________________ MIX Místico BRACELETES ____________________________________

{ 4, {sinOA2, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,0,0,0,0,3,3,3,3,0,0 },
{ SIN_ADD_ATTACK_RATE, SIN_ADD_DEFENCE, SIN_ADD_LIFE, 0, 0, 0,0,0 },
{ 160,110,80,0,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0, 0,0,0 },
"Taxa de Ataque +160\rDefesa +110\rHP +80\r" },


//____________________________________ MIX Bellum ____________________________________
//____________________________________ MIX Bellum BOTAS ____________________________________

{ 5, {sinDB1, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,0,0,0,0,0,3,3,3,3,0 }, //3 mirages, 3 inferna, 3 enigmas, 3 Bellum
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_LIFE, SIN_ADD_MOVE_SPEED, 0, 0,0,0 },
{ 120,5.0f,80,1.0f,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Defesa +120\rAbsorção +5.0\rHP +80\rVelocidade +1.0\r" },
//mix ordo botas
{ 6, {sinDB1, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,0,0,0,0,0,0,0,0,0,12 }, //3 mirages, 3 inferna, 3 enigmas, 3 Bellum
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_LIFE, SIN_ADD_BLOCK_RATE, 0, 0,0,0 },
{ 240,10.0f,120,1,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Defesa +240\rAbsorção +10.0\rHP +120\rBloqueio +1%\r" },

//mix Purus botas
{ 7, {sinDB1, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,8 }, // mix purus
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_LIFE, SIN_ADD_BLOCK_RATE, 0, 0,0,0 },
{ 350,16.0f,140,1,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Defesa +350\rAbsorção +16.0\rHP +140\rBloqueio +1%\r" },

//____________________________________ MIX Bellum LUVAS ____________________________________

{ 5, {sinDG1, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,0,0,0,0,0,3,3,3,3,0 },
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_LIFE, 0, 0, 0,0,0 },
{ 120,5.0f,100,0,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0, 0,0,0 },
"Defesa +120\rAbsorção +5.0\rHP +100\r" },

//mix ordo LUVAS

{ 6, {sinDG1, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,0,0,0,0,0,0,0,0,0,12 },
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_LIFE, SIN_ADD_BLOCK_RATE, 0, 0,0,0 },
{ 240,10.0f,140,1,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Defesa +240\rAbsorção +10.0\rHP +140\rBloqueio +1%\r" },

//mix purus LUVAS

{ 7, {sinDG1, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,8 }, // mix purus
{ SIN_ADD_DEFENCE, SIN_ADD_ABSORB, SIN_ADD_LIFE, SIN_ADD_BLOCK_RATE, 0, 0,0,0 },
{ 380,16.0f,170,1,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0,0,0 },
"Defesa +380\rAbsorção +16.0\rHP +170\rBloqueio +1%\r" },

//____________________________________ MIX Bellum BRACELETES ____________________________________

{ 5, {sinOA2, 0, 0, 0, 0, 0, 0, 0},
{ 0,0,0,0,0,0,0,0,0,3,3,3,3,0 },
{ SIN_ADD_ATTACK_RATE, SIN_ADD_DEFENCE, SIN_ADD_LIFE, 0, 0, 0,0,0 },
{ 190,140,100,0,0,0,0,0 },
{ SIN_ADD_NUM, SIN_ADD_NUM, SIN_ADD_NUM, 0, 0, 0,0,0 },
"Taxa de Ataque +190\rDefesa +140\rHP +100\r" },

//____________________________________ MIX Bellum ESCUDO\ORB ____________________________________



//Mix de Anel 1

 { 3,
	 { sinOR1,sinOR2, 0, 0, 0, 0, 0, 0},
	 { 0,0,0,0,0,0,0,0,6,0,0,0,0,0 }, //mix celesto 6 Celesto
	 { SIN_ADD_LIFE,SIN_ADD_MANA,SIN_ADD_STAMINA,SIN_ADD_ATTACK_RATE,SIN_ADD_CRITICAL,0,0,0 },
	 { 10,10,10,40,0,0,0,0 },
	 { SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,0,0,0 },
		 "Mix Iniciante\r\rHP +10\rMP +10\rSTM 10\rTaxa de Ataque +30\rCrítico +0%\r"
 },


	//Mix de Anel 2
{ 5,
	{ sinOR1,sinOR2, 0, 0, 0, 0, 0, 0},
	{ 0,0,0,0,0,0,0,0,0,0,3,4,5,0 }, // mix bellum
	{ SIN_ADD_LIFE,SIN_ADD_MANA,SIN_ADD_STAMINA,SIN_ADD_ATTACK_RATE,SIN_ADD_CRITICAL,0,0,0 },
	{ 50,25,25,85,2,0,0,0 },
	{ SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,0,0,0 },
		"Mix Bellum\r\rHP +50\rMP +25\rSTM 25\rTaxa de Ataque +85\rCrítico +2%\r"
},

   //mix de anel ordo

{ 6,
	{ sinOR1,sinOR2, 0, 0, 0, 0, 0, 0},
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,12 }, // mix ordo
	{ SIN_ADD_LIFE,SIN_ADD_MANA,SIN_ADD_STAMINA,SIN_ADD_ATTACK_RATE,SIN_ADD_CRITICAL, SIN_ADD_DAMAGE_MIN, SIN_ADD_DAMAGE_MAX,0 },
	{ 90,100,100,170,2,1,1,0 },
	{ SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,0 },
		"Mix Ordo\r\rHP +90\rMP +100\rSTM 100\rTaxa de Ataque +170\rCrítico +2%\rATK Min 1\rATK Max 1\r"
},

//mix de anel purus

{ 7,
	{ sinOR1,sinOR2, 0, 0, 0, 0, 0, 0},
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,8 }, // mix purus
	{ SIN_ADD_LIFE,SIN_ADD_MANA,SIN_ADD_STAMINA,SIN_ADD_ATTACK_RATE,SIN_ADD_CRITICAL, SIN_ADD_DAMAGE_MIN, SIN_ADD_DAMAGE_MAX,0 },
	{ 120,100,100,210,2,2,2,0 },
	{ SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,0 },
		"Mix Purus\r\rHP +120\rMP +100\rSTM 100\rTaxa de Ataque +210\rCrítico +2%\rATK Min 2\rATK Max 2\r"
},


//Mix de Colar 1
{ 3,
	{ sinOA1, 0, 0, 0, 0, 0, 0, 0 },
	{ 0,0,0,0,0,0,0,0,6,0,0,0,0,0 },
	{ SIN_ADD_LIFE,SIN_ADD_MANA,SIN_ADD_STAMINA,SIN_ADD_DEFENCE,SIN_ADD_ABSORB,0,0,0 },
	{ 10,10,10,15,1.0f,0,0,0 },
	{ SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,0,0,0 },
		"Mix Iniciante\r\rHP +10\rMP +10\rSTM +10\rDefesa +15\rAbsorção +1.0\r"
},

//Mix de Colar 2
{ 5,
	{ sinOA1, 0, 0, 0, 0, 0, 0, 0 },
	{ 0,0,0,0,0,0,0,0,0,0,3,4,5,0 }, // mix bellum
	{ SIN_ADD_LIFE,SIN_ADD_MANA,SIN_ADD_STAMINA,SIN_ADD_DEFENCE,SIN_ADD_ABSORB,0,0,0 },
	{ 50,25,25,30,2.0f,0,0,0 },
	{ SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,0,0,0 },
		"Mix Bellum\r\rHP +50\rMP +25\rSTM +25\rDefesa +30\rAbsorção +2.0\r"
},

//Mix de Colar 2 ORDO
{ 6,
	{ sinOA1, 0, 0, 0, 0, 0, 0, 0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,12 }, // mix Ordo
	{ SIN_ADD_LIFE,SIN_ADD_MANA,SIN_ADD_STAMINA,SIN_ADD_DEFENCE,SIN_ADD_ABSORB,SIN_ADD_DAMAGE_MIN, SIN_ADD_DAMAGE_MAX,0 },
	{ 90,100,100,100,10.0f,1,1,0 },
	{ SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,0 },
		"Mix Ordo\r\rHP +90\rMP +100\rSTM +100\rDefesa +100\rAbsorção +10.0\rATK Min 1\rATK Max 1\r"
},

//Mix de Colar purus
{ 7,
	{ sinOA1, 0, 0, 0, 0, 0, 0, 0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,8 }, // mix purus
	{ SIN_ADD_LIFE,SIN_ADD_MANA,SIN_ADD_STAMINA,SIN_ADD_DEFENCE,SIN_ADD_ABSORB,SIN_ADD_DAMAGE_MIN, SIN_ADD_DAMAGE_MAX,0 },
	{ 120,100,100,170,15.0f,2,2,0 },
	{ SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,0 },
		"Mix Purus\r\rHP +120\rMP +100\rSTM +100\rDefesa +170\rAbsorção +15.0\rATK Min 2\rATK Max 2\r"
},

//Mix de sheltons
{ 5,
	{ sinOS1, 0, 0, 0, 0, 0, 0, 0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,4,8,0 }, // mix bellum
	{ SIN_ADD_ATTACK_RATE, SIN_ADD_DAMAGE_MIN, SIN_ADD_DAMAGE_MAX,0,0,0,0,0 },
	{ 60,2,2,0,0,0,0,0 },
	{ SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,0,0,0,0,0 },
		"Mix Bellum\r\rTaxa de Ataque +60\rPoder de Ataque Min. +2\rPoder de Ataque Max. +2\r"
},

//Mix de sheltons
{ 6,
	{ sinOS1, 0, 0, 0, 0, 0, 0, 0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,8,4 }, // mix ordo
	{ SIN_ADD_ATTACK_RATE, SIN_ADD_DAMAGE_MIN, SIN_ADD_DAMAGE_MAX,0,0,0,0,0 },
	{ 100,5,5,0,0,0,0,0 },
	{ SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,0,0,0,0,0 },
		"Mix Ordo\r\rTaxa de Ataque +100\rPoder de Ataque Min. +5\rPoder de Ataque Max. +5\r"
},

//Mix de sheltons
	 { 7,
		 { sinOS1, 0, 0, 0, 0, 0, 0, 0 },
		 { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,8 }, // mix purus
		 { SIN_ADD_ATTACK_RATE, SIN_ADD_DAMAGE_MIN, SIN_ADD_DAMAGE_MAX,0,0,0,0,0 },
		 { 200,6,6,0,0,0,0,0 },
		 { SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,0,0,0,0,0 },
			 "Mix Purus\r\rTaxa de Ataque +200\rPoder de Ataque Min. +6\rPoder de Ataque Max. +6\r"
	 },

// Mix de brincos
{ 5,
	{ sinOE1, 0, 0, 0, 0, 0, 0, 0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,4,8,0 }, // mix bellum
	{ SIN_ADD_ATTACK_RATE, SIN_ADD_DAMAGE_MIN, SIN_ADD_DAMAGE_MAX,0,0,0,0,0 },
	{ 50,2,2,0,0,0,0,0 },
	{ SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,0,0,0,0,0 },
		"Mix Bellum\r\rTaxa de Ataque +50\rPoder de Ataque Min. +2\rPoder de Ataque Max. +2\r"
},



//Mix de brincos
{ 6,
	{ sinOE1, 0, 0, 0, 0, 0, 0, 0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,8,4 }, // mix ordo
	{ SIN_ADD_ATTACK_RATE, SIN_ADD_DAMAGE_MIN, SIN_ADD_DAMAGE_MAX,0,0,0,0,0 },
	{ 100,5,5,0,0,0,0,0 },
	{ SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,0,0,0,0,0 },
		"Mix Ordo\r\rTaxa de Ataque +100\rPoder de Ataque Min. +5\rPoder de Ataque Max. +5\r"
},

//Mix de brincos
	{ 7,
		{ sinOE1, 0, 0, 0, 0, 0, 0, 0 },
		{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,8 }, // mix purus
		{ SIN_ADD_ATTACK_RATE, SIN_ADD_DAMAGE_MIN, SIN_ADD_DAMAGE_MAX,0,0,0,0,0 },
		{ 200,6,6,0,0,0,0,0 },
		{ SIN_ADD_NUM,SIN_ADD_NUM,SIN_ADD_NUM,0,0,0,0,0 },
			"Mix Purus\r\rTaxa de Ataque +200\rPoder de Ataque Min. +6\rPoder de Ataque Max. +6\r"
	},
