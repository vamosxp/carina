"""Draw the README's banner frames, the app's galaxy (FS_DISC in app/home.c): python3 tools/banner.py <folder>   (needs Pillow, numpy)"""
import os
import sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont

F = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'app', 'files')
W, H, N = 960, 400, 200
sky = np.asarray(Image.open(os.path.join(F, 'sky.jpg')).convert('RGB'), np.float32) / 255
SH, SW = sky.shape[:2]
x, y = np.meshgrid((np.arange(W) + .5) * 2, 170 + (np.arange(H) + .5) * 2)
dx, dy = x - 1293, y - 423
u, v = dx * .83867 - dy * .54464, dx * .54464 + dy * .83867
s = np.clip(u / 1120, -1, 1); z = np.sqrt(1 - s * s); f = np.arctan2(s, z); w = 1 / (.36 + .64 * z); g = np.exp(-u * u / 176400)
tint = np.array([.52, .80, 1.32]) + np.clip((u + 830) / 1390, 0, 1)[..., None] * np.array([.58, .10, -.34])


def at(f, v, turn):
    c = sky[np.clip((.5 + v * .00125) * SH, 0, SH - 1).astype(int), ((f * .1591549 + turn) % 1 * SW).astype(int) % SW]
    return c * c * 3


big, small = ImageFont.truetype(os.path.join(F, 'Outfit-Regular.ttf'), 96), ImageFont.truetype(os.path.join(F, 'Manrope-Regular.ttf'), 24)
for i in range(N):
    n, b = at(f, (v - 16 * z) * w, i / N), at(np.pi - f, (v + 16 * z) * w * 1.087, i / N)
    c = (n * .78 + b * .42 * np.clip(n[..., 1:2] * 3, .25, 1)) * ((.24 + 1.05 * g) * z * z)[..., None] * tint
    c += (np.exp(-v * v / 90000) * z)[..., None] * np.array([.010, .013, .030]) + np.array([.0045, .007, .019])
    im = Image.fromarray((np.clip((1 - np.exp(-2 * c)) ** .725, 0, 1) * 255).astype(np.uint8)); d = ImageDraw.Draw(im)
    d.text((52, 210), 'Carina', font=big, fill='white'); d.text((58, 326), 'A Home for rooted LG TVs', font=small, fill=(205, 210, 228))
    im.save(os.path.join(sys.argv[1], '%03d.png' % i))
