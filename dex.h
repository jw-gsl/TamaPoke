#pragma once
#include <stdint.h>

// GENERADO por tools/gen_dex.py desde tools/dex_data.py - no editar

#define DEX_COUNT 386  // numeros reales de la Pokedex nacional 
#define DEX_EEVEE 133  // rama al azar: 134/135/136

// rareza: 0 = solo por evolucion, 1 = comun, 2 = raro, 3 = legendario
enum : uint8_t { R_EVO = 0, R_COMUN, R_RARO, R_LEGENDARIO };

struct DexEntry {
  const char *name;
  uint16_t evolvesTo;   // numero de dex, 0 = forma final
  uint8_t evolveLevel;
  uint8_t rarity;       // sale de huevo si > 0
  uint16_t accent;      // color RGB565 del tipo para la UI
  uint8_t bHp, bAtk, bDef, bSpe;  // base stats (PokeAPI)
  uint8_t biome;        // 0 pradera 1 playa 2 bosque 3 volcan 4 montana 5 nieve
};

static const DexEntry DEX_TBL[DEX_COUNT + 1] = {
  { "?", 0, 0, 0, 0x2946, 50, 50, 50, 50, 0 },  // 0: sin usar
  { "BULBASAUR", 2, 16, R_COMUN, 0x3C49, 45, 49, 49, 45, 2 },  // 1 planta
  { "IVYSAUR", 3, 32, R_EVO, 0x3C49, 60, 62, 63, 60, 2 },  // 2 planta
  { "VENUSAUR", 0, 0, R_EVO, 0x3C49, 80, 82, 83, 80, 2 },  // 3 planta
  { "CHARMANDER", 5, 16, R_COMUN, 0xEA87, 39, 52, 43, 65, 3 },  // 4 fuego
  { "CHARMELEON", 6, 36, R_EVO, 0xEA87, 58, 64, 58, 80, 3 },  // 5 fuego
  { "CHARIZARD", 0, 0, R_EVO, 0xEA87, 78, 84, 78, 100, 3 },  // 6 fuego
  { "SQUIRTLE", 8, 16, R_COMUN, 0x4C98, 44, 48, 65, 43, 1 },  // 7 agua
  { "WARTORTLE", 9, 36, R_EVO, 0x4C98, 59, 63, 80, 58, 1 },  // 8 agua
  { "BLASTOISE", 0, 0, R_EVO, 0x4C98, 79, 83, 100, 78, 1 },  // 9 agua
  { "CATERPIE", 11, 7, R_COMUN, 0x7CC4, 45, 30, 35, 45, 2 },  // 10 bicho
  { "METAPOD", 12, 10, R_EVO, 0x7CC4, 50, 20, 55, 30, 2 },  // 11 bicho
  { "BUTTERFREE", 0, 0, R_EVO, 0x7CC4, 60, 45, 50, 70, 2 },  // 12 bicho
  { "WEEDLE", 14, 7, R_COMUN, 0x7CC4, 40, 35, 30, 50, 2 },  // 13 bicho
  { "KAKUNA", 15, 10, R_EVO, 0x7CC4, 45, 25, 50, 35, 2 },  // 14 bicho
  { "BEEDRILL", 0, 0, R_EVO, 0x7CC4, 65, 90, 40, 75, 2 },  // 15 bicho
  { "PIDGEY", 17, 18, R_COMUN, 0x8C4D, 40, 45, 40, 56, 0 },  // 16 normal
  { "PIDGEOTTO", 18, 36, R_EVO, 0x8C4D, 63, 60, 55, 71, 0 },  // 17 normal
  { "PIDGEOT", 0, 0, R_EVO, 0x8C4D, 83, 80, 75, 101, 0 },  // 18 normal
  { "RATTATA", 20, 20, R_COMUN, 0x8C4D, 30, 56, 35, 72, 0 },  // 19 normal
  { "RATICATE", 0, 0, R_EVO, 0x8C4D, 55, 81, 60, 97, 0 },  // 20 normal
  { "SPEAROW", 22, 20, R_COMUN, 0x8C4D, 40, 60, 30, 70, 0 },  // 21 normal
  { "FEAROW", 0, 0, R_EVO, 0x8C4D, 65, 90, 65, 100, 0 },  // 22 normal
  { "EKANS", 24, 22, R_COMUN, 0x8A73, 35, 60, 44, 55, 0 },  // 23 veneno
  { "ARBOK", 0, 0, R_EVO, 0x8A73, 60, 95, 69, 80, 0 },  // 24 veneno
  { "PIKACHU", 26, 30, R_EVO, 0xBCA1, 35, 55, 40, 90, 0 },  // 25 electrico
  { "RAICHU", 0, 0, R_EVO, 0xBCA1, 60, 90, 55, 110, 0 },  // 26 electrico
  { "SANDSHREW", 28, 22, R_COMUN, 0xB447, 50, 75, 85, 40, 4 },  // 27 tierra
  { "SANDSLASH", 0, 0, R_EVO, 0xB447, 75, 100, 110, 65, 4 },  // 28 tierra
  { "NIDORAN H", 30, 16, R_COMUN, 0x8A73, 55, 47, 52, 41, 0 },  // 29 veneno
  { "NIDORINA", 31, 30, R_EVO, 0x8A73, 70, 62, 67, 56, 0 },  // 30 veneno
  { "NIDOQUEEN", 0, 0, R_EVO, 0x8A73, 90, 92, 87, 76, 0 },  // 31 veneno
  { "NIDORAN M", 33, 16, R_COMUN, 0x8A73, 46, 57, 40, 50, 0 },  // 32 veneno
  { "NIDORINO", 34, 30, R_EVO, 0x8A73, 61, 72, 57, 65, 0 },  // 33 veneno
  { "NIDOKING", 0, 0, R_EVO, 0x8A73, 81, 102, 77, 85, 0 },  // 34 veneno
  { "CLEFAIRY", 36, 30, R_EVO, 0x8C4D, 70, 45, 48, 35, 0 },  // 35 normal
  { "CLEFABLE", 0, 0, R_EVO, 0x8C4D, 95, 70, 73, 60, 0 },  // 36 normal
  { "VULPIX", 38, 30, R_COMUN, 0xEA87, 38, 41, 40, 65, 3 },  // 37 fuego
  { "NINETALES", 0, 0, R_EVO, 0xEA87, 73, 76, 75, 100, 3 },  // 38 fuego
  { "JIGGLYPUFF", 40, 30, R_EVO, 0x8C4D, 115, 45, 20, 20, 0 },  // 39 normal
  { "WIGGLYTUFF", 0, 0, R_EVO, 0x8C4D, 140, 70, 45, 45, 0 },  // 40 normal
  { "ZUBAT", 42, 22, R_COMUN, 0x8A73, 40, 45, 35, 55, 0 },  // 41 veneno
  { "GOLBAT", 169, 36, R_EVO, 0x8A73, 75, 80, 70, 90, 0 },  // 42 veneno
  { "ODDISH", 44, 21, R_COMUN, 0x3C49, 45, 50, 55, 30, 2 },  // 43 planta
  { "GLOOM", 45, 36, R_EVO, 0x3C49, 60, 65, 70, 40, 2 },  // 44 planta
  { "VILEPLUME", 0, 0, R_EVO, 0x3C49, 75, 80, 85, 50, 2 },  // 45 planta
  { "PARAS", 47, 24, R_COMUN, 0x7CC4, 35, 70, 55, 25, 2 },  // 46 bicho
  { "PARASECT", 0, 0, R_EVO, 0x7CC4, 60, 95, 80, 30, 2 },  // 47 bicho
  { "VENONAT", 49, 31, R_COMUN, 0x7CC4, 60, 55, 50, 45, 2 },  // 48 bicho
  { "VENOMOTH", 0, 0, R_EVO, 0x7CC4, 70, 65, 60, 90, 2 },  // 49 bicho
  { "DIGLETT", 51, 26, R_COMUN, 0xB447, 10, 55, 25, 95, 4 },  // 50 tierra
  { "DUGTRIO", 0, 0, R_EVO, 0xB447, 35, 100, 50, 120, 4 },  // 51 tierra
  { "MEOWTH", 53, 28, R_COMUN, 0x8C4D, 40, 45, 35, 90, 0 },  // 52 normal
  { "PERSIAN", 0, 0, R_EVO, 0x8C4D, 65, 70, 60, 115, 0 },  // 53 normal
  { "PSYDUCK", 55, 33, R_COMUN, 0x4C98, 50, 52, 48, 55, 1 },  // 54 agua
  { "GOLDUCK", 0, 0, R_EVO, 0x4C98, 80, 82, 78, 85, 1 },  // 55 agua
  { "MANKEY", 57, 28, R_COMUN, 0xA2A5, 40, 80, 35, 70, 0 },  // 56 lucha
  { "PRIMEAPE", 0, 0, R_EVO, 0xA2A5, 65, 105, 60, 95, 0 },  // 57 lucha
  { "GROWLITHE", 59, 30, R_RARO, 0xEA87, 55, 70, 45, 60, 3 },  // 58 fuego
  { "ARCANINE", 0, 0, R_EVO, 0xEA87, 90, 110, 80, 95, 3 },  // 59 fuego
  { "POLIWAG", 61, 25, R_COMUN, 0x4C98, 40, 50, 40, 90, 1 },  // 60 agua
  { "POLIWHIRL", 62, 36, R_EVO, 0x4C98, 65, 65, 65, 90, 1 },  // 61 agua
  { "POLIWRATH", 0, 0, R_EVO, 0x4C98, 90, 95, 95, 70, 1 },  // 62 agua
  { "ABRA", 64, 16, R_COMUN, 0xD28F, 25, 20, 15, 90, 0 },  // 63 psiquico
  { "KADABRA", 65, 40, R_EVO, 0xD28F, 40, 35, 30, 105, 0 },  // 64 psiquico
  { "ALAKAZAM", 0, 0, R_EVO, 0xD28F, 55, 50, 45, 120, 0 },  // 65 psiquico
  { "MACHOP", 67, 28, R_COMUN, 0xA2A5, 70, 80, 50, 35, 0 },  // 66 lucha
  { "MACHOKE", 68, 40, R_EVO, 0xA2A5, 80, 100, 70, 45, 0 },  // 67 lucha
  { "MACHAMP", 0, 0, R_EVO, 0xA2A5, 90, 130, 80, 55, 0 },  // 68 lucha
  { "BELLSPROUT", 70, 21, R_COMUN, 0x3C49, 50, 75, 35, 40, 2 },  // 69 planta
  { "WEEPINBELL", 71, 36, R_EVO, 0x3C49, 65, 90, 50, 55, 2 },  // 70 planta
  { "VICTREEBEL", 0, 0, R_EVO, 0x3C49, 80, 105, 65, 70, 2 },  // 71 planta
  { "TENTACOOL", 73, 30, R_COMUN, 0x4C98, 40, 40, 35, 70, 1 },  // 72 agua
  { "TENTACRUEL", 0, 0, R_EVO, 0x4C98, 80, 70, 65, 100, 1 },  // 73 agua
  { "GEODUDE", 75, 25, R_COMUN, 0x9407, 40, 80, 100, 20, 4 },  // 74 roca
  { "GRAVELER", 76, 40, R_EVO, 0x9407, 55, 95, 115, 35, 4 },  // 75 roca
  { "GOLEM", 0, 0, R_EVO, 0x9407, 80, 120, 130, 45, 4 },  // 76 roca
  { "PONYTA", 78, 40, R_RARO, 0xEA87, 50, 85, 55, 90, 3 },  // 77 fuego
  { "RAPIDASH", 0, 0, R_EVO, 0xEA87, 65, 100, 70, 105, 3 },  // 78 fuego
  { "SLOWPOKE", 80, 37, R_COMUN, 0x4C98, 90, 65, 65, 15, 1 },  // 79 agua
  { "SLOWBRO", 0, 0, R_EVO, 0x4C98, 95, 75, 110, 30, 1 },  // 80 agua
  { "MAGNEMITE", 82, 30, R_COMUN, 0xBCA1, 25, 35, 70, 45, 0 },  // 81 electrico
  { "MAGNETON", 0, 0, R_EVO, 0xBCA1, 50, 60, 95, 70, 0 },  // 82 electrico
  { "FARFETCHD", 0, 0, R_RARO, 0x8C4D, 52, 90, 55, 60, 0 },  // 83 normal
  { "DODUO", 85, 31, R_COMUN, 0x8C4D, 35, 85, 45, 75, 0 },  // 84 normal
  { "DODRIO", 0, 0, R_EVO, 0x8C4D, 60, 110, 70, 110, 0 },  // 85 normal
  { "SEEL", 87, 34, R_COMUN, 0x4C98, 65, 45, 55, 45, 1 },  // 86 agua
  { "DEWGONG", 0, 0, R_EVO, 0x4C98, 90, 70, 80, 70, 1 },  // 87 agua
  { "GRIMER", 89, 38, R_RARO, 0x8A73, 80, 80, 50, 25, 0 },  // 88 veneno
  { "MUK", 0, 0, R_EVO, 0x8A73, 105, 105, 75, 50, 0 },  // 89 veneno
  { "SHELLDER", 91, 30, R_COMUN, 0x4C98, 30, 65, 100, 40, 1 },  // 90 agua
  { "CLOYSTER", 0, 0, R_EVO, 0x4C98, 50, 95, 180, 70, 1 },  // 91 agua
  { "GASTLY", 93, 25, R_COMUN, 0x6AD3, 30, 35, 30, 80, 0 },  // 92 fantasma
  { "HAUNTER", 94, 40, R_EVO, 0x6AD3, 45, 50, 45, 95, 0 },  // 93 fantasma
  { "GENGAR", 0, 0, R_EVO, 0x6AD3, 60, 65, 60, 110, 0 },  // 94 fantasma
  { "ONIX", 208, 30, R_RARO, 0x9407, 35, 45, 160, 70, 4 },  // 95 roca
  { "DROWZEE", 97, 26, R_COMUN, 0xD28F, 60, 48, 45, 42, 0 },  // 96 psiquico
  { "HYPNO", 0, 0, R_EVO, 0xD28F, 85, 73, 70, 67, 0 },  // 97 psiquico
  { "KRABBY", 99, 28, R_COMUN, 0x4C98, 30, 105, 90, 50, 1 },  // 98 agua
  { "KINGLER", 0, 0, R_EVO, 0x4C98, 55, 130, 115, 75, 1 },  // 99 agua
  { "VOLTORB", 101, 30, R_COMUN, 0xBCA1, 40, 30, 50, 100, 0 },  // 100 electrico
  { "ELECTRODE", 0, 0, R_EVO, 0xBCA1, 60, 50, 70, 150, 0 },  // 101 electrico
  { "EXEGGCUTE", 103, 30, R_COMUN, 0x3C49, 60, 40, 80, 40, 2 },  // 102 planta
  { "EXEGGUTOR", 0, 0, R_EVO, 0x3C49, 95, 95, 85, 55, 2 },  // 103 planta
  { "CUBONE", 105, 28, R_COMUN, 0xB447, 50, 50, 95, 35, 4 },  // 104 tierra
  { "MAROWAK", 0, 0, R_EVO, 0xB447, 60, 80, 110, 45, 4 },  // 105 tierra
  { "HITMONLEE", 0, 0, R_EVO, 0xA2A5, 50, 120, 53, 87, 0 },  // 106 lucha
  { "HITMONCHAN", 0, 0, R_RARO, 0xA2A5, 50, 105, 79, 76, 0 },  // 107 lucha
  { "LICKITUNG", 0, 0, R_RARO, 0x8C4D, 90, 55, 75, 30, 0 },  // 108 normal
  { "KOFFING", 110, 35, R_COMUN, 0x8A73, 40, 65, 95, 35, 0 },  // 109 veneno
  { "WEEZING", 0, 0, R_EVO, 0x8A73, 65, 90, 120, 60, 0 },  // 110 veneno
  { "RHYHORN", 112, 42, R_RARO, 0xB447, 80, 85, 95, 25, 4 },  // 111 tierra
  { "RHYDON", 0, 0, R_EVO, 0xB447, 105, 130, 120, 40, 4 },  // 112 tierra
  { "CHANSEY", 242, 36, R_RARO, 0x8C4D, 250, 5, 5, 50, 0 },  // 113 normal
  { "TANGELA", 0, 0, R_RARO, 0x3C49, 65, 55, 115, 60, 2 },  // 114 planta
  { "KANGASKHAN", 0, 0, R_RARO, 0x8C4D, 105, 95, 80, 90, 0 },  // 115 normal
  { "HORSEA", 117, 32, R_COMUN, 0x4C98, 30, 40, 70, 60, 1 },  // 116 agua
  { "SEADRA", 230, 40, R_EVO, 0x4C98, 55, 65, 95, 85, 1 },  // 117 agua
  { "GOLDEEN", 119, 33, R_COMUN, 0x4C98, 45, 67, 60, 63, 1 },  // 118 agua
  { "SEAKING", 0, 0, R_EVO, 0x4C98, 80, 92, 65, 68, 1 },  // 119 agua
  { "STARYU", 121, 30, R_COMUN, 0x4C98, 30, 45, 55, 85, 1 },  // 120 agua
  { "STARMIE", 0, 0, R_EVO, 0x4C98, 60, 75, 85, 115, 1 },  // 121 agua
  { "MR. MIME", 0, 0, R_RARO, 0xD28F, 40, 45, 65, 90, 0 },  // 122 psiquico
  { "SCYTHER", 212, 30, R_RARO, 0x7CC4, 70, 110, 80, 105, 2 },  // 123 bicho
  { "JYNX", 0, 0, R_EVO, 0x4DB8, 65, 50, 35, 95, 5 },  // 124 hielo
  { "ELECTABUZZ", 0, 0, R_EVO, 0xBCA1, 65, 83, 57, 105, 0 },  // 125 electrico
  { "MAGMAR", 0, 0, R_EVO, 0xEA87, 65, 95, 57, 93, 3 },  // 126 fuego
  { "PINSIR", 0, 0, R_RARO, 0x7CC4, 65, 125, 100, 85, 2 },  // 127 bicho
  { "TAUROS", 0, 0, R_RARO, 0x8C4D, 75, 100, 95, 110, 0 },  // 128 normal
  { "MAGIKARP", 130, 20, R_COMUN, 0x4C98, 20, 10, 55, 80, 1 },  // 129 agua
  { "GYARADOS", 0, 0, R_EVO, 0x4C98, 95, 125, 79, 81, 1 },  // 130 agua
  { "LAPRAS", 0, 0, R_RARO, 0x4C98, 130, 85, 80, 60, 1 },  // 131 agua
  { "DITTO", 0, 0, R_RARO, 0x8C4D, 48, 48, 48, 48, 0 },  // 132 normal
  { "EEVEE", 134, 30, R_COMUN, 0x8C4D, 55, 55, 50, 55, 0 },  // 133 normal
  { "VAPOREON", 0, 0, R_EVO, 0x4C98, 130, 65, 60, 65, 1 },  // 134 agua
  { "JOLTEON", 0, 0, R_EVO, 0xBCA1, 65, 65, 60, 130, 0 },  // 135 electrico
  { "FLAREON", 0, 0, R_EVO, 0xEA87, 65, 130, 60, 65, 3 },  // 136 fuego
  { "PORYGON", 233, 30, R_RARO, 0x8C4D, 65, 60, 70, 40, 0 },  // 137 normal
  { "OMANYTE", 139, 40, R_RARO, 0x9407, 35, 40, 100, 35, 1 },  // 138 roca
  { "OMASTAR", 0, 0, R_EVO, 0x9407, 70, 60, 125, 55, 1 },  // 139 roca
  { "KABUTO", 141, 40, R_RARO, 0x9407, 30, 80, 90, 55, 1 },  // 140 roca
  { "KABUTOPS", 0, 0, R_EVO, 0x9407, 60, 115, 105, 80, 1 },  // 141 roca
  { "AERODACTYL", 0, 0, R_RARO, 0x9407, 80, 105, 65, 130, 4 },  // 142 roca
  { "SNORLAX", 0, 0, R_RARO, 0x8C4D, 160, 110, 65, 30, 0 },  // 143 normal
  { "ARTICUNO", 0, 0, R_LEGENDARIO, 0x4DB8, 90, 85, 100, 85, 5 },  // 144 hielo
  { "ZAPDOS", 0, 0, R_LEGENDARIO, 0xBCA1, 90, 90, 85, 100, 0 },  // 145 electrico
  { "MOLTRES", 0, 0, R_LEGENDARIO, 0xEA87, 90, 100, 90, 90, 3 },  // 146 fuego
  { "DRATINI", 148, 30, R_RARO, 0x5A98, 41, 64, 45, 50, 1 },  // 147 dragon
  { "DRAGONAIR", 149, 55, R_EVO, 0x5A98, 61, 84, 65, 70, 1 },  // 148 dragon
  { "DRAGONITE", 0, 0, R_EVO, 0x5A98, 91, 134, 95, 80, 1 },  // 149 dragon
  { "MEWTWO", 0, 0, R_LEGENDARIO, 0xD28F, 106, 110, 90, 130, 0 },  // 150 psiquico
  { "MEW", 0, 0, R_LEGENDARIO, 0xD28F, 100, 100, 100, 100, 0 },  // 151 psiquico
  { "CHIKORITA", 153, 16, R_COMUN, 0x3C49, 45, 49, 65, 45, 2 },  // 152 planta
  { "BAYLEEF", 154, 32, R_EVO, 0x3C49, 60, 62, 80, 60, 2 },  // 153 planta
  { "MEGANIUM", 0, 0, R_EVO, 0x3C49, 80, 82, 100, 80, 2 },  // 154 planta
  { "CYNDAQUIL", 156, 14, R_COMUN, 0xEA87, 39, 52, 43, 65, 3 },  // 155 fuego
  { "QUILAVA", 157, 36, R_EVO, 0xEA87, 58, 64, 58, 80, 3 },  // 156 fuego
  { "TYPHLOSION", 0, 0, R_EVO, 0xEA87, 78, 84, 78, 100, 3 },  // 157 fuego
  { "TOTODILE", 159, 18, R_COMUN, 0x4C98, 50, 65, 64, 43, 1 },  // 158 agua
  { "CROCONAW", 160, 30, R_EVO, 0x4C98, 65, 80, 80, 58, 1 },  // 159 agua
  { "FERALIGATR", 0, 0, R_EVO, 0x4C98, 85, 105, 100, 78, 1 },  // 160 agua
  { "SENTRET", 162, 15, R_COMUN, 0x8C4D, 35, 46, 34, 20, 0 },  // 161 normal
  { "FURRET", 0, 0, R_EVO, 0x8C4D, 85, 76, 64, 90, 0 },  // 162 normal
  { "HOOTHOOT", 164, 20, R_COMUN, 0x8C4D, 60, 30, 30, 50, 0 },  // 163 normal
  { "NOCTOWL", 0, 0, R_EVO, 0x8C4D, 100, 50, 50, 70, 0 },  // 164 normal
  { "LEDYBA", 166, 18, R_COMUN, 0x7CC4, 40, 20, 30, 55, 2 },  // 165 bicho
  { "LEDIAN", 0, 0, R_EVO, 0x7CC4, 55, 35, 50, 85, 2 },  // 166 bicho
  { "SPINARAK", 168, 22, R_COMUN, 0x7CC4, 40, 60, 40, 30, 2 },  // 167 bicho
  { "ARIADOS", 0, 0, R_EVO, 0x7CC4, 70, 90, 70, 40, 2 },  // 168 bicho
  { "CROBAT", 0, 0, R_EVO, 0x8A73, 85, 90, 80, 130, 0 },  // 169 veneno
  { "CHINCHOU", 171, 27, R_COMUN, 0x4C98, 75, 38, 38, 67, 1 },  // 170 agua
  { "LANTURN", 0, 0, R_EVO, 0x4C98, 125, 58, 58, 67, 1 },  // 171 agua
  { "PICHU", 25, 12, R_COMUN, 0xBCA1, 20, 40, 15, 60, 0 },  // 172 electrico
  { "CLEFFA", 35, 12, R_COMUN, 0xD28F, 50, 25, 28, 15, 0 },  // 173 psiquico
  { "IGGLYBUFF", 39, 12, R_COMUN, 0x8C4D, 90, 30, 15, 15, 0 },  // 174 normal
  { "TOGEPI", 176, 12, R_COMUN, 0xD28F, 35, 20, 65, 20, 0 },  // 175 psiquico
  { "TOGETIC", 0, 0, R_EVO, 0xD28F, 55, 40, 85, 40, 0 },  // 176 psiquico
  { "NATU", 178, 25, R_COMUN, 0xD28F, 40, 50, 45, 70, 0 },  // 177 psiquico
  { "XATU", 0, 0, R_EVO, 0xD28F, 65, 75, 70, 95, 0 },  // 178 psiquico
  { "MAREEP", 180, 15, R_COMUN, 0xBCA1, 55, 40, 40, 35, 0 },  // 179 electrico
  { "FLAAFFY", 181, 30, R_EVO, 0xBCA1, 70, 55, 55, 45, 0 },  // 180 electrico
  { "AMPHAROS", 0, 0, R_EVO, 0xBCA1, 90, 75, 85, 55, 0 },  // 181 electrico
  { "BELLOSSOM", 0, 0, R_RARO, 0x3C49, 75, 80, 95, 50, 2 },  // 182 planta
  { "MARILL", 184, 18, R_EVO, 0x4C98, 70, 20, 50, 40, 1 },  // 183 agua
  { "AZUMARILL", 0, 0, R_EVO, 0x4C98, 100, 50, 80, 50, 1 },  // 184 agua
  { "SUDOWOODO", 0, 0, R_RARO, 0x9407, 70, 100, 115, 30, 4 },  // 185 roca
  { "POLITOED", 0, 0, R_RARO, 0x4C98, 90, 75, 75, 70, 1 },  // 186 agua
  { "HOPPIP", 188, 18, R_COMUN, 0x3C49, 35, 35, 40, 50, 2 },  // 187 planta
  { "SKIPLOOM", 189, 27, R_EVO, 0x3C49, 55, 45, 50, 80, 2 },  // 188 planta
  { "JUMPLUFF", 0, 0, R_EVO, 0x3C49, 75, 55, 70, 110, 2 },  // 189 planta
  { "AIPOM", 0, 0, R_COMUN, 0x8C4D, 55, 70, 55, 85, 0 },  // 190 normal
  { "SUNKERN", 192, 30, R_COMUN, 0x3C49, 30, 30, 30, 30, 2 },  // 191 planta
  { "SUNFLORA", 0, 0, R_EVO, 0x3C49, 75, 75, 55, 30, 2 },  // 192 planta
  { "YANMA", 0, 0, R_COMUN, 0x7CC4, 65, 65, 45, 95, 2 },  // 193 bicho
  { "WOOPER", 195, 20, R_COMUN, 0x4C98, 55, 45, 45, 15, 1 },  // 194 agua
  { "QUAGSIRE", 0, 0, R_EVO, 0x4C98, 95, 85, 85, 35, 1 },  // 195 agua
  { "ESPEON", 0, 0, R_RARO, 0xD28F, 65, 65, 60, 110, 0 },  // 196 psiquico
  { "UMBREON", 0, 0, R_RARO, 0x5A48, 95, 65, 110, 65, 0 },  // 197 siniestro
  { "MURKROW", 0, 0, R_COMUN, 0x5A48, 60, 85, 42, 91, 0 },  // 198 siniestro
  { "SLOWKING", 0, 0, R_RARO, 0x4C98, 95, 75, 80, 30, 1 },  // 199 agua
  { "MISDREAVUS", 0, 0, R_COMUN, 0x6AD3, 60, 60, 60, 85, 0 },  // 200 fantasma
  { "UNOWN", 0, 0, R_RARO, 0xD28F, 48, 72, 48, 48, 0 },  // 201 psiquico
  { "WOBBUFFET", 0, 0, R_EVO, 0xD28F, 190, 33, 58, 33, 0 },  // 202 psiquico
  { "GIRAFARIG", 0, 0, R_COMUN, 0x8C4D, 70, 80, 65, 85, 0 },  // 203 normal
  { "PINECO", 205, 31, R_COMUN, 0x7CC4, 50, 65, 90, 15, 2 },  // 204 bicho
  { "FORRETRESS", 0, 0, R_EVO, 0x7CC4, 75, 90, 140, 40, 2 },  // 205 bicho
  { "DUNSPARCE", 0, 0, R_COMUN, 0x8C4D, 100, 70, 70, 45, 0 },  // 206 normal
  { "GLIGAR", 0, 0, R_COMUN, 0xB447, 65, 75, 105, 85, 4 },  // 207 tierra
  { "STEELIX", 0, 0, R_EVO, 0x8CB5, 75, 85, 200, 30, 4 },  // 208 acero
  { "SNUBBULL", 210, 23, R_COMUN, 0xD28F, 60, 80, 50, 30, 0 },  // 209 psiquico
  { "GRANBULL", 0, 0, R_EVO, 0xD28F, 90, 120, 75, 45, 0 },  // 210 psiquico
  { "QWILFISH", 0, 0, R_COMUN, 0x4C98, 65, 95, 85, 85, 1 },  // 211 agua
  { "SCIZOR", 0, 0, R_EVO, 0x7CC4, 70, 130, 100, 65, 2 },  // 212 bicho
  { "SHUCKLE", 0, 0, R_RARO, 0x7CC4, 20, 10, 230, 5, 2 },  // 213 bicho
  { "HERACROSS", 0, 0, R_RARO, 0x7CC4, 80, 125, 75, 85, 2 },  // 214 bicho
  { "SNEASEL", 0, 0, R_COMUN, 0x5A48, 55, 95, 55, 115, 0 },  // 215 siniestro
  { "TEDDIURSA", 217, 30, R_COMUN, 0x8C4D, 60, 80, 50, 40, 0 },  // 216 normal
  { "URSARING", 0, 0, R_EVO, 0x8C4D, 90, 130, 75, 55, 0 },  // 217 normal
  { "SLUGMA", 219, 38, R_COMUN, 0xEA87, 40, 40, 40, 20, 3 },  // 218 fuego
  { "MAGCARGO", 0, 0, R_EVO, 0xEA87, 60, 50, 120, 30, 3 },  // 219 fuego
  { "SWINUB", 221, 33, R_COMUN, 0x4DB8, 50, 50, 40, 50, 5 },  // 220 hielo
  { "PILOSWINE", 0, 0, R_EVO, 0x4DB8, 100, 100, 80, 50, 5 },  // 221 hielo
  { "CORSOLA", 0, 0, R_COMUN, 0x4C98, 65, 55, 95, 35, 1 },  // 222 agua
  { "REMORAID", 224, 25, R_COMUN, 0x4C98, 35, 65, 35, 65, 1 },  // 223 agua
  { "OCTILLERY", 0, 0, R_EVO, 0x4C98, 75, 105, 75, 45, 1 },  // 224 agua
  { "DELIBIRD", 0, 0, R_RARO, 0x4DB8, 45, 55, 45, 75, 5 },  // 225 hielo
  { "MANTINE", 0, 0, R_RARO, 0x4C98, 85, 40, 70, 70, 1 },  // 226 agua
  { "SKARMORY", 0, 0, R_RARO, 0x8CB5, 65, 80, 140, 70, 4 },  // 227 acero
  { "HOUNDOUR", 229, 24, R_COMUN, 0x5A48, 45, 60, 30, 65, 0 },  // 228 siniestro
  { "HOUNDOOM", 0, 0, R_EVO, 0x5A48, 75, 90, 50, 95, 0 },  // 229 siniestro
  { "KINGDRA", 0, 0, R_EVO, 0x4C98, 75, 95, 95, 85, 1 },  // 230 agua
  { "PHANPY", 232, 25, R_COMUN, 0xB447, 90, 60, 60, 40, 4 },  // 231 tierra
  { "DONPHAN", 0, 0, R_EVO, 0xB447, 90, 120, 120, 50, 4 },  // 232 tierra
  { "PORYGON2", 0, 0, R_EVO, 0x8C4D, 85, 80, 90, 60, 0 },  // 233 normal
  { "STANTLER", 0, 0, R_COMUN, 0x8C4D, 73, 95, 62, 85, 0 },  // 234 normal
  { "SMEARGLE", 0, 0, R_RARO, 0x8C4D, 55, 20, 35, 75, 0 },  // 235 normal
  { "TYROGUE", 106, 20, R_COMUN, 0xA2A5, 35, 35, 35, 35, 0 },  // 236 lucha
  { "HITMONTOP", 0, 0, R_COMUN, 0xA2A5, 50, 95, 95, 70, 0 },  // 237 lucha
  { "SMOOCHUM", 124, 30, R_COMUN, 0x4DB8, 45, 30, 15, 65, 5 },  // 238 hielo
  { "ELEKID", 125, 30, R_COMUN, 0xBCA1, 45, 63, 37, 95, 0 },  // 239 electrico
  { "MAGBY", 126, 30, R_COMUN, 0xEA87, 45, 75, 37, 83, 3 },  // 240 fuego
  { "MILTANK", 0, 0, R_RARO, 0x8C4D, 95, 80, 105, 100, 0 },  // 241 normal
  { "BLISSEY", 0, 0, R_EVO, 0x8C4D, 255, 10, 10, 55, 0 },  // 242 normal
  { "RAIKOU", 0, 0, R_LEGENDARIO, 0xBCA1, 90, 85, 75, 115, 0 },  // 243 electrico
  { "ENTEI", 0, 0, R_LEGENDARIO, 0xEA87, 115, 115, 85, 100, 3 },  // 244 fuego
  { "SUICUNE", 0, 0, R_LEGENDARIO, 0x4C98, 100, 75, 115, 85, 1 },  // 245 agua
  { "LARVITAR", 247, 30, R_RARO, 0x9407, 50, 64, 50, 41, 4 },  // 246 roca
  { "PUPITAR", 248, 55, R_EVO, 0x9407, 70, 84, 70, 51, 4 },  // 247 roca
  { "TYRANITAR", 0, 0, R_EVO, 0x9407, 100, 134, 110, 61, 4 },  // 248 roca
  { "LUGIA", 0, 0, R_LEGENDARIO, 0xD28F, 106, 90, 130, 110, 0 },  // 249 psiquico
  { "HO-OH", 0, 0, R_LEGENDARIO, 0xEA87, 106, 130, 90, 90, 3 },  // 250 fuego
  { "CELEBI", 0, 0, R_LEGENDARIO, 0xD28F, 100, 100, 100, 100, 0 },  // 251 psiquico
  { "TREECKO", 253, 16, R_COMUN, 0x3C49, 40, 45, 35, 70, 2 },  // 252 planta
  { "GROVYLE", 254, 36, R_EVO, 0x3C49, 50, 65, 45, 95, 2 },  // 253 planta
  { "SCEPTILE", 0, 0, R_EVO, 0x3C49, 70, 85, 65, 120, 2 },  // 254 planta
  { "TORCHIC", 256, 16, R_COMUN, 0xEA87, 45, 60, 40, 45, 3 },  // 255 fuego
  { "COMBUSKEN", 257, 36, R_EVO, 0xEA87, 60, 85, 60, 55, 3 },  // 256 fuego
  { "BLAZIKEN", 0, 0, R_EVO, 0xEA87, 80, 120, 70, 80, 3 },  // 257 fuego
  { "MUDKIP", 259, 16, R_COMUN, 0x4C98, 50, 70, 50, 40, 1 },  // 258 agua
  { "MARSHTOMP", 260, 36, R_EVO, 0x4C98, 70, 85, 70, 50, 1 },  // 259 agua
  { "SWAMPERT", 0, 0, R_EVO, 0x4C98, 100, 110, 90, 60, 1 },  // 260 agua
  { "POOCHYENA", 262, 18, R_COMUN, 0x5A48, 35, 55, 35, 35, 0 },  // 261 siniestro
  { "MIGHTYENA", 0, 0, R_EVO, 0x5A48, 70, 90, 70, 70, 0 },  // 262 siniestro
  { "ZIGZAGOON", 264, 20, R_COMUN, 0x8C4D, 38, 30, 41, 60, 0 },  // 263 normal
  { "LINOONE", 0, 0, R_EVO, 0x8C4D, 78, 70, 61, 100, 0 },  // 264 normal
  { "WURMPLE", 266, 7, R_COMUN, 0x7CC4, 45, 45, 35, 20, 2 },  // 265 bicho
  { "SILCOON", 267, 10, R_EVO, 0x7CC4, 50, 35, 55, 15, 2 },  // 266 bicho
  { "BEAUTIFLY", 0, 0, R_EVO, 0x7CC4, 60, 70, 50, 65, 2 },  // 267 bicho
  { "CASCOON", 269, 10, R_COMUN, 0x7CC4, 50, 35, 55, 15, 2 },  // 268 bicho
  { "DUSTOX", 0, 0, R_EVO, 0x7CC4, 60, 50, 70, 65, 2 },  // 269 bicho
  { "LOTAD", 271, 14, R_COMUN, 0x4C98, 40, 30, 30, 30, 1 },  // 270 agua
  { "LOMBRE", 272, 30, R_EVO, 0x4C98, 60, 50, 50, 50, 1 },  // 271 agua
  { "LUDICOLO", 0, 0, R_EVO, 0x4C98, 80, 70, 70, 70, 1 },  // 272 agua
  { "SEEDOT", 274, 14, R_COMUN, 0x3C49, 40, 40, 50, 30, 2 },  // 273 planta
  { "NUZLEAF", 275, 30, R_EVO, 0x3C49, 70, 70, 40, 60, 2 },  // 274 planta
  { "SHIFTRY", 0, 0, R_EVO, 0x3C49, 90, 100, 60, 80, 2 },  // 275 planta
  { "TAILLOW", 277, 22, R_COMUN, 0x8C4D, 40, 55, 30, 85, 0 },  // 276 normal
  { "SWELLOW", 0, 0, R_EVO, 0x8C4D, 60, 85, 60, 125, 0 },  // 277 normal
  { "WINGULL", 279, 25, R_COMUN, 0x4C98, 40, 30, 30, 85, 1 },  // 278 agua
  { "PELIPPER", 0, 0, R_EVO, 0x4C98, 60, 50, 100, 65, 1 },  // 279 agua
  { "RALTS", 281, 20, R_COMUN, 0xD28F, 28, 25, 25, 40, 0 },  // 280 psiquico
  { "KIRLIA", 282, 30, R_EVO, 0xD28F, 38, 35, 35, 50, 0 },  // 281 psiquico
  { "GARDEVOIR", 0, 0, R_EVO, 0xD28F, 68, 65, 65, 80, 0 },  // 282 psiquico
  { "SURSKIT", 284, 22, R_COMUN, 0x7CC4, 40, 30, 32, 65, 2 },  // 283 bicho
  { "MASQUERAIN", 0, 0, R_EVO, 0x7CC4, 70, 60, 62, 80, 2 },  // 284 bicho
  { "SHROOMISH", 286, 23, R_COMUN, 0x3C49, 60, 40, 60, 35, 2 },  // 285 planta
  { "BRELOOM", 0, 0, R_EVO, 0x3C49, 60, 130, 80, 70, 2 },  // 286 planta
  { "SLAKOTH", 288, 18, R_COMUN, 0x8C4D, 60, 60, 60, 30, 0 },  // 287 normal
  { "VIGOROTH", 289, 36, R_EVO, 0x8C4D, 80, 80, 80, 90, 0 },  // 288 normal
  { "SLAKING", 0, 0, R_EVO, 0x8C4D, 150, 160, 100, 100, 0 },  // 289 normal
  { "NINCADA", 291, 20, R_COMUN, 0x7CC4, 31, 45, 90, 40, 2 },  // 290 bicho
  { "NINJASK", 0, 0, R_EVO, 0x7CC4, 61, 90, 45, 160, 2 },  // 291 bicho
  { "SHEDINJA", 0, 0, R_COMUN, 0x7CC4, 1, 90, 45, 40, 2 },  // 292 bicho
  { "WHISMUR", 294, 20, R_COMUN, 0x8C4D, 64, 51, 23, 28, 0 },  // 293 normal
  { "LOUDRED", 295, 40, R_EVO, 0x8C4D, 84, 71, 43, 48, 0 },  // 294 normal
  { "EXPLOUD", 0, 0, R_EVO, 0x8C4D, 104, 91, 63, 68, 0 },  // 295 normal
  { "MAKUHITA", 297, 24, R_COMUN, 0xA2A5, 72, 60, 30, 25, 0 },  // 296 lucha
  { "HARIYAMA", 0, 0, R_EVO, 0xA2A5, 144, 120, 60, 50, 0 },  // 297 lucha
  { "AZURILL", 183, 12, R_COMUN, 0x8C4D, 50, 20, 40, 20, 0 },  // 298 normal
  { "NOSEPASS", 0, 0, R_COMUN, 0x9407, 30, 45, 135, 30, 4 },  // 299 roca
  { "SKITTY", 301, 30, R_COMUN, 0x8C4D, 50, 45, 45, 50, 0 },  // 300 normal
  { "DELCATTY", 0, 0, R_EVO, 0x8C4D, 70, 65, 65, 90, 0 },  // 301 normal
  { "SABLEYE", 0, 0, R_RARO, 0x5A48, 50, 75, 75, 50, 0 },  // 302 siniestro
  { "MAWILE", 0, 0, R_RARO, 0x8CB5, 50, 85, 85, 50, 4 },  // 303 acero
  { "ARON", 305, 32, R_COMUN, 0x8CB5, 50, 70, 100, 30, 4 },  // 304 acero
  { "LAIRON", 306, 42, R_EVO, 0x8CB5, 60, 90, 140, 40, 4 },  // 305 acero
  { "AGGRON", 0, 0, R_EVO, 0x8CB5, 70, 110, 180, 50, 4 },  // 306 acero
  { "MEDITITE", 308, 37, R_COMUN, 0xA2A5, 30, 40, 55, 60, 0 },  // 307 lucha
  { "MEDICHAM", 0, 0, R_EVO, 0xA2A5, 60, 60, 75, 80, 0 },  // 308 lucha
  { "ELECTRIKE", 310, 26, R_COMUN, 0xBCA1, 40, 45, 40, 65, 0 },  // 309 electrico
  { "MANECTRIC", 0, 0, R_EVO, 0xBCA1, 70, 75, 60, 105, 0 },  // 310 electrico
  { "PLUSLE", 0, 0, R_RARO, 0xBCA1, 60, 50, 40, 95, 0 },  // 311 electrico
  { "MINUN", 0, 0, R_RARO, 0xBCA1, 60, 40, 50, 95, 0 },  // 312 electrico
  { "VOLBEAT", 0, 0, R_RARO, 0x7CC4, 65, 73, 75, 85, 2 },  // 313 bicho
  { "ILLUMISE", 0, 0, R_RARO, 0x7CC4, 65, 47, 75, 85, 2 },  // 314 bicho
  { "ROSELIA", 0, 0, R_COMUN, 0x3C49, 50, 60, 45, 65, 2 },  // 315 planta
  { "GULPIN", 317, 26, R_COMUN, 0x8A73, 70, 43, 53, 40, 0 },  // 316 veneno
  { "SWALOT", 0, 0, R_EVO, 0x8A73, 100, 73, 83, 55, 0 },  // 317 veneno
  { "CARVANHA", 319, 30, R_COMUN, 0x4C98, 45, 90, 20, 65, 1 },  // 318 agua
  { "SHARPEDO", 0, 0, R_EVO, 0x4C98, 70, 120, 40, 95, 1 },  // 319 agua
  { "WAILMER", 321, 40, R_COMUN, 0x4C98, 130, 70, 35, 60, 1 },  // 320 agua
  { "WAILORD", 0, 0, R_EVO, 0x4C98, 170, 90, 45, 60, 1 },  // 321 agua
  { "NUMEL", 323, 33, R_COMUN, 0xEA87, 60, 60, 40, 35, 3 },  // 322 fuego
  { "CAMERUPT", 0, 0, R_EVO, 0xEA87, 70, 100, 70, 40, 3 },  // 323 fuego
  { "TORKOAL", 0, 0, R_RARO, 0xEA87, 70, 85, 140, 20, 3 },  // 324 fuego
  { "SPOINK", 326, 32, R_COMUN, 0xD28F, 60, 25, 35, 60, 0 },  // 325 psiquico
  { "GRUMPIG", 0, 0, R_EVO, 0xD28F, 80, 45, 65, 80, 0 },  // 326 psiquico
  { "SPINDA", 0, 0, R_RARO, 0x8C4D, 60, 60, 60, 60, 0 },  // 327 normal
  { "TRAPINCH", 329, 35, R_COMUN, 0xB447, 45, 100, 45, 10, 4 },  // 328 tierra
  { "VIBRAVA", 330, 45, R_EVO, 0xB447, 50, 70, 50, 70, 4 },  // 329 tierra
  { "FLYGON", 0, 0, R_EVO, 0xB447, 80, 100, 80, 100, 4 },  // 330 tierra
  { "CACNEA", 332, 32, R_COMUN, 0x3C49, 50, 85, 40, 35, 2 },  // 331 planta
  { "CACTURNE", 0, 0, R_EVO, 0x3C49, 70, 115, 60, 55, 2 },  // 332 planta
  { "SWABLU", 334, 35, R_COMUN, 0x8C4D, 45, 40, 60, 50, 0 },  // 333 normal
  { "ALTARIA", 0, 0, R_EVO, 0x5A98, 75, 70, 90, 80, 1 },  // 334 dragon
  { "ZANGOOSE", 0, 0, R_RARO, 0x8C4D, 73, 115, 60, 90, 0 },  // 335 normal
  { "SEVIPER", 0, 0, R_RARO, 0x8A73, 73, 100, 60, 65, 0 },  // 336 veneno
  { "LUNATONE", 0, 0, R_RARO, 0x9407, 90, 55, 65, 70, 4 },  // 337 roca
  { "SOLROCK", 0, 0, R_RARO, 0x9407, 90, 95, 85, 70, 4 },  // 338 roca
  { "BARBOACH", 340, 30, R_COMUN, 0x4C98, 50, 48, 43, 60, 1 },  // 339 agua
  { "WHISCASH", 0, 0, R_EVO, 0x4C98, 110, 78, 73, 60, 1 },  // 340 agua
  { "CORPHISH", 342, 30, R_COMUN, 0x4C98, 43, 80, 65, 35, 1 },  // 341 agua
  { "CRAWDAUNT", 0, 0, R_EVO, 0x4C98, 63, 120, 85, 55, 1 },  // 342 agua
  { "BALTOY", 344, 36, R_COMUN, 0xB447, 40, 40, 55, 55, 4 },  // 343 tierra
  { "CLAYDOL", 0, 0, R_EVO, 0xB447, 60, 70, 105, 75, 4 },  // 344 tierra
  { "LILEEP", 346, 40, R_RARO, 0x9407, 66, 41, 77, 23, 4 },  // 345 roca
  { "CRADILY", 0, 0, R_EVO, 0x9407, 86, 81, 97, 43, 4 },  // 346 roca
  { "ANORITH", 348, 40, R_RARO, 0x9407, 45, 95, 50, 75, 4 },  // 347 roca
  { "ARMALDO", 0, 0, R_EVO, 0x9407, 75, 125, 100, 45, 4 },  // 348 roca
  { "FEEBAS", 350, 35, R_RARO, 0x4C98, 20, 15, 20, 80, 1 },  // 349 agua
  { "MILOTIC", 0, 0, R_EVO, 0x4C98, 95, 60, 79, 81, 1 },  // 350 agua
  { "CASTFORM", 0, 0, R_RARO, 0x8C4D, 70, 70, 70, 70, 0 },  // 351 normal
  { "KECLEON", 0, 0, R_RARO, 0x8C4D, 60, 90, 70, 40, 0 },  // 352 normal
  { "SHUPPET", 354, 37, R_COMUN, 0x6AD3, 44, 75, 35, 45, 0 },  // 353 fantasma
  { "BANETTE", 0, 0, R_EVO, 0x6AD3, 64, 115, 65, 65, 0 },  // 354 fantasma
  { "DUSKULL", 356, 37, R_COMUN, 0x6AD3, 20, 40, 90, 25, 0 },  // 355 fantasma
  { "DUSCLOPS", 0, 0, R_EVO, 0x6AD3, 40, 70, 130, 25, 0 },  // 356 fantasma
  { "TROPIUS", 0, 0, R_RARO, 0x3C49, 99, 68, 83, 51, 2 },  // 357 planta
  { "CHIMECHO", 0, 0, R_RARO, 0xD28F, 75, 50, 80, 65, 0 },  // 358 psiquico
  { "ABSOL", 0, 0, R_RARO, 0x5A48, 65, 130, 60, 75, 0 },  // 359 siniestro
  { "WYNAUT", 202, 15, R_COMUN, 0xD28F, 95, 23, 48, 23, 0 },  // 360 psiquico
  { "SNORUNT", 362, 42, R_COMUN, 0x4DB8, 50, 50, 50, 50, 5 },  // 361 hielo
  { "GLALIE", 0, 0, R_EVO, 0x4DB8, 80, 80, 80, 80, 5 },  // 362 hielo
  { "SPHEAL", 364, 32, R_COMUN, 0x4DB8, 70, 40, 50, 25, 5 },  // 363 hielo
  { "SEALEO", 365, 44, R_EVO, 0x4DB8, 90, 60, 70, 45, 5 },  // 364 hielo
  { "WALREIN", 0, 0, R_EVO, 0x4DB8, 110, 80, 90, 65, 5 },  // 365 hielo
  { "CLAMPERL", 367, 40, R_COMUN, 0x4C98, 35, 64, 85, 32, 1 },  // 366 agua
  { "HUNTAIL", 0, 0, R_EVO, 0x4C98, 55, 104, 105, 52, 1 },  // 367 agua
  { "GOREBYSS", 0, 0, R_COMUN, 0x4C98, 55, 84, 105, 52, 1 },  // 368 agua
  { "RELICANTH", 0, 0, R_RARO, 0x4C98, 100, 90, 130, 55, 1 },  // 369 agua
  { "LUVDISC", 0, 0, R_RARO, 0x4C98, 43, 30, 55, 97, 1 },  // 370 agua
  { "BAGON", 372, 30, R_RARO, 0x5A98, 45, 75, 60, 50, 1 },  // 371 dragon
  { "SHELGON", 373, 50, R_EVO, 0x5A98, 65, 95, 100, 50, 1 },  // 372 dragon
  { "SALAMENCE", 0, 0, R_EVO, 0x5A98, 95, 135, 80, 100, 1 },  // 373 dragon
  { "BELDUM", 375, 20, R_RARO, 0x8CB5, 40, 55, 80, 30, 4 },  // 374 acero
  { "METANG", 376, 45, R_EVO, 0x8CB5, 60, 75, 100, 50, 4 },  // 375 acero
  { "METAGROSS", 0, 0, R_EVO, 0x8CB5, 80, 135, 130, 70, 4 },  // 376 acero
  { "REGIROCK", 0, 0, R_LEGENDARIO, 0x9407, 80, 100, 200, 50, 4 },  // 377 roca
  { "REGICE", 0, 0, R_LEGENDARIO, 0x4DB8, 80, 50, 100, 50, 5 },  // 378 hielo
  { "REGISTEEL", 0, 0, R_LEGENDARIO, 0x8CB5, 80, 75, 150, 50, 4 },  // 379 acero
  { "LATIAS", 0, 0, R_LEGENDARIO, 0x5A98, 80, 80, 90, 110, 1 },  // 380 dragon
  { "LATIOS", 0, 0, R_LEGENDARIO, 0x5A98, 80, 90, 80, 110, 1 },  // 381 dragon
  { "KYOGRE", 0, 0, R_LEGENDARIO, 0x4C98, 100, 100, 90, 90, 1 },  // 382 agua
  { "GROUDON", 0, 0, R_LEGENDARIO, 0xB447, 100, 150, 140, 90, 4 },  // 383 tierra
  { "RAYQUAZA", 0, 0, R_LEGENDARIO, 0x5A98, 105, 150, 90, 95, 1 },  // 384 dragon
  { "JIRACHI", 0, 0, R_LEGENDARIO, 0x8CB5, 100, 100, 100, 100, 4 },  // 385 acero
  { "DEOXYS", 0, 0, R_LEGENDARIO, 0xD28F, 50, 150, 50, 150, 0 },  // 386 psiquico
};

