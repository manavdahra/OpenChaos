"""Sharper character textures (tracker task 142). See README.md.

Each texture page is upscaled 4x by two Real-ESRGAN models; per page one of them, or a mix, is kept
and its colours are corrected back to the original.
"""
import os
import sys

from letters import *

PAD = 16  # mirrored border around each picture, so the upscaler sees no hard edge
MODELS = ['realesrgan-x4plus', 'realesr-animevideov3']

# How a page is upscaled.
CLOTH = 'cloth'  # realesrgan-x4plus: sharpest on clothes and metal
SOFT = 'soft'  # realesr-animevideov3: hands and boots, where x4plus invents cracks
FACE = 'face'  # 65% animevideov3, 35% x4plus: x4plus alone makes faces far angrier
FACE_SOFT_SHARE = 0.65
GENTLE_FACE = 'gentle face'  # 60% animevideov3, 40% the original enlarged smoothly: keeps Roper's expression
GENTLE_SOFT_SHARE = 0.6
POLICE_BACK = 'police back'  # cloth, with the lettering drawn again
MAX_COLOUR_SHIFT = 2  # of 255: largest change of a picture's average colour
EXTRA_FIX_ROUNDS = 2


def pages(cloth=(), soft=(), face=(), gentle_face=(), extra=None):
    out = {p: CLOTH for p in cloth}
    out.update({p: SOFT for p in soft})
    out.update({p: FACE for p in face})
    out.update({p: GENTLE_FACE for p in gentle_face})
    out.update(extra or {})
    return out


# Page numbers as the game counts them (texture.cpp): people/texNNN = page - 576, people2/texNNN = page - 1152.
# Models are in data/RTHUG.all. Left out: pages that are one flat colour, and 652 (it has transparent parts, which
# a 24-bit replacement would lose).
CHARACTERS = {
    'police': pages(  # model 4
        cloth=[1253, 1254, 1255, 1257, 1258], soft=[1232, 1259], face=[1210, 1211], extra={1256: POLICE_BACK}),
    'thugs': pages(  # models 0-3 and 5-7: hoods, maroon shirt, overalls, black suit, biker, grey coat
        cloth=[577, 578, 579, 580, 581, 588, 595, 596, 597, 598, 599, 600, 601, 604, 605, 606, 607, 647, 651, 677,
               679, 680, 694, 695, 696, 697, 698, 1153, 1154, 1155, 1156, 1157, 1160, 1161, 1184, 1185, 1188, 1189,
               1190, 1191, 1192, 1194, 1195, 1196, 1197, 1198, 1200, 1201, 1202, 1203, 1220, 1221, 1224,
               1225, 1227, 1230, 1231, 1235, 1236, 1239, 1240, 1242, 1245, 1246],
        soft=[625, 667, 668, 681, 1222, 1223, 1226, 1233, 1234, 1244, 1247, 1248],  # 1222-1223, 1233-1234: chests
        face=[587, 602, 603, 678, 1158, 1159, 1186, 1187, 1228, 1229, 1237, 1238, 1251, 1252]),
    'civilians': pages(  # data/newciv.all and newcivf.all, colour scheme 1 only (see the README)
        cloth=[1260, 1261, 1263, 1266, 1267, 1269, 1270], soft=[1262, 1268], face=[582, 583, 1206, 1264, 1265, 1271, 1272]),
    'main': pages(  # roper.all, roper2.all, banesuit.all (Bane's missions), trainer.all (combat tutorial)
        cloth=[608, 610, 611, 612, 613, 614, 615, 616, 624, 626, 649, 650, 674, 1282, 1283, 1285, 1286, 1289, 1290,
               1291, 1292],
        # x4plus invents lines here: 617 knitted shirt into stripes, 1284 bag lettering into squiggles
        soft=[609, 617, 620, 622, 623, 1284, 1293],
        face=[693, 699, 700, 1287, 1288],
        gentle_face=[618, 619]),  # Roper's head
}


def file_name(page):
    return 'people/tex%03d.tga' % (page - 576) if page < 1152 else 'people2/tex%03d.tga' % (page - 1152)


