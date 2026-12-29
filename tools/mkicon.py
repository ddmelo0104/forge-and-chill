# monta res/icone.ico: chama em pixel art + martelo renderizado pelo proprio jogo (comando de teste "icone")
# uso: python3 tools/mkicon.py <pasta com martelo64.png> res/icone.ico [previa.png]
import sys, math
from PIL import Image
src, out = sys.argv[1], sys.argv[2]
FL = [(0x5a, 0x16, 0x20), (0xa8, 0x2a, 0x1c), (0xe8, 0x5a, 0x18), (0xff, 0x98, 0x2c), (0xff, 0xd0, 0x5a), (0xff, 0xf4, 0xc0)]
def plate(n):
    im = Image.new('RGBA', (n, n)); r = n * 0.2
    for y in range(n):
        for x in range(n):
            dx, dy = max(r - x - .5, x + .5 - (n - r), 0), max(r - y - .5, y + .5 - (n - r), 0); d = math.hypot(dx, dy)
            if d > r: continue
            e = min(x, y, n - 1 - x, n - 1 - y) if d == 0 else r - d
            g = max(0, 1 - math.hypot((x + .5) / n - .5, (y + .5) / n - .62) / .62); k = round(g * 5) / 5
            c = (int(26 + 74 * k), int(15 + 22 * k), int(28 + 14 * k))
            t = max(1, n // 32)
            if e < t: c = (18, 9, 18)
            elif e < t * 2: c = (0xd0, 0x92, 0x3c) if y < n * .5 else (0x8a, 0x54, 0x2a)
            elif e < t * 3 and n >= 32: c = (30, 16, 28)
            im.putpixel((x, y), c + (255,))
    return im
def flame(n):
    im = Image.new('RGBA', (n, n)); cx = n * .5
    def f(x, y, w, h, bx, by, lean):  # gota: 1 no miolo, 0 na borda
        v = (by - y) / h
        if v < 0: return 1 - math.hypot((x - bx) / w, (y - by) / (w * .92))
        if v > 1: return -1
        return (w * (1 - v) ** .72 * (1 + .25 * math.sin(v * 3.1)) - abs(x - bx - lean * v * v * w)) / w
    for y in range(n):
        for x in range(n):
            X, Y = x + .5, y + .5
            a = max(f(X, Y, n * .27, n * .60, cx, n * .66, .35), f(X, Y, n * .15, n * .36, cx - n * .19, n * .62, -.5) * .8, f(X, Y, n * .14, n * .34, cx + n * .20, n * .60, .7) * .8)
            if a > 0: im.putpixel((x, y), FL[min(5, int(a * 6.6))] + (255,))
    return im
def icon(n):
    im = plate(n); fl = flame(n); im.alpha_composite(fl)
    if n >= 32:
        h = Image.open(f'{src}/martelo{64 if n >= 64 else 32}.png').convert('RGBA'); h = h.crop(h.getbbox()); m = int(n * .74); k = m / max(h.size); h = h.resize((max(1, round(h.width * k)), max(1, round(h.height * k))), Image.NEAREST) if abs(k - 1) > .12 else h
        ox, oy = (n - h.width) // 2, (n - h.height) // 2 + n // 32; ol = Image.new('RGBA', im.size); sh = Image.new('RGBA', h.size, (24, 10, 20, 255)); mk = h.getchannel('A').point(lambda v: 255 if v > 40 else 0)
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1), (1, 1)): ol.paste(sh, (ox + dx, oy + dy), mk)
        im.alpha_composite(ol); im.alpha_composite(h, (ox, oy))
    return im
b64, b32, b16 = icon(64), icon(32), icon(16)
fr = {256: b64.resize((256, 256), Image.NEAREST), 128: b64.resize((128, 128), Image.NEAREST), 64: b64, 48: icon(48), 32: b32, 24: icon(24), 16: b16}
fr[256].save(out, sizes=[(k, k) for k in fr], append_images=[v for k, v in fr.items() if k != 256])
if len(sys.argv) > 3:
    W = Image.new('RGB', (256 * 3 + 40, 300), (90, 96, 110)); x = 10
    for k in (256, 128, 64, 48, 32, 24, 16): W.paste(fr[k], (x, 20), fr[k]); x += k + 14
    W.save(sys.argv[3])
