#!/usr/bin/env python3
"""Genera dex.h (tabla de la Pokedex para el firmware) desde dex_data.py.

  python3 tools/gen_dex.py
"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from dex_data import DEX, TYPE_ACCENTS, CLASSIC, RARE, LEGENDARY
from dex_stats import BASE_STATS
from dex_data_ext import DEX_EXT, RARE_EXT, LEGENDARY_EXT, STATS_EXT, GEN1_PATCH


def rgb565(hexcol):
    r, g, b = int(hexcol[1:3], 16), int(hexcol[3:5], 16), int(hexcol[5:7], 16)
    return (r >> 3) << 11 | (g >> 2) << 5 | (b >> 3)


# bioma de fondo por tipo (la luz la pone la hora real del RTC)
# 0 PRADERA, 1 PLAYA, 2 BOSQUE, 3 VOLCAN, 4 MONTANA, 5 NIEVE
TYPE_BIOME = {
    'agua': 1, 'planta': 2, 'bicho': 2, 'fuego': 3,
    'roca': 4, 'tierra': 4, 'dragon': 1, 'hielo': 5,  # los dragones gen1 (Dratini) viven en el agua
    'normal': 0, 'electrico': 0, 'lucha': 0, 'veneno': 0,
    'psiquico': 0, 'fantasma': 0, 'siniestro': 0, 'acero': 4,
}

# excepciones por dex# (el tipo no basta): fosiles marinos roca/agua -> playa
BIOME_OVERRIDE = {138: 1, 139: 1, 140: 1, 141: 1}  # Omanyte, Omastar, Kabuto, Kabutops


def main():
    out = []
    out.append("#pragma once\n#include <stdint.h>\n\n")
    out.append("// GENERADO por tools/gen_dex.py desde tools/dex_data.py - no editar\n\n")
    out.append("#define DEX_COUNT 386  // numeros reales de la Pokedex nacional \n")
    out.append("#define DEX_EEVEE 133  // rama al azar: 134/135/136\n\n")
    out.append(
        "// rareza: 0 = solo por evolucion, 1 = comun, 2 = raro, 3 = legendario\n"
        "enum : uint8_t { R_EVO = 0, R_COMUN, R_RARO, R_LEGENDARIO };\n\n"
        "struct DexEntry {\n"
        "  const char *name;\n"
        "  uint16_t evolvesTo;   // numero de dex, 0 = forma final\n"
        "  uint8_t evolveLevel;\n"
        "  uint8_t rarity;       // sale de huevo si > 0\n"
        "  uint16_t accent;      // color RGB565 del tipo para la UI\n"
        "  uint8_t bHp, bAtk, bDef, bSpe;  // base stats (PokeAPI)\n"
        "  uint8_t biome;        // 0 pradera 1 playa 2 bosque 3 volcan 4 montana 5 nieve\n"
        "};\n\n")
    # gen 1 lines that gen 2 extends (only where the gen 1 table has no evolution of its own)
    gen1 = [(d[0], d[1], d[2], d[3], GEN1_PATCH[d[0]][0], GEN1_PATCH[d[0]][1])
            if d[0] in GEN1_PATCH and d[4] == 0 else d for d in DEX]
    full = sorted(gen1 + DEX_EXT, key=lambda d: d[0])
    stats_all = dict(BASE_STATS)
    stats_all.update(STATS_EXT)
    rare_all = set(RARE) | set(RARE_EXT)
    legend_all = set(LEGENDARY) | set(LEGENDARY_EXT)
    # formas base = las que no son evolucion de nadie (las ramas de Eevee si lo son)
    evolved = {d[4] for d in full if d[4]} | {135, 136}
    by_num = {d[0]: d for d in full}
    rarities = []
    out.append("static const DexEntry DEX_TBL[DEX_COUNT + 1] = {\n")
    out.append('  { "?", 0, 0, 0, 0x2946, 50, 50, 50, 50, 0 },  // 0: sin usar\n')
    for num in range(1, 387):
        if num not in by_num:
            out.append(f'  {{ "?", 0, 0, R_EVO, 0x2946, 50, 50, 50, 50, 0 }},  // {num}: hueco (sin datos)\n')
            continue
        _n, slug, display, typ, evo, lvl = by_num[num]
        acc = rgb565(TYPE_ACCENTS[typ])
        if num in evolved:
            rar = 'R_EVO'
        elif num in legend_all:
            rar = 'R_LEGENDARIO'
        elif num in rare_all:
            rar = 'R_RARO'
        else:
            rar = 'R_COMUN'
        rarities.append(rar)
        hp, atk, df, spe = stats_all[num]
        bio = BIOME_OVERRIDE.get(num, TYPE_BIOME[typ])
        out.append(f'  {{ "{display}", {evo}, {lvl}, {rar}, 0x{acc:04X}, {hp}, {atk}, {df}, {spe}, {bio} }},  // {num} {typ}\n')
    out.append("};\n\n")

    # lista de especies con datos (la rejilla de la pokedex las recorre en orden)
    nums = [d[0] for d in full]
    out.append("// especies con datos y sprite, en orden de Pokedex (la galeria y el selector las recorren)\n")
    out.append(f"#define GALLERY_N {len(nums)}\n")
    out.append("static const uint16_t GALLERY_DEX[GALLERY_N] = {\n")
    for i in range(0, len(nums), 12):
        out.append("  " + ", ".join(map(str, nums[i:i+12])) + ",\n")
    out.append("};\n\n")

    out.append(
        "// English only build: the species name is the table name.\n"
        "static inline const char *dexName(int16_t dex) {\n"
        "  if (dex < 1 || dex > DEX_COUNT) return DEX_TBL[0].name;\n"
        "  return DEX_TBL[dex].name;\n"
        "}\n\n")

    out.append("// el primer huevo de la partida: iniciales clasicos\n")
    out.append("static const int16_t CLASSIC_DEX[] = { %s };\n" % ", ".join(map(str, CLASSIC)))
    out.append(f"#define NUM_CLASSIC_DEX {len(CLASSIC)}\n")
    from collections import Counter
    c = Counter(rarities)
    print(f"bases: {c['R_COMUN']} comunes, {c['R_RARO']} raras, {c['R_LEGENDARIO']} legendarias, {c['R_EVO']} solo-evolucion")

    path = os.path.join(os.path.dirname(__file__), '..', 'dex.h')
    open(path, 'w').write(''.join(out))
    print(f"guardado {os.path.normpath(path)} ({len(full)} especies)")


if __name__ == '__main__':
    main()
