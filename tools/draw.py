"""The home page's pictures, as SVG text: buttons, the problem map, topic tiles.

build_readmes.py calls this and writes the files into assets/. Each picture has a
light and a dark version, and GitHub shows the one that matches the reader's theme.
The banner (assets/banner*.png) is made by hand, so it is not drawn here.

Letters are drawn as shapes from glyphs.json, because a picture in a README cannot
load a font. glyphs.json holds Inter and JetBrains Mono (SIL Open Font License).
"""
import json
import os

with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "glyphs.json"), encoding="utf-8") as f:
    FONTS = json.load(f)

AMBER, ON_AMBER = "#ffa116", "#2b1a00"
THEMES = {
    "light": {
        "text": "#1f2328", "muted": "#59636e",
        "tile": "#fbf7ef", "edge": "#e6dcc8", "ink": "#2b2620", "count": "#6b6152", "cell": "#ffffff", "soft": "#ffe2b0",
        "video": {"Easy": "#1f9d57", "Medium": "#f09000", "Hard": "#d4323f"},
        "plain": {"Easy": "#d3eddd", "Medium": "#fde7c4", "Hard": "#f8d3d6"},
    },
    "dark": {
        "text": "#f0f6fc", "muted": "#9198a1",
        "tile": "#161b24", "edge": "#2c3442", "ink": "#e8ecf4", "count": "#a3acbb", "cell": "#1f2633", "soft": "#5a3f12",
        "video": {"Easy": "#2ee6a0", "Medium": "#ffa116", "Hard": "#ff5a5f"},
        "plain": {"Easy": "#173a30", "Medium": "#40301a", "Hard": "#42232b"},
    },
}


# ---------- text and shapes ----------

def num(x):
    return f"{x:.2f}".rstrip("0").rstrip(".")


def known(s, font):
    glyphs = FONTS[font]["glyphs"]
    return "".join(c if c in glyphs else "?" for c in s)


def advances(s, font):
    """How far each letter moves the pen, in thousandths of the font size."""
    glyphs, kern = FONTS[font]["glyphs"], FONTS[font]["kern"]
    return [glyphs[c][0] + kern.get(s[i:i + 2], 0) for i, c in enumerate(s)]


def text_width(s, size, font="sans"):
    return sum(advances(known(s, font), font)) * size / 1000


def text(s, x, y, size, fill, font="sans", anchor="start"):
    s = known(s, font)
    k = size / 1000
    x -= {"start": 0, "middle": 0.5, "end": 1}[anchor] * text_width(s, size, font)
    out, pen = [], 0
    for c, step in zip(s, advances(s, font)):
        shape = FONTS[font]["glyphs"][c][1]
        if shape:
            out.append(f'<path transform="translate({num(pen)})" d="{shape}"/>')
        pen += step
    return f'<g transform="translate({num(x)} {num(y)}) scale({k:g})" fill="{fill}">{"".join(out)}</g>'


def box(x, y, w, h, r, fill, stroke, width=1.6):
    return (f'<rect x="{num(x)}" y="{num(y)}" width="{num(w)}" height="{num(h)}" rx="{num(r)}" '
            f'fill="{fill}" stroke="{stroke}" stroke-width="{width}"/>')


def line(d, stroke, width=1.8):
    return f'<path d="{d}" fill="none" stroke="{stroke}" stroke-width="{width}" stroke-linecap="round" stroke-linejoin="round"/>'


def svg(w, h, body):
    return f'<svg xmlns="http://www.w3.org/2000/svg" width="{num(w)}" height="{num(h)}" viewBox="0 0 {num(w)} {num(h)}">\n{body}\n</svg>\n'


# ---------- buttons ----------

def button(label, main=False):
    """Dark or amber in both themes, like the banner above them."""
    w, h, size = 275, 54, 17
    fill, edge, ink = (AMBER, AMBER, "#1c1200") if main else ("#10172a", "#38425e", "#f2f5ff")
    gap = 24 if main else 0
    x = (w - text_width(label, size) - gap) / 2
    play = f'<path d="M{num(x)} 19L{num(x + 14)} 27L{num(x)} 35Z" fill="{ink}"/>' if main else ""
    body = box(.5, .5, w - 1, h - 1, 12, fill, edge, 1) + play + text(label, x + gap, 33, size, ink)
    return svg(w, h + 8, f'<g transform="translate(0 4)">{body}</g>')  # clear space, for when they stack on a phone


