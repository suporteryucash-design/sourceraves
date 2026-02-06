/*Tabela de Skills
Organizada e reestruturada por Zaraki.*/

/*__________________________________________________________________________________________________________________________

SKILLS MECÂNICO
_____________________________________________________________________________________________________________________________*/

// _______________________ TIER 1 _______________________

// Escudo Extremo
int E_Shield_BlockRate[10] = { 2,3,4,5,6,7,7,7,7,7 };
int E_Shield_UseTime[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int E_Shield_UseMana[10] = { 12,14,17,20,23,26,30,34,39,44 };

// Bomba Mecânica
int Mechanic_Bomb_Damage[10][2] = { { 5,29 },{ 6,33 },{ 7,37 },{ 8,42 },{ 9,47 },{ 10,53 },{ 11,60 },{ 12,68 },{ 13,77 },{ 14,87 } };
int Mechanic_Bomb_DamagePercent[10] = { 1,2,3,4,5,6,7,8,9,10 };
int Mechanic_Bomb_Attack_Range[10] = { 50,53,56,59,62,64,66,68,70,72 };
int Mechanic_Bomb_UseMana[10] = { 8,10,12,14,17,20,23,26,29,33 };

// Absorção Física
//int P_Absorb[10][2] = { { 4,4 },{ 8,8 },{ 12,12 },{ 16,16 },{ 20,20 },{ 24,24 },{ 28,28 },{ 32,32 },{ 36,36 },{ 40,40 } };
int P_Absorb[10][2] = { { 2,2 },{ 4,4 },{ 6,6 },{ 8,8 },{ 10,10 },{ 12,12 },{ 14,14 },{ 16,16 },{ 18,18 },{ 20,20 } };
int P_Absorb_UseTime[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int P_Absor_bUseMana[10] = { 20,24,28,32,36,40,44,48,52,56 };

// Resistência a Veneno
int PlusPoison[10] = { 5,10,15,20,25,30,35,40,45,50 };

// _______________________ TIER 2 _______________________

// Grande Golpe
int G_Smash_Attack_Rate[10] = { 10,20,30,40,50,60,70,80,90,100 };

int G_Smash_Attack_Rage[10] = { 8,16,24,32,40,48,56,64,72,80 };
int G_Smash_Attack_RagePercent[10] = { 1,2,3,4,5,6,7,8,9,10 };

int G_Smash_UseMana[10] = { 22,25,28,31,34,38,42,46,50,54 };

// Maximizar
//int Maximize_Damage[10] = { 7,14,21,28,35,42,49,56,63,70 };
int Maximize_Damage[10] = { 5,10,15,20,25,30,35,40,45,50 };
int Maximize_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Maximize_UseMana[10] = { 26,28,30,33,36,39,43,47,51,56 };

// Automação
//int Automation_Damage[10] = { 10,20,30,40,50,60,70,80,90,100 };
int Automation_Damage[10] = { 10,20,30,40,50,60,70,80,90,100 };
int Automation_Speed[10] = { 1,1,1,1,2,2,2,2,3,3 };
int Automation_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Automation_UseMana[10] = { 24,27,30,33,36,39,42,45,48,51 };

// Spark
int Spark_Damage[10][2] = { { 30,82 },{ 33,89 },{ 36,96 },{ 38,103 },{ 40,110 },{ 42,117 },{ 44,123 },{ 46,129 },{ 48,135 },{ 50,141 } };
int Spark_DamagePercent[10] = { 8,16,24,32,40,48,56,64,72,80 };
int Spark_Area[10] = { 13,26,39,52,65,78,91,104,117,130 };
int Spark_UseMana[10] = { 26,28,31,34,37,40,44,46,50,55 };

// _______________________ TIER 3 _______________________

// Armadura Metálica
//int Metal_Armor_Defense[10] = { 8,16,24,32,40,48,56,64,72,80 };
int Metal_Armor_Defense[10] = { 6,11,16,20,24,28,31,34,36,38 };
int Metal_Armor_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Metal_Armor_UseMana[10] = { 32,35,38,41,44,48,52,56,60,64 };

// Golpe Grandioso
int Grand_Smash_AttackRate[10] = { 60,80,100,120,140,160,180,200,220,250 };
int Grand_Smash_Damage[10] = { 43,49,55,61,67,73,79,85,91,97 };
int Grand_Smash_UseMana[10] = { 26,29,32,35,38,41,44,47,50,53 };

// Mestre dos Mecânicos
//int M_Weapon_Mastey[10] = { 4,8,12,16,20,24,28,32,36,40 };
int M_Weapon_Mastey[10] = { 10,20,30,40,50,60,70,80,90,100 };

// Escudo Espinhoso
int Spark_Shield_Damage[10] = { 14,28,42,56,70,84,98,112,126,140 };
int Spark_Shield_Defense[10] = { 24,48,72,96,120,144,168,192,216,240 };
int Spark_Shield_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Spark_Shield_UseMana[10] = { 34,36,38,41,44,47,51,55,59,64 };

// _______________________ TIER 4 _______________________

// Impulso
int Impulsion_LightingDamage[10][2] = { { 140,180 },{ 150,190 },{ 160,200 },{ 170,210 },{ 180,220 },
{ 190,230 },{ 200,240 },{ 210,250 },{ 220,260 },{ 230,270 } };
int Impulsion_LightingDamagePercent[10] = { 60,65,70,75,80,85,90,95,100,105 };
int Impulsion_Range[10] = { 130,135,140,145,150,155,160,165,170,175 };
int Impulsion_LightingNum[10] = { 5,5,6,6,7,7,8,8,9,9 };
int Impulsion_UseMana[10] = { 35,38,40,43,46,49,53,57,61,65 };

// Implosão 
//int Compulsion_AddAbsorb[10] = { 4,8,12,16,20,24,28,32,36,40 };
int Compulsion_AddAbsorb[10] = { 2,4,6,8,10,12,14,16,18,20 };
int Compulsion_Area[10] = { 150,160,170,180,190,200,210,220,230,240 };
int Compulsion_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Compulsion_UseMana[10] = { 50,54,58,62,66,70,74,78,82,86 };

// Esfera Magnética
int Magnetic_Sphere_AddDamage[10][2] = { { 30,40 },{ 40,50 },{ 50,60 },{ 60,70 },{ 70,80 },
{ 80,90 },{ 90,100 },{ 100,110 },{ 110,120 },{ 120,130 } };
int Magnetic_Sphere_AddDamagePercent[10] = { 4,8,12,16,20,24,28,32,36,40 };
int Magnetic_Sphere_Area[10] = { 60,70,80,90,100,110,120,130,140,150 };
int Magnetic_Sphere_AttackDelay[10] = { 4,4,4,3,3,3,2,2,2,1 };
int Magnetic_Sphere_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Magnetic_Sphere_UseMana[10] = { 60,65,70,75,80,85,90,95,100,105 };

// Golem de Metal
int Metal_Golem_Damage[10][2] = { { 20,25 },{ 40,50 },{ 60,75 },{ 80,100 },{ 100,125 },
{ 120,150 },{ 140,175 },{ 160,200},{ 180,225 },{ 200,250 } };
int Metal_Golem_Hit[10] = { 200,400,600,800,1000,1200,1400,1600,1800,2000 };
int Metal_Golem_Defense[10] = { 1000,2000,2000,2000,2000,2000,2000,2000,2000,2000 };
int Metal_Golem_Life[10] = { 3000,6000,9000,12000,15000,15000,15000,15000,15000,15000 };
int Metal_Golem_UseMana[10] = { 60,64,68,72,76,80,84,88,92,96 };


/*__________________________________________________________________________________________________________________________

SKILLS LUTADOR
_____________________________________________________________________________________________________________________________*/

// _______________________ TIER 1 _______________________

// Mestre das Armas
//int Melee_Mastery_DamagePercent[10] = { 3,6,9,12,15,18,21,24,27,30 };
//int Melee_Mastery_DamagePercent[10] = { 1,2,3,4,5,6,7,8,9,10 };
int Melee_Mastery_DamagePercent[10] = { 6,10,14,18,21,24,26,28,30,32 };

// Resistência a Fogo
int PlusFire[10] = { 5,10,15,20,25,30,35,40,45,50 };

// Raiva
int Raving_Damage[10] = { 2,4,6,8,10,12,14,16,18,20 };
int Ravind_Speed[10] = { 1,1,1,2,2,2,3,3,3,4 };
float Raving_UseLife[10] = { 0.5,1.f,1.5f,2.f,2.5f,3.f,3.5f,4.f,4.5f,5.f };
int Raving_UseMana[10] = { 14,16,18,20,22,24,26,29,32,35 };

// Impacto
int Impact_Attack_Rating[10] = { 10,20,30,40,50,60,70,80,90,100 };
int Impact_Damage[10] = { 2,4,6,8,10,12,14,16,18,20 };
int Impact_UseMana[10] = { 18,20,22,24,26,29,33,37,41,45 };

// _______________________ TIER 2 _______________________

// Impacto Triplo 
int T_Impact_Damage[10] = { 2,4,6,8,10,12,14,16,18,20 };
int T_Impact_Hit[10] = { 1,1,2,2,2,3,3,3,3,3 };
int T_Impact_UseMana[10] = { 22,24,26,29,32,35,38,41,44,47 };

// Girada Brutal
int B_Swing_Damage[10] = { 10,16,22,28,34,40,45,50,55,60 };
int B_Swing_Critical[10] = { 3,7,10,13,16,19,21,24,27,30 };
int B_Swing_UseMana[10] = { 24,26,28,31,34,38,42,47,52,58 };

// Rugido
int Roar_Range[10] = { 50,60,70,80,90,100,108,116,124,130 };
int Roar_Time[10] = { 4,6,8,10,12,14,16,18,20,22 };
int Roar_UseMana[10] = { 26,28,30,33,36,39,42,45,49,53 };


// Fúria de Zecram
int R_Zecram_Damage[10] = { 14,28,42,56,70,84,98,112,126,140 };
int R_Zecram_UseMana[10] = { 29,31,33,36,39,42,45,49,53,58 };

// _______________________ TIER 3 _______________________

// Concentração
//int Concentration_AttackRate[10] = { 16,32,48,64,80,96,112,128,144,160 };
int Concentration_AttackRate[10] = { 16,32,48,64,80,96,112,128,144,160 };
int Concentration_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Concentration_UseMana[10] = { 35,38,41,44,47,50,53,56,59,62 };

// Golpe da Vingaça
int A_Crash_Damage[10] = { 50,55,60,65,70,75,80,85,90,95 };
int A_Crash_AttackRate[10] = { 5,10,15,20,25,30,35,40,45,52 };
int A_Crash_UseMana[10] = { 32,34,36,38,41,44,47,50,53,56 };

// Machado Veloz
int Swift_Axe_Speed[10] = { 2,4,6,8,10,11,12,13,14,15 };
int Swift_Axe_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Swift_Axe_UseMana[10] = { 40,44,48,52,56,60,64,68,72,76 };

// Quebra Ossos
int B_Crash_Damage[10] = { 50,55,60,65,70,75,80,85,90,95 };
int B_Crash_DemonDamage[10] = { 20,25,30,35,40,45,50,55,60,65 };
int B_Crash_UseMana[10] = { 34,36,38,41,44,47,50,53,56,59 };

// _______________________ TIER 4 _______________________

// Destroyer
int Destoryer_DamagePercent[10] = { 15,30,45,60,75,90,105,120,135,190 };
int Destoryer_AddCritical[10] = { 10,12,14,16,18,20,22,24,26,35 };
int Destoryer_UseMana[10] = { 46,48,50,52,54,56,58,60,62,64 };

// Fúria
//int Berserker_AddAttack[10] = { 20,40,60,80,100,120,140,160,180,200 };
//int Berserker_AddAttack[10] = { 1,2,3,4,5,6,7,8,9,10 };
int Berserker_AddAttack[10] = { 20,24,28,32,36,40,44,48,52,56 };
int Berserker_SubAbsorb[10] = { -2,-4,-6,-8,-10,-12,-14,-16,-18,-20 };
int Berserker_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Berserker_UseMana[10] = { 52,55,58,61,64,67,70,73,76,79 };

// Golpe Giratório
int Cyclone_Strike_DamagePercent[10] = { 15,22,29,36,43,50,57,64,71,78 };
int Cyclone_Strike_AreaDamage[10][2] = { { 120,150 },{ 135,165 },{ 150,180 },{ 165,195 },{ 180,210 },
{ 195,225 },{ 210,240 },{ 225,255 },{ 240,270 },{ 255,285 } };
int Cyclone_Strike_AttackNum[10] = { 5,5,6,6,7,7,8,8,9,9 };
int Cyclone_Strike_Area[10] = { 100,105,110,115,120,125,130,135,140,145 };
int Cyclone_Strike_UseMana[10] = { 50,53,56,59,62,65,68,71,74,77 };

// Bônus de Vitalidade
int Boost_Health_Life[10] = { 25,50,75,100,125,150,175,200,225,250 };

/*__________________________________________________________________________________________________________________________

SKILLS PIKEMAN
_____________________________________________________________________________________________________________________________*/

// _______________________ TIER 1 _______________________

// Sopro Afiado
int Pike_Wind_Throw_Height[10] = { 10,10,10,10,10,10,10,10,10,10 };
int Pike_Wind_Damage[10][2] = { { 3,20 },{ 5,27 },{ 7,34 },{ 9,41 },{ 11,48 },{ 13,52 },{ 15,59 },{ 17,66 },{ 19,73 },{ 21,80 } };
int Pike_Wind_DamagePercent[10] = { 1,2,3,4,5,6,7,8,9,10 };
int Pike_Wind_Push_Lenght[10] = { 70,75,80,85,90,95,100,105,110,120 };
int Pike_Wind_UseMana[10] = { 14,16,18,20,23,26,29,32,35,39 };

// Resistência a Gelo
int PlusIce[10] = { 5,10,15,20,25,30,35,40,45,50 };

// Ataque Crítico
int Critical_Hit_Critical[10] = { 15,19,23,26,29,32,34,36,38,40 };
int Critical_Hit_UseMana[10] = { 14,16,18,20,23,26,29,33,37,41 };

// Pulo Fatal
int Jumping_Crash_UseMana[10] = { 16,18,20,23,26,29,32,35,39,43 };
int Jumping_Crash_Attack_Rating[10] = { 100,110,120,130,140,150,160,170,180,260 };
int Jumping_Crash_Damage[10] = { 100,110,120,130,140,150,160,170,180,260 };

// _______________________ TIER 2 _______________________

// Espinhos de Gelo
int G_Pike_Damage[10][2] = { { 10,40 },{ 13,45 },{ 16,50 },{ 19,55 },{ 22,60 },{ 25,65 },{ 28,70 },{ 31,75 },{ 34,80 },{ 37,85 } };
int G_Pike_DamagePercent[10] = { 2,4,6,8,10,12,14,16,18,20 };
int G_Pike_Range[10] = { 80,82,84,86,88,90,92,94,96,98 };
int G_Pike_UseMana[10] = { 19,21,23,25,28,31,34,38,42,46 };
int G_Pike_Time[10] = { 3,4,5,6,7,8,9,10,11,12 };

// Tornado 
int Tornado_Damage[10] = { 15,22,29,36,43,50,57,64,71,78 };
int Tornado_Stun[10] = { 35,40,45,50,55,60,65,70,75,80 };
int Tornado_Range[10] = { 90, 100, 110, 120, 130, 140, 150, 160, 170, 180 };
int Tornado_UseMana[10] = { 23,25,27,29,32,35,38,42,46,51 };

// Mestre da Def.
int W_D_Mastery_Block[10] = { 2,4,6,8,10,11,12,13,14,24 };

// Expansão
int Expansion_Size[10] = { 20,40,60,80,100,120,140,160,180,200 };
int Expansion_Damage[10] = { 4,8,12,16,20,24,28,32,36,40 };
int Expansion_UseMana[10] = { 26,28,30,33,36,39,43,47,50,53 };

// _______________________ TIER 3 _______________________

// Lanças Venenosas
int VenomSpear_Damage[10][2] = { { 17,20 },{ 19,22 },{ 21,24 },{ 23,26 },{ 25,28 },{ 27,30 },{ 29,32 },{ 31,34 },{ 33,36 },{ 35,38 } };
int VenomSpear_DamagePercent[10] = { 2,4,6,8,10,12,14,16,18,20 };
int VenomSpear_Num[10] = { 3,6,9,12,15,18,21,24,27,30 };
int VenomSpear_Time[10] = { 6,6,7,7,8,8,9,9,10,10 };
int VenomSpear_Range[10] = { 90,94,98,102,106,110,114,118,122,126 };
int VenomSpear_UseMana[10] = { 30,33,36,39,42,45,48,51,54,57 };

// Desaparecer
float Vanish_Speed[10] = { 0.2f,0.4f,0.6f,0.8f,1.0f,1.2f,1.4f,1.6f,1.8f,2.0f };
int Vanish_Damage[10] = { 3,6,9,12,15,18,21,24,27,60 };
int Vanish_Range[10] = { -9,-18,-27,-36,-45,-54,-63,-72,-81,-90 };
int Vanish_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Vanish_UseMana[10] = { 40,43,46,49,52,55,58,62,66,70 };

// Mestre do ATQ Crítico
int Critical_Mastery_Critical[10] = { 1,2,3,4,5,6,7,8,9,10 };
//int Critical_Mastery_Power[10] = { 2,4,6,8,10,12,14,16,18,20 };
int Critical_Mastery_Power[10] = { 10,20,30,40,50,60,70,80,90,150 };

// Foice de Aço
int Chain_Lance_Damage[10] = { 12,18,24,30,36,42,48,54,62,85 };
int Chain_Lance_UseMana[10] = { 32,35,38,41,44,47,50,53,56,59 };

// _______________________ TIER 4 _______________________

// Olho Assassino
int Assassin_Eye_AddCritical[10] = { 1,2,3,4,5,6,7,8,9,10 };
int Assassin_Eye_M_SubCritical[10] = { -6,-7,-8,-9,-10,-11,-12,-13,-14,-15 };
int Assassin_Eye_Time[10] = { 11,12,13,14,15,16,17,18,19,20 };
int Assassin_Eye_UseMana[10] = { 47,49,51,53,55,57,59,61,63,65 };

// Golpe Carregado
int   Charging_Strike_DamagePercent[10] = { 5,10,15,20,25,30,35,40,45,120 };
int   Charging_Strike_CharingDamagePercent[10] = { 10,20,30,40,50,60,70,80,90,110 };
int   Charging_Strike_Time[10] = { 9,18,27,36,45,54,63,72,81,90 };
int   Charging_Strike_UseMana[10] = { 48,51,54,57,60,63,66,69,72,75 };

// Furtivo
int Vague_EvasionPercent[10] = { 6,8,10,12,14,17,20,23,26,34 };
int Vague_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Vague_UseMana[10] = { 55,58,61,64,67,70,73,76,79,82 };

// Mestre das Sombras
int Shadow_Master_DamagePercent[10] = { 8,16,24,32,40,48,56,64,72,100 };
int Shadow_Master_AddHit[10] = { 110,120,130,140,150,160,170,180,190,200 };
int Shadow_Master_ShadowNum[10] = { 3,3,4,4,5,5,6,6,7,7 };
int Shadow_Master_UseMana[10] = { 52,55,58,61,64,67,70,73,76,79 };

/*__________________________________________________________________________________________________________________________

SKILLS ARQUEIRA
_____________________________________________________________________________________________________________________________*/

// _______________________ TIER 1 _______________________

// Falcão Vigia
int Scout_Hawk_Attack_Rate[10] = { 10,20,30,40,50,60,70,80,90,100 };
int Scout_Hawk_UseTime[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Scout_Hawk_UseMana[10] = { 14,16,18,20,23,26,30,34,39,44 };

// Mestra do Tiro
int S_Mastery_DamagePercent[10] = { 6,12,14,24,30,36,42,48,54,60 };

// Flecha de Vento
int Wind_Arrow_Speed[10] = { 2,2,2,3,3,3,4,4,4,5 };
int Wind_Arrow_Damage[10] = { 73,76,79,82,85,88,91,94,97,100 };
int Wind_Arrow_UseMana[10] = { 12,14,16,18,20,23,26,29,32,35 };

// Mira Perfeita
int Perfect_Aim_Attack_Rate[10] = { 10,20,30,40,50,60,70,80,90,100 };
int Perfect_Aim_Damage[10] = { 6,12,18,24,30,36,42,48,54,60 };
int Perfect_Aim_DamagePercent[10] = { 2,4,6,8,10,12,14,16,18,20 };
int Perfect_Aim_Damage_LV[10] = { 8,8,8,8,7,7,7,6,6,6 };
int Perfect_Aim_UseMana[10] = { 14,16,18,20,22,25,28,31,35,39 };

// _______________________ TIER 2 _______________________

// Olho de Dion
int D_Eye_Attack_Rate[10] = { 10,20,30,40,50,60,70,80,90,100 };
//int D_Eye_Attack_Rate[10] = { 1,2,3,4,5,6,7,8,9,10 };

// Falcão
int Falcon_Damage[10][2] = { { 20,30 },{ 40,60 },{ 60,90 },{ 80,120 },{ 100,150 },{ 120,180 },{ 140,210 },{ 160,240 },{ 180,270 },{ 200,300 } };
int Falcon_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Falcon_UseMana[10] = { 24,26,28,30,33,36,39,43,47,52 };

// Flecha da Fúria
int A_Rage_ArrowNum[10] = { 2,3,4,5,6,7,8,9,10,11 };
int A_Rage_Damage[10] = { 1,1,2,2,3,3,4,4,5,5 };
int A_Rage_Area[10] = { 60,70,80,90,100,110,120,130,140,150 };
int A_Rage_UseMana[10] = { 24,26,28,31,34,37,40,44,48,53 };

// Avalanche
int Avalanche_Speed[10] = { 1,1,1,2,2,2,3,3,4,5 };
int Avalanche_Damage[10] = { 15,22,29,36,43,50,57,66,71,78 };
int Avalanche_ArrowNum[10] = { 3,3,3,4,4,4,5,5,5,6 };
int Avalanche_UseMana[10] = { 25,28,31,34,38,42,46,51,56,61 };

// _______________________ TIER 3 _______________________

// Tiro Elemental
int Elemental_Shot_Ice[10][2] = { { 10,20 },{ 13,24 },{ 16,28 },{ 19,32 },{ 22,36 },{ 25,40 },{ 28,44 },{ 31,48 },{ 34,52 },{ 37,56 } };
int Elemental_Shot_Fire[10][2] = { { 12,22 },{ 17,27 },{ 22,32 },{ 27,37 },{ 32,42 },{ 37,47 },{ 42,52 },{ 47,57 },{ 52,62 },{ 57,67 } };
int Elemental_Shot_Lightning[10][2] = { { 5,17 },{ 9,22 },{ 13,27 },{ 17,32 },{ 21,37 },{ 25,42 },{ 29,47 },{ 33,52 },{ 37,57 },{ 41,62 } };
int Elemental_ShotPercent[10] = { 4,8,12,16,20,24,28,32,36,40 };
int Elemental_Shot_UseMana[10] = { 27,29,31,33,36,39,42,45,48,51 };

// Falcão Dourado
int Golden_Falcon_Damage[10] = { 120,125,130,135,140,145,150,155,160,165 };
float Golden_Falcon_LifeRegen[10] = { 1.0f,1.2f,1.6f,1.8f,2.2f,2.5f,2.7f,3.0f,3.4f,3.7f };
int Golden_Falcon_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Golden_Falcon_UseMana[10] = { 33,36,39,42,46,50,54,59,64,70 };

// Tiro Explosivo
int BombShot_Damage[10] = { 5,10,15,20,25,30,35,40,45,50 };
int BombShot_DemonDamage[10] = { 5,10,15,20,25,30,35,40,45,50 };
int BombShot_AddDamage[10][2] = { { 15,27 },{ 18,31 },{ 21,35 },{ 24,39 },{ 27,43 },{ 30,47 },{ 33,51 },{ 36,55 },{ 39,59 },{ 42,63 } };
int BombShot_Area[10] = { 82,84,86,88,90,92,94,96,98,100 };
int BombShot_UseMana[10] = { 28,31,34,37,40,43,46,49,52,53 };

// Perfuração
int Perforation_Damage[10] = { 17,26,35,44,53,62,71,80,89,98 };
int Perforation_Critical[10] = { 4,8,12,16,20,24,28,32,36,40 };
int Perforation_UseMana[10] = { 28,31,34,37,40,43,46,49,52,53 };
int Perforation_Attack_Range[10] = { 7,14,21,28,35,42,49,56,63,70 };

// _______________________ TIER 4 _______________________

// Invocar Wolverine
int Recall_Wolverin_Damage[10][2] = { { 50,100 },{ 100,150 },{ 150,200 },{ 200,250 },{ 250,300 },
{ 300,350 },{ 350,400 },{ 400,450},{ 450,500 },{ 500,550 } };
int Recall_Wolverin_Hit[10] = { 400,800,1200,1600,2000,2400,2800,3200,3600,4000 };
int Recall_Wolverin_Defense[10] = { 1000,2000,3000,4000,5000,6000,7000,8000,9000,10000 };
int Recall_Wolverin_Life[10] = { 3000,6000,9000,12000,15000,18000,21000,24000,27000,30000 };
int Recall_Wolverin_UseMana[10] = { 52,56,60,64,68,72,76,80,84,88 };

// Mestra da Esquiva
int Evasion_Mastery_AddPercent[10] = { 11,12,13,14,15,19,20,21,22,24 };

// Tiro Fênix
int   Phoenix_Shot_DamagePercent[10] = { 50,64,78,92,106,120,134,148,162,235 };
int   Phoenix_Shot_Time[10] = { 9,18,27,36,45,54,63,72,81,90 };
int   Phoenix_Shot_UseMana[10] = { 33,35,37,40,43,46,50,54,58,62 };

// Força da Natureza
int Force_Of_Nature_AddDamage[10] = { 20,30,40,50,60,70,80,90,100,140 };
int Force_Of_Nature_AddHit[10] = { 12,24,36,48,60,72,84,96,108,200 };
int Force_Of_Nature_FalconAddDamage[10] = { 22,26,30,34,38,42,46,50,54,75 };
int Force_Of_Nature_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Force_Of_Nature_UseMana[10] = { 51,54,57,60,63,66,69,72,75,78 };

/*__________________________________________________________________________________________________________________________

SKILLS CAVALEIRO
_____________________________________________________________________________________________________________________________*/

// _______________________ TIER 1 _______________________

// Rajada Sagrada
int Sword_Blast_UseMana[10] = { 8,10,12,15,18,21,25,29,33,38 };
int Sword_Blast_Damage[10][2] = { { 12,16 },{ 15,20 },{ 18,24 },{ 21,28 },{ 24,32 },{ 27,36 },{ 30,40 },{ 33,44 },{ 36,48 },{ 39,52 } };
int Sword_Blast_DamagePercent[10] = { 2,4,6,8,10,12,14,16,18,20 };
int Sword_Blast_ShootingRange[10] = { 80,84,88,92,96,100,104,108,112,116 };

// Corpo Sagrado
int HolyBody_UseMana[10] = { 18,21,24,27,30,34,38,42,46,50 };
int HolyBody_Absorb[10] = { 5,10,15,20,25,30,35,40,45,50 };
int HolyBody_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };

// Treinamento Físico
int P_Traning_Stamina[10] = { 5,10,15,20,25,30,35,40,45,50 };

// Golpe Duplo
int D_Crash_UseMana[10] = { 18,20,22,24,27,30,33,36,39,42 };
int D_Crash_Damage[10] = { 15,30,45,60,75,90,105,120,135,150 };
int D_Crash_Critical[10] = { 1,2,3,4,5,6,7,8,9,10 };

// _______________________ TIER 2 _______________________

// Valor Sagrado
int Holy_Valor_Damage[10] = { 5,10,15,20,25,30,34,38,40,42 };
int Holy_Valor_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Holy_Valor_Mana[10] = { 23,26,29,32,35,38,41,44,47,50 };

// Brandish
int Brandish_Range[10] = { 60,70,80,90,100,110,120,130,140,150 };
int Brandish_Damage[10] = { 8,16,24,32,40,48,56,64,72,80 };
int Brandish_Mana[10] = { 22,24,26,28,30,33,36,39,42,45 };

// Piercing
int Piercing_Damage[10] = { 4,8,12,16,20,24,28,32,36,40 };
int Piercing_Attack_Rating[10] = { 10,20,30,40,50,60,70,80,90,100 };
int Piercing_Mana[10] = { 24,26,28,30,32,34,36,38,40,42 };

// Espírito Drástico
int Drastic_Spirit_Defense[10] = { 3,6,9,12,15,18,21,24,27,30 };
int Drastic_Spirit_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Drastic_Spirit_Mana[10] = { 25,27,29,32,35,38,41,45,49,54 };

// _______________________ TIER 3 _______________________

// Mestre da Espada
int Sword_Mastery_DamagePercent[10] = { 22,26,30,34,38,42,46,50,54,58 };


// Escudo Divino
int D_Inhalation_Life[10] = { 9,18,27,36,45,54,63,72,81,90 };
int D_Inhalation_Block[10] = { 1,2,3,4,5,6,7,8,9,10 };
int D_Inhalation_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int D_Inhalation_UseMana[10] = { 30,33,36,39,43,47,51,55,60,65 };

// Encantamento Sagrado
int H_Incantation_Success[10] = { 45,54,62,69,75,80,84,88,92,96 };
int H_Incantation_AddLife[10] = { 30,60,90,120,150,180,210,240,270,300 };
int H_Incantation_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int H_Incantation_UseMana[10] = { 36,39,42,45,48,52,56,60,65,70 };

// Grande Cruzada
int Grand_Cross_Damage[10] = { 35,40,45,50,55,60,65,70,75,120 };
int Grand_Cross_AttackRate[10] = { 35,40,45,50,55,60,65,70,75,115 };
int Grand_Cross_UndeadDamage[10] = { 35,40,45,50,55,60,65,70,75,80 };
int Grand_Cross_UseMana[10] = { 28,31,34,37,40,43,46,49,52,55 };

// _______________________ TIER 4 _______________________

// Espada da Justiça
int Sword_Of_Justice_DamagePercent[10] = { 70,80,90,100,110,120,130,140,150,160 };
int Sword_Of_Justice_Area[10] = { 100,110,120,130,140,160,180,200,220,240 };
int Sword_Of_Justice_UseMana[10] = { 50,53,56,59,62,65,68,71,74,77 };

// Escudo dos Deuses
int Godly_Shield_AbsorbPercent[10] = { 2,4,6,8,10,12,14,16,18,20 };
int Godly_Shield_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Godly_Shield_UseMana[10] = { 47,50,53,56,59,62,65,68,71,74 };

// Benção Divina
//int God_Bless_AddDamage[10] = { 10,20,30,40,50,60,70,80,90,100 };
int God_Bless_AddDamage[10] = { 30,40,50,60,70,80,90,100,110,120 };
int God_Bless_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int God_Bless_UseMana[10] = { 57,60,63,66,69,72,75,78,81,84 };

// Piercing Divino
int Divine_Piercing_DamagePercent[10] = { 55,60,65,70,75,80,85,90,95,130 };
int Divine_Piercing_AddHit[10] = { 20,30,40,50,50,60,70,80,80,120 };
int Divine_Piercing_AttackNum[10] = { 3,3,3,3,5,5,5,5,7,7 };
int Divine_Piercing_UseMana[10] = { 45,47,49,51,53,55,57,59,61,63 };

/*__________________________________________________________________________________________________________________________

SKILLS ATALANTA
_____________________________________________________________________________________________________________________________*/

// _______________________ TIER 1 _______________________

// Golpe de Escudo
int S_Strike_UseMana[10] = { 16,18,20,22,24,27,30,33,36,40 };
int S_Strike_Damage[10][2] = { { 4,20 },{ 5,25 },{ 6,30 },{ 8,35 },{ 10,40 },{ 12,45 },{ 14,50 },{ 16,55 },{ 18,60 },{ 20,65 } };
int S_Strike_DamagePercent[10] = { 2,4,6,8,10,12,14,16,18,20 };
int S_Strike_Stun[10] = { 6,9,12,15,18,21,24,27,30,34 };

// Farina
int Farina_UseMana[10] = { 17,19,21,23,26,29,32,35,38,41 };
int Farina_Speed[10] = { 1,1,2,2,3,3,4,4,5,5 };
int Farina_AttackRate[10] = { 10,20,30,40,50,60,70,80,90,100 };

// Mestra do Arremesso
int T_Mastery_Damage[10] = { 10,20,30,40,50,60,70,80,90,100 };

// Lança Gigante
int V_Spear_UseMana[10] = { 19,21,23,25,28,31,34,37,40,43 };
int V_Spear_Damage[10][2] = { { 4,10 },{ 6,15 },{ 8,20 },{ 10,25 },{ 11,30 },{ 12,35 },{ 13,40 },{ 14,45 },{ 15,50 },{ 16,55 } };
int V_Spear_DamagePercent[10] = { 4,8,12,16,20,24,28,32,36,40 };

// _______________________ TIER 2 _______________________

// Windy
//int Windy_Attack_Rating[10] = { 5,10,15,20,25,30,35,40,45,50 };
int Windy_Attack_Rating[10] = { 10,20,30,40,50,60,70,80,90,100 };
int Windy_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Windy_Mana[10] = { 24,26,28,30,32,34,37,40,44,48 };

// Lança Giratória
int Twist_Javelin_Damage[10] = { 6,12,18,24,30,36,42,48,54,60 };
int Twist_Javelin_Attack_Rating[10] = { 1,2,3,4,5,6,7,8,9,10 };
int Twist_Javelin_Mana[10] = { 20,22,24,27,30,33,36,40,44,48 };

// Ladrão de Almas
int Soul_Sucker_Absorb[10] = { 10,13,16,19,22,25,28,31,34,37 };
int Soul_Sucker_Mana[10] = { 25,28,31,34,38,42,46,50,55,60 };

// Lança de Fogo
int Fire_Javelin_Damage[10][2] = { { 20,30 },{ 25,35 },{ 30,40 },{ 35,45 },{ 40,50 },{ 45,55 },{ 50,60 },{ 55,65 },{ 60,70 },{ 65,75 } };
int Fire_Javelin_DamagePercent[10] = { 8,16,24,32,40,48,56,64,72,80 };
int Fire_Javelin_Mana[10] = { 25,27,29,32,35,38,41,44,47,50 };

// _______________________ TIER 3 _______________________

// Lança Partida
int Split_Javelin_AttackNum[10] = { 3,3,3,3,3,3,3,3,3,3 };
//int Split_Javelin_Damage[10] = { 30,60,90,120,150,180,210,240,270,300 };
int Split_Javelin_Damage[10] = { 15, 30, 45, 60, 75, 90, 105, 120, 135, 150 };
int Split_Javelin_AttackRate[10] = { 1,2,3,4,5,6,7,8,9,10 };
int Split_Javelin_UseMana[10] = { 30,33,36,39,42,45,48,51,54,57 };

// Triunfo de Valhalla
//int T_Of_Valhalla_Damage[10] = { 5,10,15,20,25,30,35,40,45,50 };
int T_Of_Valhalla_Damage[10] = { 10,20,30,40,50,60,70,80,90,100 };
int T_Of_Valhalla_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int T_Of_Valhalla_UseMana[10] = { 32,34,36,39,42,45,49,54,59,65 };

// Lança de Raio
int Lightning_Javelin_Damage[10][2] = { { 20,40 },{ 23,46 },{ 26,52 },{ 29,58 },{ 32,64 },{ 35,70 },{ 38,76 },{ 41,82 },{ 44,88 },{ 47,96 } };
int Lightning_Javelin_DamagePercent[10] = { 2,4,6,8,10,12,14,16,18,20 };
int Lightning_Javelin_UseMana[10] = { 30,32,34,37,40,43,47,50,53,56 };

// Chuva de Lanças
int Storm_Javelin_Damage[10] = { 2,4,6,8,10,12,14,16,18,20 };
int Storm_Javelin_UseMana[10] = { 34,36,38,41,44,47,50,53,56,59 };

// _______________________ TIER 4 _______________________

// Inferno de Valhalla
int Hall_Of_Valhalla_AddEvation[10] = { 5,7,9,11,13,15,17,19,21,23 };
int Hall_Of_Valhalla_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Hall_Of_Valhalla_UseMana[10] = { 36,39,42,45,48,52,56,60,65,70 };

// Fúria-X
int X_Rage_DamagePercent[10] = { 40,47,54,61,67,73,79,84,89,94 };
int X_Rage_Area[10] = { 100,105,110,115,120,125,130,135,140,145 };
int X_Rage_UseMana[10] = { 34,36,38,41,44,47,50,54,58,62 };

// Lança de Gelo
int Frost_Javelin_IceAddDamage[10][2] = { { 40,50 },{ 42,54 },{ 44,58 },{ 46,62 },{ 48,66 },
{ 50,70 },{ 52,74},{54,78 },{ 56,82 },{ 58,86 } };
int Frost_Javelin_SpeedSubPercent[10] = { 6,7,8,9,10,11,12,13,14,15 };
int Frost_Javelin_IceTime[10] = { 4,4,4,4,4,4,5,5,5,5 };
int Frost_Javelin_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Frost_Javelin_UseMana[10] = { 33,36,39,42,44,48,52,56,60,65 };

// Vingança
int Vengeance_DamagePercent[10] = { 50,64,78,92,106,120,134,140,140,150 };
int Vengeance_Range[10] = { 10,15,20,25,30,35,40,45,50,55 };
int Vengeance_UseMana[10] = { 33,35,37,39,41,43,45,47,49,51 };
int Vengeance_AddCritical[10] = { 2,4,6,8,10,13,16,19,22,25 };

/*__________________________________________________________________________________________________________________________

SKILLS MAGO
_____________________________________________________________________________________________________________________________*/

// _______________________ TIER 1 _______________________


// Agonia
int Agony_UseMana[10] = { 5,6,7,8,9,10,11,12,13,14 };
int Agony_ConvLife[10] = { 65,60,55,50,45,40,35,30,25,20 };
int Agony_RecoveryMana[10] = { 10,20,30,40,50,60,70,80,90,100 };

// Fagulha
int FireBolt_UseMana[10] = { 16,18,20,22,25,28,31,34,38,42 };
int FireBolt_Damage[10][2] = { { 10,20 },{ 13,24 },{ 16,28 },{ 19,32 },{ 21,36 },{ 24,40 },{ 27,44 },{ 30,48 },{ 33,52 },{ 36,56 } };
int FireBolt_DamagePercent[10] = { 5,10,15,20,25,30,35,40,45,50 };

// Zenith
int Zenith_UseMana[10] = { 18,20,22,25,28,31,35,39,43,48 };
int Zenith_Element[10] = { 5,10,15,20,25,30,35,40,45,50 };
int Zenith_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };

// Bola de Fogo
int FireBall_UseMana[10] = { 22,24,26,28,31,34,38,42,46,50 };
int FireBall_Damage[10][2] = { { 26,50 },{ 30,57 },{ 34,64 },{ 38,71 },{ 42,78 },{ 46,85 },{ 50,92 },{ 54,99 },{ 58,106 },{ 62,113 } };
int FireBall_DamagePercent[10] = { 20,22,24,26,28,30,32,34,36,38 };
int FireBall_Area[10] = { 70,72,74,76,78,80,82,84,86,88 };
int FireBall_Range[10] = { 163,166,169,172,175,178,181,184,187,190 };

// _______________________ TIER 2 _______________________

// Mestre da Mente
int Mental_Mastery_Mana[10] = { 4,8,12,16,20,24,28,32,36,40 };

// Watornado
int Watornado_Damage[10][2] = { { 30,56 },{ 34,63 },{ 38,70 },{ 42,77 },{ 46,84 },{ 50,91 },{ 54,98 },{ 58,105 },{ 62,112 },{ 66,119 } };
int Watornado_DamagePercent[10] = { 35,40,45,50,55,60,65,70,75,100 };
int Watornado_Area[10] = { 70,74,78,82,86,90,94,98,102,106 };
int Watornado_Range[10] = { 170,174,178,182,186,190,194,198,202,206 };
int Watornado_Mana[10] = { 25,27,29,32,35,38,42,46,50,55 };

// Encanto
int Enchant_Weapon_Damage_Ice[10][2] = { { 3,8 },{ 6,12 },{ 9,16 },{ 12,20 },{ 15,24 },{ 18,28 },{ 21,32 },{ 24,36 },{ 27,40 },{ 30,44 } };
int Enchant_Weapon_Damage_Fire[10][2] = { { 4,10 },{ 8,16 },{ 12,22 },{ 16,28 },{ 20,34 },{ 24,40 },{ 28,46 },{ 32,52 },{ 36,58 },{ 40,64 } };
int Enchant_Weapon_Damage_Lightning[10][2] = { { 4,8 },{ 6,13 },{ 8,18 },{ 10,23 },{ 12,28 },{ 14,33 },{ 16,38 },{ 18,43 },{ 20,48 },{ 22,53 } };
int Enchant_Weapon_Damage[10] = { 4,8,12,16,20,24,28,32,36,40 };
//int Enchant_Weapon_Damage[10] = { 11,22,33,44,55,66,77,88,99,110 };
int Enchant_Weapon_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Enchant_Weapon_Mana[10] = { 30,32,34,37,40,44,48,53,58,64 };

// Raio da Morte
int Dead_Ray_Damage[10][2] = { { 65,89 },{ 70,95 },{ 75,101 },{ 80,107 },{ 85,113 },{ 90,119 },{ 95,125 },{ 100,131 },{ 105,137 },{ 120,163 } };
int Dead_Ray_Damage_Percent[10] = { 75,80,85,90,95,100,105,110,115,120 };
int Dead_Ray_Range[10] = { 185,190,195,200,205,210,215,220,225,230 };
int Dead_Ray_Mana[10] = { 26,29,32,35,39,43,47,51,55,59 };

// _______________________ TIER 3 _______________________

// Escudo Energético
int Energy_Shield_DecDamage[10] = { 10,13,16,19,22,25,28,30,32,34 };
int Energy_Shield_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Energy_Shield_UseMana[10] = { 34,37,40,43,47,51,55,60,66,72 };

// Terremoto
int Diastrophism_Damage[10][2] = { { 20,56 },{ 27,64 },{ 34,72 },{ 41,80 },{ 48,88 },{ 55,96 },{ 62,104 },{ 69,112 },{ 76,120 },{ 83,128 } };
int Diastrophism_Damage_Percent[10] = { 20,24,28,32,36,40,44,48,52,56 };
int Diastrophism_Area[10] = { 100,105,110,115,120,125,130,135,140,145 };
int Diastrophism_UseMana[10] = { 30,33,36,39,43,47,51,56,61,67 };

// Espírito Elemental
float Spirit_Elemental_RegenMana[10] = { 0.2f,0.4f,0.6f,0.8f,1.0f,1.2f,1.4f,1.6f,1.8f,2.0f };
//int Spirit_Elemental_Damage[10] = { 10,20,30,40,50,60,70,80,90,100 };
int Spirit_Elemental_Damage[10] = { 20,26,32,38,44,50,56,62,68,74 };
int Spirit_Elemental_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Spirit_Elemental_UseMana[10] = { 36,39,42,45,48,51,54,57,60,63 };

// Espada Dançante	
int Dancing_Sword_IceDamage[10][2] = { { 20,26 },{ 22,29 },{ 24,32 },{ 26,35 },{ 28,38 },{ 30,41 },{ 32,44 },{ 34,47 },{ 36,50 },{ 38,53 } };
int Dancing_Sword_FireDamage[10][2] = { { 20,26 },{ 23,30 },{ 26,34 },{ 29,38 },{ 32,42 },{ 35,46 },{ 38,50 },{ 41,54 },{ 44,58 },{ 47,62 } };
int Dancing_Sword_Damage[10][2] = { { 25,75 },{ 50,100 },{ 75,125 },{ 100,150 },{ 125,175 },{ 150,200 },{ 175,225 },{ 200,250},{ 225,275 },{ 250,300 } };
int Dancing_Sword_AttackDelay[10] = { 4,4,4,3,3,3,2,2,2,1 };
int Dancing_Sword_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Dancing_Sword_UseMana[10] = { 35,37,39,42,45,48,52,56,61,66 };

// _______________________ TIER 4 _______________________

// Chama Elemental
int Fire_Elemental_Damage[10][2] = { { 75,100 },{ 150,200 },{ 225,300 },{ 300,400 },{ 375,500 },
{ 450,600 },{ 525,700 },{ 600,800},{ 675,900 },{ 750,1000 } };
int Fire_Elemental_Hit[10] = { 500,550,600,650,700,750,800,850,900,950 };
int Fire_Elemental_Life[10] = { 3000,6000,9000,12000,15000,18000,21000,24000,27000,30000 };
int Fire_Elemental_UseMana[10] = { 52,56,60,64,68,72,76,80,84,88 };

// Ondas de Fogo
int Flame_Wave_FireDamage[10][2] = { { 110,126 },{ 120,138 },{ 130,150 },{ 140,162 },{ 150,150 },
{ 150,160 },{ 160,160 },{ 160,160 },{ 160,160 },{ 160,160 } };
int Flame_Wave_FireDamage_Percent[10] = { 20,40,60,80,100,120,140,160,180,200 };
int Flame_Wave_Area[10] = { 110,120,130,140,150,160,170,180,190,200 };
int Flame_Wave_UseMana[10] = { 75,79,83,87,91,95,99,103,107,111 };

// Distorção
int Distortion_SpeedSubPercent[10] = { 4,6,8,10,12,14,16,18,20,22 };
int Distortion_DamageSubPercent[10] = { 5,6,7,8,9,10,11,12,13,14 };
int Distortion_Area[10] = { 120,125,130,135,140,145,150,155,160,165 };
int Distortion_Time[10] = { 4,4,4,4,4,5,5,5,5,5 };
int Distortion_UseMana[10] = { 105,110,115,120,125,130,135,140,145,150 };

// Meteóro
int Meteo_Damage[10][2] = { { 116,146 },{ 128,158 },{ 140,170 },{ 152,182 },{ 164,194 },
{ 176,206 },{ 188,218 },{ 200,230 },{ 212,242 },{ 224,254 } };
//int Meteo_Damage_Percent[10] = { 30,60,90,120,150,180,210,240,270,300 };
//int Meteo_Damage_Percent[10] = { 20,40,60,80,100,120,140,160,180,200 };
int Meteo_Damage_Percent[10] = { 75,80,85,90,95,100,105,110,115,120 };
int Meteo_Area[10] = { 100,105,110,115,120,125,130,135,140,145 };
int Meteo_UseMana[10] = { 100,104,108,112,116,120,124,128,132,136 };

/*__________________________________________________________________________________________________________________________

SKILLS SACER
_____________________________________________________________________________________________________________________________*/

// _______________________ TIER 1 _______________________

// Cura
int Healing_UseMana[10] = { 11,14,17,20,24,28,32,37,42,47 };
int Healing_Heal[10][2] = { { 25,30 },{ 50,60 },{ 75,90 },{ 100,120 },{ 125,150 },{ 150,180 },{ 175,210 },{ 200,240 },{ 225,270 },{ 250,300 } };

// Fagulha Sagrada
int HolyBolt_UseMana[10] = { 14,17,20,23,27,31,35,40,45,50 };
int HolyBolt_Damage[10][2] = { { 10,22 },{ 13,25 },{ 16,28 },{ 19,31 },{ 22,34 },{ 25,37 },{ 28,41 },{ 31,45 },{ 34,49 },{ 37,53 } };
int HolyBolt_DamagePercent[10] = { 37,39,41,43,45,47,49,51,53,55 };

// Espinhos Múltiplos
int M_Spark_UseMana[10] = { 16,19,22,25,29,33,37,42,47,52 };
int M_Spark_Damage[10][2] = { { 5,10 },{ 6,12 },{ 7,14 },{ 8,16 },{ 9,18 },{ 10,20 },{ 11,21 },{ 12,22 },{ 13,23 },{ 44,64 } };
int M_Spark_Damage_Percent[10] = { 8,10,12,8,10,12,10,12,10,12 };
int M_Spark_Num[10] = { 3,3,4,4,5,5,6,6,7,7 };

// Feitiço Divino
int HolyMind_UseMana[10] = { 22,25,28,32,36,40,45,50,55,60 };
int HolyMind_DecDamage[10] = { 10,13,16,19,22,25,28,30,32,34 };
int HolyMind_Time[10] = { 6,7,8,9,10,11,12,13,14,15 };

// _______________________ TIER 2 _______________________

// Meditação
float Meditation_Regen[10] = { 2.0f,4.0f,6.0f,8.0f,10.0f,12.0f,14.0f,16.0f,18.0f,20.0f };
//int Meditation_Power[10] = { 10, 20, 30, 40, 50, 60, 70, 80, 90, 100 };
int Meditation_Power[10] = { 26,52,78,104,130,156,182,208,234,260 };

// Raios Divinos
int Divine_Lightning_Damage[10][2] = { { 20,40 },{ 23,44 },{ 26,48 },{ 29,52 },{ 32,56 },{ 35,60 },{ 38,64 },{ 41,68 },{ 44,72 },{ 47,76 } };
int Divine_Lightning_Damage_Percent[10] = { 32,34,36,38,40,48,56,64,72,80 };
int Divine_Lightning_Num[10] = { 3,3,3,4,4,4,5,5,5,6 };
int Divine_Lightning_Mana[10] = { 24,26,28,31,34,37,40,44,48,53 };

// Reflexão Divina
int Holy_Reflection_Return_Damage[10] = { 15,30,45,60,75,90,105,120,135,150 };
int Holy_Reflection_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Holy_Reflection_Mana[10] = { 24,27,30,33,36,40,44,48,52,57 };

// Cura Máxima
int Grand_Healing[10][2] = { { 25,30 },{ 50,60 },{ 75,90 },{ 100,120 },{ 125,150 },{ 150,180 },{ 175,210 },{ 200,240 },{ 225,270 },{ 250,300 } };
int Grand_Healing_Range[10] = { 300,310,320,330,340,350,360,370,380,390 };
int Grand_Healing_Mana[10] = { 24,26,29,32,36,40,44,49,54,59 };

// _______________________ TIER 3 _______________________

// Esferas de Vigor
int Vigor_Ball_Damage[10][2] = { { 46,71 },{ 50,75 },{ 54,79 },{ 58,83 },{ 62,87 },{ 66,91 },{ 70,95 },{ 74,99 },{ 78,103 },{ 82,107 } };
int Vigor_Ball_Damage_Percent[10] = { 75,80,85,90,95,100,105,110,115,120 };
int Vigor_Ball_UseMana[10] = { 26,28,30,33,36,39,42,45,48,51 };

// Ressureição
int Resurrection_Percent[10] = { 40,47,54,61,67,73,79,84,89,94 };
int Resurrection_Exp[10] = { 100,150,200,250,300,350,400,450,500,550 };
int Resurrection_UseMana[10] = { 70,66,62,58,54,50,46,42,38,34 };

// Extinção
int Extinction_Percent[10] = { 60,64,68,72,76,80,84,88,92,96 };
int Extinction_Amount[10] = { 3,6,9,12,15,18,21,24,27,30 };
int Extinction_UseMana[10] = { 30,32,34,37,40,43,47,51,55,60 };

// HP Virtual
int Virtual_Life_Percent[10] = { 3,6,9,12,15,18,21,24,27,30 };
int Virtual_Life_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Virtual_Life_UseMana[10] = { 60,63,66,69,73,77,81,86,91,97 };

// _______________________ TIER 4 _______________________

// Espinhos Glaciais
int Glacial_Spike_Damage[10][2] = { { 80,100 },{ 90,110 },{ 100,120 },{ 110,130 },{ 120,140 },
{ 130,150 },{ 140,160 },{ 150,170 },{ 160,180 },{ 170,190 } };
int Glacial_Spike_Damage_Percent[10] = { 85,90,95,100,105,110,115,120,125,130 };
int Glacial_Spike_Area[10] = { 150,155,160,165,170,175,180,185,190,195 };
int Glacial_Spike_UseMana[10] = { 65,68,71,74,77,80,83,86,89,92 };

// Campo de Regen
float Regeneration_Field_LifeRegen[10] = { 2.0f,4.0f,6.0f,8.0f,10.0f,12.0f,14.0f,16.0f,18.0f,20.0f };
float Regeneration_Field_ManaRegen[10] = { 3.0f,6.0f,9.0f,12.0f,15.0f,18.0f,21.0f,24.0f,27.0f,30.0f };
int   Regeneration_Field_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int   Regeneration_Field_Area[10] = { 250,260,270,280,290,300,310,320,330,340 };
int   Regeneration_Field_UseMana[10] = { 100,104,108,112,116,120,124,128,132,136 };

// Raios Contínuos
int Chain_Lightning_Damage[10][2] = { { 100,130 },{ 108,138 },{ 116,146 },{ 124,154 },{ 132,162 },
{ 140,170 },{ 148,178 },{ 156,186 },{ 164,194 },{ 172,202 } };
int Chain_Lightning_Damage_Percent[10] = { 85,90,95,100,105,110,115,120,125,130 };
int Chain_Lightning_Num[10] = { 5,5,6,6,7,7,8,8,9,9 };
int Chain_Lightning_Range[10] = { 110,120,130,140,150,160,170,180,190,200 };
int Chain_Lightning_UseMana[10] = { 76,79,82,85,88,91,94,97,100,103 };

// Invocar Muspell
int Summon_Muspell_Damage[10][2] = { { 25,75 },{ 50,100 },{ 75,125 },{ 100,150 },{ 125,175 },
{ 150,200 },{ 175,225 },{ 200,250},{ 225,275 },{ 250,300 } };
int Summon_Muspell_Attack_Delay[10] = { 4,4,4,3,3,3,2,2,2,1 };
int Summon_Muspell_UndeadAbsorbPercent[10] = { 5,10,15,20,25,30,35,40,45,50 };
int Summon_Muspell_BlockPercent[10] = { 6,7,8,9,10,11,12,13,14,15 };
//int Summon_Muspell_BlockPercent[10] = { 3,6,9,12,15,18,21,24,27,30 };
int Summon_Muspell_Time[10] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300 };
int Summon_Muspell_UseMana[10] = { 110,114,118,122,126,130,134,138,140,146 };

// Desconhecido.
int C_Skill_HpPoint[10] = { 100,110,120,130,140,150,160,170,180,190 };
int C_Skill_AttPercent[10] = { 10,11,12,13,14,15,16,17,18,19 };
int C_Skill_EvaPercent[10] = { 10,11,12,13,14,15,16,17,18,19 };


/*__________________________________________________________________________________________________________________________

Tabela de Skills
Organizada e reestruturada por Zaraki.

__________________________________________________________________________________________________________________________*/