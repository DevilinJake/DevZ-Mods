"""Draws this mod's Workshop preview card (preview.png, 512x512) in the usual DevZ card style.

    python make_preview.py

Uses tools\workshop_preview.py for the card and adds six small pictures of its own, one per part of the
addon: settings, building, raid alarm, sleeping bag, workbench, car code lock. Everything is drawn here:
no art or logo from RA Base Building. Needs Pillow and numpy.
"""
import math
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / "tools"))
from workshop_preview import Pict, card, DARK, darken  # noqa: E402


def gear(self, cx, cy, r, color, hole=DARK, teeth=8):
    pts = []
    for i in range(teeth * 4):
        a = math.pi * 2 * i / (teeth * 4)
        rr = r if i % 4 in (0, 1) else r * 0.76
        pts += [cx + math.cos(a - 0.1) * rr, cy + math.sin(a - 0.1) * rr]
    self.d.polygon(self.p(*pts), fill=color)
    self.d.ellipse(self.p(cx - r * 0.34, cy - r * 0.34, cx + r * 0.34, cy + r * 0.34), fill=hole)


def bell(self, cx, cy, s, color):
    self.d.pieslice(self.p(cx - s * 0.62, cy - s, cx + s * 0.62, cy + s * 0.5), 180, 360, fill=color)
    self.d.polygon(self.p(cx - s * 0.62, cy - s * 0.26, cx + s * 0.62, cy - s * 0.26, cx + s * 0.9, cy + s * 0.55,
                          cx - s * 0.9, cy + s * 0.55), fill=color)
    self.d.ellipse(self.p(cx - s * 0.24, cy + s * 0.5, cx + s * 0.24, cy + s * 0.95), fill=color)
    self.d.ellipse(self.p(cx - s * 0.13, cy - s * 1.2, cx + s * 0.13, cy - s * 0.9), fill=color)


def wallframe(self, x0, x1, base, top, color, w=3.0, door=True):
    """a framed wall section: posts, rails, a cross brace and a doorway"""
    n = 3
    for i in range(n + 1):
        x = x0 + (x1 - x0) * i / n
        self.d.line(self.p(x, base, x, top), fill=color, width=self.lw(w))
    for y in (top, (top + base) / 2, base):
        self.d.line(self.p(x0, y, x1, y), fill=color, width=self.lw(w))
    xa, xb = x0, x0 + (x1 - x0) / n
    self.d.line(self.p(xa, base, xb, (top + base) / 2), fill=color, width=self.lw(w * 0.7))
    self.d.line(self.p(xa, (top + base) / 2, xb, top), fill=color, width=self.lw(w * 0.7))
    if door:
        xa, xb = x0 + (x1 - x0) * 2 / n, x1
        self.d.rectangle(self.p(xa + 3, (top + base) / 2 - 8, xb - 3, base), fill=(0, 0, 0, 150), outline=color,
                         width=self.lw(w * 0.7))
        self.d.ellipse(self.p(xb - 8, base - 15, xb - 5.4, base - 12.4), fill=self.accent)


# ------------------------------------------------------------------ C: six feature tiles
def i_gear(self):
    gear(self, 50, 46, 34, self.fg)
    self.d.ellipse(self.p(41, 37, 59, 55), fill=self.accent)


def i_bell(self):
    bell(self, 50, 50, 30, self.fg)
    for r in (40, 50):
        self.d.arc(self.p(50 - r, 42 - r, 50 + r, 42 + r), 200, 235, fill=self.accent, width=self.lw(5))
        self.d.arc(self.p(50 - r, 42 - r, 50 + r, 42 + r), 305, 340, fill=self.accent, width=self.lw(5))


def i_bag(self):
    self.d.rounded_rectangle(self.p(8, 38, 92, 72), radius=14 * self.k, fill=self.accent, outline=self.fg,
                             width=self.lw(4))
    self.d.rounded_rectangle(self.p(12, 43, 34, 67), radius=9 * self.k, fill=self.fg)
    for x in (48, 62, 76):
        self.d.line(self.p(x, 40, x, 70), fill=darken(self.accent, 0.55), width=self.lw(3))


def i_bench(self):
    self.d.rectangle(self.p(8, 52, 92, 61), fill=self.fg)
    for x in (16, 84):
        self.d.line(self.p(x, 60, x, 88), fill=self.fg, width=self.lw(6))
    self.d.line(self.p(16, 76, 84, 76), fill=self.fg + (150,), width=self.lw(3.4))
    self.wrench(48, 34, 46, self.accent, angle=-30)


def i_carlock(self):
    fg = self.fg
    self.d.rounded_rectangle(self.p(6, 48, 94, 70), radius=7 * self.k, fill=fg)
    self.d.polygon(self.p(22, 50, 32, 30, 66, 30, 78, 50), fill=fg)
    self.d.polygon(self.p(30, 48, 36, 35, 48, 35, 48, 48), fill=DARK)
    self.d.polygon(self.p(53, 48, 53, 35, 63, 35, 70, 48), fill=DARK)
    for x in (26, 74):
        self.d.ellipse(self.p(x - 10, 60, x + 10, 80), fill=DARK, outline=fg, width=self.lw(4))
    self.d.rounded_rectangle(self.p(60, 52, 96, 92), radius=5 * self.k, fill=self.accent, outline=DARK,
                             width=self.lw(2.5))
    for j in range(3):
        for i in range(3):
            self.d.rectangle(self.p(66 + i * 9, 59 + j * 9.5, 72 + i * 9, 65 + j * 9.5), fill=DARK)


def i_wall(self):
    wallframe(self, 8, 92, 84, 22, self.fg, w=5)


for f in (i_gear, i_bell, i_bag, i_bench, i_carlock, i_wall):
    setattr(Pict, f.__name__, f)

TILES = [("i_gear", (236, 150, 60)), ("i_wall", (96, 170, 240)), ("i_bell", (226, 80, 70)),
         ("i_bag", (120, 190, 110)), ("i_bench", (214, 172, 88)), ("i_carlock", (180, 130, 230))]

if __name__ == "__main__":
    card(["RA Base Building", "Addon"], (236, 150, 60), TILES, 230, HERE / "preview.png", footer="by DevilinJake")
    print(HERE / "preview.png")