# ---------- the problem map ----------

def problem_map(squares, theme, small=False):
    """One square per problem, in number order: squares = [(difficulty, has a video)]."""
    c = THEMES[theme]
    w, columns = (324, 27) if small else (828, 52)
    step = (w + 3) / columns
    side = step - 3
    groups, counts = {}, dict.fromkeys(c["video"], 0)
    for i, (difficulty, video) in enumerate(squares):
        x, y = (i % columns) * step + 1, (i // columns) * step + 1
        counts[difficulty] += 1
        groups.setdefault(c["video" if video else "plain"][difficulty], []).append(
            f"M{num(x)} {num(y)}h{num(side - 2)}v{num(side - 2)}h-{num(side - 2)}z")
    body = [f'<path d="{"".join(d)}" fill="{color}" stroke="{color}" stroke-width="2" stroke-linejoin="round"/>'
            for color, d in sorted(groups.items())]
    rows = -(-len(squares) // columns)
    size = 12 if small else 14
    y = rows * step + (22 if small else 28)
    x = 0
    for difficulty, n in counts.items():
        body.append(box(x + .5, y - 11, 12, 12, 3, c["video"][difficulty], c["video"][difficulty], 1))
        body.append(text(difficulty, x + 20, y, size, c["muted"], "mono"))
        x += 20 + text_width(difficulty + " ", size, "mono")
        body.append(text(str(n), x, y, size, c["text"], "monobold"))
        x += text_width(str(n), size, "monobold") + (14 if small else 22)
    note = "One square per problem. Bright: has a video."
    if small:
        y += 22
        body.append(text(note, 0, y, 12, c["muted"], "mono"))
    else:
        body.append(text(note, w, y, size, c["muted"], "mono", "end"))
    return svg(w, y + 6, "\n".join(body))


# ---------- topic tiles ----------

def cell(c, x, y, label="", hot=False, w=20, h=20, fill=None):
    out = box(x, y, w, h, 4, AMBER if hot else fill or c["cell"], c["ink"])
    return out + (text(label, x + w / 2, y + h / 2 + 4.4, 12, ON_AMBER if hot else c["ink"], "monobold", "middle") if label else "")


def row(c, values, hot, y=22):
    return "".join(cell(c, i * 24, y, v, i in hot) for i, v in enumerate(values))


def dots(c, points, edges, hot, r):
    out = "".join(line("M{} {}L{} {}".format(*points[a], *points[b]), AMBER if on else c["ink"], 3.3 if on else 1.8) for a, b, on in edges)
    return out + "".join(f'<circle cx="{x}" cy="{y}" r="{r}" fill="{AMBER if i in hot else c["cell"]}" stroke="{c["ink"]}" stroke-width="1.8"/>'
                         for i, (x, y) in enumerate(points))


def bars(c, items, r=4):
    return "".join(box(x, y, w, h, r, {"hot": AMBER, "soft": c["soft"], "": c["cell"]}[kind], c["ink"]) for x, y, w, h, kind in items)


def dynamic_programming(c):
    soft = {(5, 2), (6, 1), (5, 1)}
    return "".join(cell(c, i * 24, j * 22, hot=(i, j) == (6, 2), h=18, fill=c["soft"] if (i, j) in soft else None) for j in range(3) for i in range(7))


def graphs(c):
    return dots(c, [(12, 32), (56, 10), (60, 52), (108, 30), (152, 12), (154, 52)],
                [(0, 1, 0), (1, 2, 0), (1, 3, 0), (3, 4, 0), (0, 2, 1), (2, 3, 1), (3, 5, 1)], {0, 2, 3, 5}, 9)


def trees(c):
    return dots(c, [(84, 9), (44, 32), (124, 32), (22, 55), (66, 55), (104, 55), (146, 55)],
                [(0, 1, 1), (0, 2, 0), (1, 3, 0), (1, 4, 1), (2, 5, 0), (2, 6, 0)], {0, 1, 4}, 8)


def greedy(c):
    return bars(c, [(2, 4, 46, 11, "hot"), (24, 20, 70, 11, ""), (56, 4, 44, 11, "hot"), (76, 36, 84, 11, ""), (108, 4, 56, 11, "hot"), (10, 52, 120, 11, "")], 5.5)


def heap(c):
    return "".join(cell(c, x, y, v, y == 0, 26, 18) for x, y, v in
                   ((71, 0, "1"), (38, 22, "3"), (104, 22, "2"), (8, 44, "7"), (50, 44, "4"), (92, 44, "5"), (134, 44, "9")))


def stack(c):
    return bars(c, [(42, 50, 84, 12, ""), (42, 34, 84, 12, ""), (42, 18, 84, 12, ""), (68, 0, 84, 12, "hot")])


def binary_search(c):
    return bars(c, [(2, 2, 164, 12, ""), (84, 18, 82, 12, ""), (84, 34, 40, 12, "soft"), (104, 50, 20, 12, "hot")])


def hash_table(c):
    wires = line("M38 10L118 32", c["ink"], 1.6) + line("M38 54L118 54", c["ink"], 1.6) + line("M38 32L118 10", AMBER, 3)
    keys = "".join(cell(c, 12, y, k, k == "b", 26, 18) for y, k in ((1, "a"), (23, "b"), (45, "c")))
    return wires + keys + "".join(cell(c, 118, y, hot=y == 1, w=40, h=18) for y in (1, 23, 45))


def sliding_window(c):
    shift = [0, 0, 6, 6, 6, 12, 12]
    cells = "".join(cell(c, i * 22 + shift[i], 22, v, 2 <= i <= 4) for i, v in enumerate("2715328"))
    return cells + box(45, 16, 74, 32, 8, "none", c["ink"], 3) + line("M128 8L151 8M145 3L151 8L145 13", c["ink"], 2.4)


def two_pointers(c):
    marks = "".join(f'<path d="M{x - 6} 6H{x + 6}L{x} 16Z" fill="{c["ink"]}"/>' for x in (10, 154))
    return row(c, "1345689", {0, 6}, 24) + marks + line("M26 10L56 10M51 5L56 10L51 15M138 10L108 10M113 5L108 10L113 15", c["ink"], 2)


def arrays(c):
    return row(c, "4918602", {3}, 14) + "".join(text(str(i), 10 + i * 24, 50, 11, c["count"], "mono", "middle") for i in range(7))


def prefix_sum(c):
    return bars(c, [(i * 24, 62 - h, 20, h, "hot" if i == 6 else "soft" if i > 3 else "") for i, h in enumerate((8, 16, 22, 34, 40, 52, 61))], 3)


def all_problems(c):
    return "".join(box(i * 12, 4 + j * 12, 9, 9, 2, AMBER if (i * 7 + j * 3) % 5 == 0 else c["soft"] if (i + j) % 3 else c["cell"], c["ink"], 1)
                   for j in range(5) for i in range(14))


def study_lists(c):
    out = ""
    for y, end, done in ((2, 150, True), (25, 118, True), (48, 136, False)):
        out += box(4, y, 14, 14, 4, AMBER if done else c["cell"], c["ink"]) + line(f"M28 {y + 7}L{end} {y + 7}", c["ink"], 2.4)
        out += line(f"M7.5 {y + 7}L10 {y + 10}L14.5 {y + 4}", ON_AMBER, 2) if done else ""
    return out


PICTURES = {
    "Dynamic Programming": dynamic_programming,
    "Trees": trees,
    "Graphs and Grids": graphs,
    "Sliding Window": sliding_window,
    "Binary Search": binary_search,
    "Stack": stack,
    "Heap and Ordered Data": heap,
    "Two Pointers": two_pointers,
    "Greedy": greedy,
    "Prefix Sum": prefix_sum,
    "Hash Table": hash_table,
    "Math and Bits": lambda c: row(c, "1011001", {0, 2, 3, 6}),
    "Strings": lambda c: row(c, "abcbcad", {1, 2, 3}),
    "Arrays": arrays,
    "All problems": all_problems,
    "Study lists": study_lists,
}


def tile(name, count, theme):
    c = THEMES[theme]
    picture = PICTURES.get(name, all_problems)(c)
    body = [box(.5, .5, 204, 137, 12, c["tile"], c["edge"], 1), f'<g transform="translate(18 20)">{picture}</g>',
            text(name, 16, 121, 13.5, c["ink"]), text(str(count), 190, 121, 13.5, c["count"], anchor="end")]
    return svg(205, 138, "\n".join(body))
