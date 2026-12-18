"""生成 EZ4Connect 南科大版图标：resource/icon.png、icon.ico、icon.icns。

原创图形（渐变圆角方块 + 盾牌 + S 形曲线 + 状态点），不使用学校校徽。
配色取自南科大官网主色 #2BB7B3、深青 #0D6E69/#003F43 与图书馆橙 #F08936。
用法：python scripts/make-icon.py
"""
import math
from pathlib import Path

from PIL import Image, ImageDraw

SS = 4                      # 超采样倍数，抗锯齿
SIZE = 1024
TEAL = (0x2B, 0xB7, 0xB3)
TEAL_DARK = (0x0D, 0x6E, 0x69)
INK = (0x00, 0x3F, 0x43)
ORANGE = (0xF0, 0x89, 0x36)
ROOT = Path(__file__).resolve().parent.parent / "resource"


def s(v):
    return int(round(v * SS))


def gradient(size, start, end):
    w = h = size
    grad = Image.new("RGB", (w, h))
    px = grad.load()
    for y in range(h):
        for x in range(w):
            t = (x + y) / (2 * (w - 1))
            px[x, y] = tuple(int(start[i] + (end[i] - start[i]) * t) for i in range(3))
    return grad


def shield_points(cx, top, half_w, shoulder_y, tip_y, steps=40):
    # 盾牌：平顶、直肩，下半段用二次贝塞尔收成尖底
    pts = [(cx - half_w, top), (cx + half_w, top), (cx + half_w, shoulder_y)]
    for i in range(1, steps + 1):
        t = i / steps
        p0, p1, p2 = (cx + half_w, shoulder_y), (cx + half_w, tip_y - 60), (cx, tip_y)
        pts.append(((1 - t) ** 2 * p0[0] + 2 * (1 - t) * t * p1[0] + t * t * p2[0],
                    (1 - t) ** 2 * p0[1] + 2 * (1 - t) * t * p1[1] + t * t * p2[1]))
    for i in range(1, steps):
        t = i / steps
        p0, p1, p2 = (cx, tip_y), (cx - half_w, tip_y - 60), (cx - half_w, shoulder_y)
        pts.append(((1 - t) ** 2 * p0[0] + 2 * (1 - t) * t * p1[0] + t * t * p2[0],
                    (1 - t) ** 2 * p0[1] + 2 * (1 - t) * t * p1[1] + t * t * p2[1]))
    return [(s(x), s(y)) for x, y in pts]


def main():
    big = SIZE * SS
    canvas = Image.new("RGBA", (big, big), (0, 0, 0, 0))

    # 渐变圆角底
    mask = Image.new("L", (big, big), 0)
    ImageDraw.Draw(mask).rounded_rectangle((s(40), s(40), s(984), s(984)), radius=s(220), fill=255)
    small_grad = gradient(256, TEAL, TEAL_DARK).resize((big, big), Image.BICUBIC)
    canvas.paste(small_grad, (0, 0), mask)

    d = ImageDraw.Draw(canvas)
    # 白色盾牌
    d.polygon(shield_points(512, 215, 245, 470, 845), fill=(255, 255, 255, 255))

    # S 形曲线：上下两段圆弧
    # Pillow 的 arc 线宽向包围盒内侧绘制，所以包围盒半径取中心线半径 + 半线宽
    r, w = 88, 58
    R = r + w / 2
    top_c, bot_c = (512, 438), (512, 438 + 2 * r)
    d.arc((s(top_c[0] - R), s(top_c[1] - R), s(top_c[0] + R), s(top_c[1] + R)),
          start=90, end=335, fill=INK, width=s(w))
    d.arc((s(bot_c[0] - R), s(bot_c[1] - R), s(bot_c[0] + R), s(bot_c[1] + R)),
          start=270, end=155 + 360, fill=INK, width=s(w))
    # 圆头端点
    for c, ang in ((top_c, 335), (bot_c, 155)):
        rad = math.radians(ang)
        ex, ey = c[0] + r * math.cos(rad), c[1] + r * math.sin(rad)
        d.ellipse((s(ex - w / 2), s(ey - w / 2), s(ex + w / 2), s(ey + w / 2)), fill=INK)

    # 橙色状态点（白描边）
    cx, cy, rr = 790, 238, 70
    d.ellipse((s(cx - rr - 18), s(cy - rr - 18), s(cx + rr + 18), s(cy + rr + 18)), fill=(255, 255, 255, 255))
    d.ellipse((s(cx - rr), s(cy - rr), s(cx + rr), s(cy + rr)), fill=ORANGE)

    icon = canvas.resize((SIZE, SIZE), Image.LANCZOS)
    icon.save(ROOT / "icon.png")
    icon.save(ROOT / "icon.ico", sizes=[(16, 16), (24, 24), (32, 32), (48, 48), (64, 64), (128, 128), (256, 256)])
    icon.save(ROOT / "icon.icns")
    print("wrote", ROOT / "icon.png", ROOT / "icon.ico", ROOT / "icon.icns")


if __name__ == "__main__":
    main()
