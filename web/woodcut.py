"""Rebuild Woodcut with uv run web/woodcut.py. Normal builds use the bundled WOFF2."""
# /// script
# requires-python = ">=3.10"
# dependencies = ["fonttools==4.69.1", "brotli==1.2.1"]
# ///
from pathlib import Path

from fontTools.agl import UV2AGL
from fontTools.fontBuilder import FontBuilder
from fontTools.pens.ttGlyphPen import TTGlyphPen

# Seven bits per row, leftmost pixel first. Row 9 sits on the baseline.
forms = r"""
A 08 14 16 26 26 3f 43 43 67
B 7e 33 33 32 3e 33 33 33 7e
C 1d 33 61 60 60 60 61 32 1c
D 7c 36 33 33 33 33 33 36 7c
E 7f 31 30 32 3e 32 30 31 7f
F 7f 31 30 32 3e 32 30 30 78
G 1d 33 61 60 67 63 63 33 1e
H 77 63 63 63 7f 63 63 63 77
I 3e 08 0c 0c 0c 0c 0c 0c 3e
J 1f 06 06 06 06 06 46 66 3c
K 77 32 34 38 3c 36 36 33 73
L 78 30 30 30 30 30 30 31 7f
M 63 77 77 6b 6b 63 63 63 77
N 67 72 72 5a 5a 4e 46 46 62
O 1c 36 63 63 63 63 63 36 1c
P 7e 33 33 33 3e 30 30 30 78
Q 1c 36 63 63 63 63 6b 36 1c 06 03
R 7e 33 33 33 3e 36 36 33 73
S 3d 63 61 70 3c 0e 43 63 5e
T 7f 59 19 18 18 18 18 18 3c
U 77 63 63 63 63 63 63 32 1c
V 67 62 32 32 34 14 1c 18 08
W 77 63 63 63 6b 6b 36 36 22
X 73 32 1c 1c 08 1c 1c 26 67
Y 73 32 1a 1c 0c 0c 0c 0c 1e
Z 7f 46 0c 0c 18 18 31 61 7f
a 00 00 00 3c 46 1e 66 66 3b
b 60 30 30 3c 36 33 33 33 5e
c 00 00 00 1e 33 60 60 31 1e
d 06 06 06 1e 36 66 66 66 3b
e 00 00 00 1c 36 7e 60 31 1e
f 0e 1b 18 3c 18 18 18 18 3c
g 00 00 00 1f 36 36 1c 30 3e 63 3e
h 60 30 30 3c 36 36 36 36 77
i 00 18 00 38 18 18 18 18 3c
j 00 06 00 0e 06 06 06 06 06 26 1c
k 60 30 30 37 34 38 3c 36 73
l 38 18 18 18 18 18 18 18 3c
m 00 00 00 76 6b 6b 6b 6b 6b
n 00 00 00 6c 36 36 36 36 77
o 00 00 00 1c 36 63 63 36 1c
p 00 00 00 7c 36 33 33 33 3e 30 78
q 00 00 00 1d 36 66 66 66 3e 06 0f
r 00 00 00 6e 33 30 30 30 78
s 00 00 00 3e 60 3c 0e 43 3e
t 00 08 18 3e 18 18 18 19 0e
u 00 00 00 66 66 66 66 66 3b
v 00 00 00 73 32 34 1c 18 08
w 00 00 00 63 63 6b 6b 36 22
x 00 00 00 73 36 1c 1c 36 67
y 00 00 00 77 36 36 36 36 1e 06 3c
z 00 00 00 7e 46 0c 18 31 7e
0 1c 36 63 63 6b 63 63 36 1c
1 08 18 38 18 18 18 18 18 3c
2 3c 66 46 06 0c 18 30 62 7e
3 3c 66 06 06 1c 06 06 66 3c
4 06 0e 16 26 46 7f 06 06 0f
5 7e 60 60 7c 06 03 03 66 3c
6 1c 30 60 7c 66 63 63 36 1c
7 7f 43 06 0c 0c 18 18 18 18
8 3c 66 66 34 1c 36 63 63 3e
9 1c 36 63 63 33 1f 03 06 3c
! 18 18 18 18 18 10 00 18 18
" 36 36 24
# 12 12 7f 24 24 7f 48 48
$ 08 3e 68 68 3e 0b 0b 7e 08
% 31 52 54 38 08 1c 15 25 46
& 18 24 24 18 3b 66 66 66 3b
' 18 18 10
( 0c 18 30 30 30 30 30 18 0c
) 30 18 0c 0c 0c 0c 0c 18 30
* 00 08 2a 1c 7f 1c 2a 08
+ 00 00 08 08 3e 08 08
, 00 00 00 00 00 00 00 18 18 10 20
- 00 00 00 00 3e
. 00 00 00 00 00 00 00 18 18
/ 01 02 02 04 08 10 20 20 40
: 00 00 18 18 00 00 00 18 18
; 00 00 18 18 00 00 00 18 18 10 20
< 00 02 0c 10 20 10 0c 02
= 00 00 00 7f 00 7f
> 00 20 18 04 02 04 18 20
? 3e 63 43 06 0c 08 00 18 18
@ 3e 41 5d 55 55 5f 40 21 1e
[ 3c 30 30 30 30 30 30 30 3c
\ 40 20 20 10 08 04 02 02 01
] 3c 0c 0c 0c 0c 0c 0c 0c 3c
^ 08 14 22
_ 00 00 00 00 00 00 00 00 00 7f
{ 0e 18 18 18 30 18 18 18 0e
| 08 08 08 08 08 08 08 08 08 08 08
} 38 0c 0c 0c 06 0c 0c 0c 38
~ 00 00 00 31 49 06
"""


