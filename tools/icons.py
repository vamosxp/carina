"""Draws Carina's own icons into app/files: python3 tools/icons.py   (needs Pillow)

Each is a few strokes on a 128 × 128 grid, in white.
"""
import math
import os
from PIL import Image, ImageDraw

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'app', 'files')
K = 8   # drawn this much larger, then brought down
W = 7


class Pen:
    def __init__(self): self.im = Image.new('L', (128 * K, 128 * K)); self.d = ImageDraw.Draw(self.im)
    def dot(self, x, y, r, on=255): self.d.ellipse([(x - r) * K, (y - r) * K, (x + r) * K, (y + r) * K], fill=on)
    def path(self, pts, w=W, close=False):
        pts = pts + pts[:1] if close else pts
        for a, b in zip(pts, pts[1:]): self.d.line([a[0] * K, a[1] * K, b[0] * K, b[1] * K], fill=255, width=int(w * K))
        for x, y in pts: self.dot(x, y, w / 2)
    def arc(self, x, y, r, a, b, w=W): self.path([(x + r * math.cos(math.radians(t)), y + r * math.sin(math.radians(t))) for t in [a + (b - a) * i / 60 for i in range(61)]], w)
    def ring(self, x, y, r, w=W): self.arc(x, y, r, 0, 360, w)
    def box(self, x0, y0, x1, y1, r=8, w=W):
        pts = []
        for cx, cy, a in ((x1 - r, y0 + r, 270), (x1 - r, y1 - r, 0), (x0 + r, y1 - r, 90), (x0 + r, y0 + r, 180)):
            pts += [(cx + r * math.cos(math.radians(a + t * 9)), cy + r * math.sin(math.radians(a + t * 9))) for t in range(11)]
        self.path(pts, w, True)
    def fill(self, pts): self.d.polygon([(x * K, y * K) for x, y in pts], fill=255); self.path(pts, 3, True)


def settings(p):
    pts = []
    for i in range(8):
        for r, off in ((36, -15), (46, -9), (46, 9), (36, 15)):
            a = math.radians(i * 45 + off); pts.append((64 + r * math.cos(a), 64 + r * math.sin(a)))
    p.path(pts, 6.5, True); p.ring(64, 64, 15, 6.5)
def console(p):
    p.path([(40, 40), (88, 40), (100, 48), (110, 84), (106, 94), (96, 94), (82, 78), (46, 78), (32, 94), (22, 94), (18, 84), (28, 48), (40, 40)])
    p.path([(44, 51), (44, 65)], 6); p.path([(37, 58), (51, 58)], 6); p.dot(80, 63, 4.5); p.dot(91, 53, 4.5)
def handheld(p):
    p.box(12, 36, 116, 92, 18); p.box(40, 36, 88, 92, 2, 5); p.dot(26, 54, 5); p.dot(102, 54, 5); p.path([(26, 72), (26, 76)], 5); p.path([(102, 72), (102, 76)], 5)
def stream(p): p.box(26, 48, 102, 80, 14); p.fill([(57, 56), (57, 72), (71, 64)]); p.path([(102, 64), (114, 64)])
def tv(p): p.box(14, 28, 114, 90, 8); p.path([(44, 104), (84, 104)])
def pc(p): p.box(26, 30, 102, 80, 7); p.path([(12, 96), (116, 96)])
def audio(p): p.box(10, 48, 118, 80, 12); p.ring(32, 64, 7, 5); p.ring(96, 64, 7, 5); p.path([(52, 64), (76, 64)], 5)
def disc(p): p.ring(64, 64, 46); p.ring(64, 64, 11, 6); p.arc(64, 64, 29, 200, 250, 5)
def plug(p): p.path([(24, 44), (104, 44), (104, 66), (90, 82), (38, 82), (24, 66)], W, True); p.path([(42, 60), (86, 60)], 6)
def av(p):
    for x in (28, 64, 100): p.ring(x, 64, 13, 6); p.dot(x, 64, 4)
def component(p):
    for x, y in ((40, 46), (88, 46), (28, 86), (64, 86), (100, 86)): p.ring(x, y, 12, 6); p.dot(x, y, 3.5)
def airplay(p): p.path([(38, 88), (22, 88), (14, 80), (14, 36), (22, 28), (106, 28), (114, 36), (114, 80), (106, 88), (90, 88)]); p.fill([(64, 74), (90, 104), (38, 104)])


def main():
    os.makedirs(os.path.join(OUT, 'icon'), exist_ok=True)
    for f in (settings, console, handheld, stream, tv, pc, audio, disc, plug, av, component, airplay):
        p = Pen(); f(p); m = p.im.resize((128, 128), Image.LANCZOS)
        Image.merge('LA', (Image.new('L', m.size, 255), m)).save(os.path.join(OUT, 'icon', f.__name__ + '.png'), optimize=True)
    # The app's: a dark pane with a band of stars, and the keel's four bright ones.
    s = 130 * K; im = Image.new('RGB', (s, s), (6, 8, 20)); px = im.load()
    for y in range(s):
        for x in range(s):
            d = (x - y * -1 - s) / s * 1.6; g = math.exp(-d * d * 9) * (.75 + .25 * math.sin(x / s * 5))
            px[x, y] = (int(6 + 150 * g), int(8 + 112 * g), int(20 + 165 * g))
    d = ImageDraw.Draw(im); stars = [(34, 88, 7), (56, 60, 5), (84, 66, 5.5), (100, 36, 4.5)]
    d.line([(x * K, y * K) for x, y, r in stars], fill=(225, 220, 245), width=int(1.6 * K))
    for x, y, r in stars: d.ellipse([(x - r) * K, (y - r) * K, (x + r) * K, (y + r) * K], fill=(255, 255, 255))
    im.resize((130, 130), Image.LANCZOS).save(os.path.join(OUT, 'icon.png'), optimize=True)


main()