// especies con datos y sprite, en orden de Pokedex (la galeria y el selector las recorren)
#define GALLERY_N 386
static const uint16_t GALLERY_DEX[GALLERY_N] = {
  1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12,
  13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24,
  25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36,
  37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48,
  49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60,
  61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72,
  73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84,
  85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96,
  97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108,
  109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120,
  121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132,
  133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144,
  145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156,
  157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168,
  169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180,
  181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192,
  193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204,
  205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216,
  217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228,
  229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240,
  241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252,
  253, 254, 255, 256, 257, 258, 259, 260, 261, 262, 263, 264,
  265, 266, 267, 268, 269, 270, 271, 272, 273, 274, 275, 276,
  277, 278, 279, 280, 281, 282, 283, 284, 285, 286, 287, 288,
  289, 290, 291, 292, 293, 294, 295, 296, 297, 298, 299, 300,
  301, 302, 303, 304, 305, 306, 307, 308, 309, 310, 311, 312,
  313, 314, 315, 316, 317, 318, 319, 320, 321, 322, 323, 324,
  325, 326, 327, 328, 329, 330, 331, 332, 333, 334, 335, 336,
  337, 338, 339, 340, 341, 342, 343, 344, 345, 346, 347, 348,
  349, 350, 351, 352, 353, 354, 355, 356, 357, 358, 359, 360,
  361, 362, 363, 364, 365, 366, 367, 368, 369, 370, 371, 372,
  373, 374, 375, 376, 377, 378, 379, 380, 381, 382, 383, 384,
  385, 386,
};

// English only build: the species name is the table name.
static inline const char *dexName(int16_t dex) {
  if (dex < 1 || dex > DEX_COUNT) return DEX_TBL[0].name;
  return DEX_TBL[dex].name;
}

// el primer huevo de la partida: iniciales clasicos
static const int16_t CLASSIC_DEX[] = { 1, 4, 7, 133 };
#define NUM_CLASSIC_DEX 4