def draw(rows):
    """Trace the outline of each connected patch of ink in an 8 by 14 cell."""
    pen = TTGlyphPen(None)
    outline = {}
    for y, row in enumerate(rows):
        for x in range(7):
            if not row & (64 >> x):
                continue
            corners = [(x, y), (x+1, y), (x+1, y+1), (x, y+1)]
            for a, b in zip(corners, corners[1:] + corners[:1]):
                # Adjacent pixels share an edge in opposite directions.
                if (b, a) in outline:
                    del outline[b, a]
                else:
                    outline[a, b] = None

    while outline:
        start, point = next(iter(outline))
        points = [start]
        del outline[start, point]
        while point != start:
            previous = points[-1]
            points.append(point)
            dx, dy = point[0] - previous[0], point[1] - previous[1]
            # At a diagonal contact, turn right to keep the two loops separate.
            options = (end for a, end in outline if a == point)
            end = max(options, key=lambda p: dx*(p[1]-point[1]) - dy*(p[0]-point[0]))
            del outline[point, end]
            point = end
        first = True
        for i, (x, y) in enumerate(points):
            a, b = points[i-1], points[(i+1) % len(points)]
            if a[0] == b[0] or a[1] == b[1]:
                continue
            (pen.moveTo if first else pen.lineTo)((x*64, (9-y)*64))
            first = False
        pen.closePath()
    return pen.glyph()


def build():
    """Write all 95 printable ASCII characters as a fixed-width WOFF2."""
    patterns = {' ': [], chr(96): [24, 24, 8]}
    for line in forms.splitlines():
        if line:
            patterns[line[0]] = list(bytes.fromhex(line[2:]))
    assert set(patterns) == set(map(chr, range(32, 127)))
    mapping = {ord(c): UV2AGL[ord(c)] for c in patterns}
    glyphs = {'.notdef': draw([127] + [65]*7 + [127])}
    glyphs.update({mapping[ord(c)]: draw(rows) for c, rows in patterns.items()})

    font = FontBuilder(14*64, isTTF=True)
    font.setupGlyphOrder(list(glyphs))
    font.setupCharacterMap(mapping)
    font.setupGlyf(glyphs)
    font.setupHorizontalMetrics({name: (8*64, getattr(g, 'xMin', 0)) for name, g in glyphs.items()})
    font.setupHorizontalHeader(ascent=704, descent=-192)
    font.setupNameTable({
        'familyName': 'Decay Woodcut', 'styleName': 'Regular', 'psName': 'DecayWoodcut-Regular',
        'fullName': 'Decay Woodcut Regular', 'version': 'Version 1.0',
        'licenseDescription': 'MIT License, see LICENSE supplied with Decay.',
    })
    font.setupOS2(sTypoAscender=704, sTypoDescender=-192, usWinAscent=704, usWinDescent=192,
                  sxHeight=384, sCapHeight=576)
    font.setupPost(isFixedPitch=1)
    # Keep rebuilds byte-identical across machines.
    font.font.recalcTimestamp = False
    font.font['head'].created = font.font['head'].modified = 3800000000
    font.font.flavor = 'woff2'
    font.save(Path(__file__).with_suffix('.woff2'))


if __name__ == '__main__':
    build()