def police_back(a, x):
    """Remove the blurred lettering, sharpen the background, draw POLICE again in its place and colour."""
    bg = a.copy()
    k = np.linspace(0, 1, 15)[:, None, None]
    c = slice(20, 47)
    bg[24:39, c] = a[23:25, c].mean(0) * (1 - k) + a[38:40, c].mean(0) * k
    m = np.zeros((256, 256))
    m[96:156, 78:190] = 1
    m = box(m[..., None], 4)
    x = x * (1 - m) + rs(bg, 4, lan, 3) * m
    x = fix(x, bg)
    return draw(x, 84, 184, 111, 141, 105.5, 146.5, 2.0, np.array([232, 220, 48.]), x)


def load_all(game):
    """Pages of every mission. Most are the same everywhere (mission2 first); some exist only in their missions."""
    folder = os.path.join(game, 'clumps')
    names = ['mission2.txc'] + sorted(n for n in os.listdir(folder) if n.endswith('.txc') and n != 'mission2.txc')
    t = {}
    for n in names:
        for p, a in load(os.path.join(folder, n)).items():
            t.setdefault(p, a)
    return t


def prepare(game, work, todo):
    t = load_all(game)
    os.makedirs(work + '/in', exist_ok=True)
    for p in todo:
        png('%s/in/%d.png' % (work, p), np.pad(t[p][..., :3], ((PAD, PAD), (PAD, PAD), (0, 0)), 'reflect'))
    for m in MODELS:
        os.makedirs('%s/out/%s' % (work, m), exist_ok=True)


def build(game, work, todo):
    t = load_all(game)

    def crop(m, p):
        n = t[p].shape[0]
        s = 4 * PAD
        return rd('%s/out/%s/%d.png' % (work, m, p))[..., :3][s:s + 4 * n, s:s + 4 * n].astype(float)

    for p, kind in todo.items():
        a = t[p][..., :3].astype(float)
        x4, an = (crop(m, p) for m in MODELS)
        if kind == GENTLE_FACE:
            x = GENTLE_SOFT_SHARE * an + (1 - GENTLE_SOFT_SHARE) * rs(a, 4, lan, 3)
        else:
            x = {CLOTH: x4, POLICE_BACK: x4, SOFT: an, FACE: FACE_SOFT_SHARE * an + (1 - FACE_SOFT_SHARE) * x4}[kind]
        if kind == POLICE_BACK:
            x = police_back(a, x)
        else:
            x = fix(x, a)
            for _ in range(EXTRA_FIX_ROUNDS):  # strong contrast, clipped at black or white, needs more rounds
                if abs(x.mean((0, 1)) - a.mean((0, 1))).max() < MAX_COLOUR_SHIFT:
                    break
                x = fix(x, a)
            assert abs(x.mean((0, 1)) - a.mean((0, 1))).max() < MAX_COLOUR_SHIFT, (p, x.mean((0, 1)) - a.mean((0, 1)))
        n = x.shape[0]
        h = bytearray(18)
        h[2] = 2  # uncompressed true colour
        h[12], h[13] = n & 255, n >> 8
        h[14], h[15] = n & 255, n >> 8
        h[16] = 24
        fn = os.path.join(work, file_name(p))
        os.makedirs(os.path.dirname(fn), exist_ok=True)
        with open(fn, 'wb') as f:
            f.write(bytes(h) + np.rint(x).astype(np.uint8)[::-1, :, ::-1].tobytes())
    print('written to', work, ':', ', '.join(sorted({os.path.dirname(file_name(p)) for p in todo})))


if __name__ == '__main__':
    if len(sys.argv) != 5 or sys.argv[1] not in ('prepare', 'build') or sys.argv[2] not in CHARACTERS:
        sys.exit('usage: characters.py prepare|build %s GAME_FOLDER WORK_FOLDER' % '|'.join(CHARACTERS))
    {'prepare': prepare, 'build': build}[sys.argv[1]](sys.argv[3], sys.argv[4], CHARACTERS[sys.argv[2]])
