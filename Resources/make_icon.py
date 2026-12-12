"""Draw the MixForge app icon: a cyan-to-purple waveform on a dark rounded tile.

Regenerate with:  python Resources/make_icon.py Resources/Icon.png   (needs Pillow)
Colours match Source/Theme.h; the bar shape matches MainMenuPage's title waveform.
JUCE turns Icon.png into the Windows .ico and macOS .icns at build time (ICON_BIG).
"""
import math
import sys
from PIL import Image, ImageDraw

OUT = sys.argv[1]
SIZE = 1024
SS = 4                      # supersampling for smooth edges
S = SIZE * SS

CYAN = (0x22, 0xD3, 0xEE)
PURPLE = (0xA8, 0x55, 0xF7)
BG_TOP = (0x25, 0x2A, 0x33)  # Theme::card
BG_BOT = (0x12, 0x14, 0x18)  # Theme::appBackground
BORDER = (0x2F, 0x35, 0x40)  # Theme::border


def lerp(a, b, t):
    return tuple(round(a[i] + (b[i] - a[i]) * t) for i in range(3))


def vertical_gradient(w, h, top, bot):
    g = Image.new("RGB", (1, h))
    for y in range(h):
        g.putpixel((0, y), lerp(top, bot, y / (h - 1)))
    return g.resize((w, h))


def horizontal_gradient(w, h, left, right):
    g = Image.new("RGB", (w, 1))
    for x in range(w):
        g.putpixel((x, 0), lerp(left, right, x / (w - 1)))
    return g.resize((w, h))


img = Image.new("RGBA", (S, S), (0, 0, 0, 0))

# Rounded tile, nearly edge to edge so it reads large on the Windows desktop.
# (On macOS it will look slightly bigger than Apple's grid; raise inset to ~0.10 to match.)
inset = round(S * 0.02)
tile_box = (inset, inset, S - inset, S - inset)
radius = round((S - 2 * inset) * 0.225)

tile_mask = Image.new("L", (S, S), 0)
ImageDraw.Draw(tile_mask).rounded_rectangle(tile_box, radius, fill=255)
img.paste(vertical_gradient(S, S, BG_TOP, BG_BOT), (0, 0), tile_mask)

# Subtle outline.
ImageDraw.Draw(img).rounded_rectangle(tile_box, radius, outline=BORDER + (255,), width=round(S * 0.008))

# Waveform: same sine mix and envelope as MainMenuPage's title waveform, fewer and thicker
# bars so it still reads at 16x16.
bars = 9
area_w = (S - 2 * inset) * 0.80
left = S / 2 - area_w / 2
step = area_w / bars
bar_w = step * 0.58
max_h = (S - 2 * inset) * 0.74
mid_y = S / 2

bars_mask = Image.new("L", (S, S), 0)
draw = ImageDraw.Draw(bars_mask)
for i in range(bars):
    p = i / (bars - 1)
    shape = (0.55 * abs(math.sin(p * 23.0))
             + 0.30 * abs(math.sin(p * 61.0 + 1.3))
             + 0.15 * abs(math.sin(p * 137.0 + 0.4)))
    envelope = math.sin(p * math.pi)
    h = max(bar_w, max_h * (0.35 + 0.65 * envelope) * (0.45 + 0.55 * shape))
    x0 = left + i * step + (step - bar_w) / 2
    draw.rounded_rectangle((x0, mid_y - h / 2, x0 + bar_w, mid_y + h / 2), bar_w / 2, fill=255)

img.paste(horizontal_gradient(S, S, CYAN, PURPLE), (0, 0), bars_mask)

img.resize((SIZE, SIZE), Image.LANCZOS).save(OUT)

# Preview of the small sizes the OS will use.
prev = Image.new("RGBA", (16 + 32 + 48 + 256 + 50, 256), (255, 255, 255, 255))
x = 0
for s in (16, 32, 48, 256):
    prev.paste(img.resize((s, s), Image.LANCZOS), (x, 256 - s))
    x += s + 10
prev.save(OUT.replace(".png", "-preview.png"))
