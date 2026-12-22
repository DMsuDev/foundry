#!/usr/bin/env python3
# /// script
# requires-python = ">=3.10"
# dependencies = ["fonttools", "uharfbuzz"]
# ///
# ==============================================================================
#  FOUNDRY - README DEMO
# ==============================================================================
#  Description: Generates the animated terminal demo shown in README.md.
#
#  Usage:       uv run tools/readme_demo.py
#
#  Copyright (c) 2026 @DMsuDev. Licensed under the MIT License.
#  See LICENSE file in the project root for full license text.
# ==============================================================================
"""Writes docs/images/foundry-workbench.svg (desktop) and
docs/images/foundry-workbench-mobile.svg (narrow screens).

Text is stored as outlines, so the SVGs need no fonts. The two OFL fonts are
downloaded on each run. The program output in SCENES is written by hand:
compile a snippet and check its output before changing it.
"""

import io
import re
import urllib.request
from pathlib import Path

import uharfbuzz as hb
from fontTools.pens.boundsPen import BoundsPen
from fontTools.pens.svgPathPen import SVGPathPen
from fontTools.pens.transformPen import TransformPen
from fontTools.ttLib import TTFont

IMAGES = Path(__file__).resolve().parent.parent / "docs" / "images"
FONTS = "https://raw.githubusercontent.com/google/fonts/ba5b6e57f9ba58c967fbe54dafb5eaa12fcc77c9/ofl/"

# (tab, program, desktop code, mobile code, program output)
SCENES = [
    ("Scope Guard", "save", """\
void save(Database& db) {
    FOUNDRY_SCOPE_EXIT_NAMED(rollback) { db.revert(); };

    if (!db.write()) return;   // rollback runs here
    rollback.dismiss();        // success: keep the changes
}""", """\
void save(Database& db) {
    FOUNDRY_SCOPE_EXIT_NAMED(rollback) {
        db.revert();
    };
    // rollback runs here
    if (!db.write()) return;
    rollback.dismiss();
}""", ["write failed", "changes reverted"]),
    ("Result", "port", """\
Result<int, std::string> parse_int(const std::string& text);
Result<int, std::string> check_range(int port);

int port = parse_int("80a")    // not a number
    .and_then(check_range)     // skipped
    .value_or(8080);           // fallback""", """\
Result<int, std::string>
parse_int(const std::string& text);
Result<int, std::string>
check_range(int port);

// not a number: use the fallback
int port = parse_int("80a")
    .and_then(check_range)
    .value_or(8080);""", ["port: 8080"]),
    ("Flags", "perms", """\
enum class Perm : unsigned { Read = 1, Write = 2, Exec = 4 };
FOUNDRY_ENABLE_FLAGS(Perm)

auto perms = Perm::Read | Perm::Write;

perms.has(Perm::Write);        // no casts needed
perms.has(Perm::Exec);""", """\
enum class Perm : unsigned {
    Read = 1, Write = 2, Exec = 4
};
FOUNDRY_ENABLE_FLAGS(Perm)

auto perms = Perm::Read | Perm::Write;
perms.has(Perm::Write);
perms.has(Perm::Exec);""", ["write: true", "exec: false"]),
    ("SemVer", "semver", """\
auto rc = SemanticVersion::parse("2.4.0-rc.1");
auto stable = SemanticVersion::parse("2.4.0");

*rc < *stable;                 // a release candidate comes first
rc->at_least(2, 0, 0);""", """\
auto rc =
    SemanticVersion::parse("2.4.0-rc.1");
auto stable =
    SemanticVersion::parse("2.4.0");

// a release candidate comes first
*rc < *stable;
rc->at_least(2, 0, 0);""", ["rc < stable: true", "2.0.0 or newer: true"]),
]

SECONDS = 6  # per scene
SIZE = 14.5  # code font size
ADVANCE = SIZE * 0.6  # JetBrains Mono glyph width
LINE = 25
TOP = 96  # baseline of the first line
HEADER = 31.9  # baseline of the header text; centers the capitals of "Foundry" on the logo

COLORS = {
    "keyword": "#fb923c", "macro": "#fbbf24", "type": "#8fb3dc", "call": "#f1f5f9", "string": "#f5cfa0",
    "number": "#fbbf24", "comment": "#7d8ba0", "punct": "#a9b6c8", "word": "#dbe3ee",
}
KEYWORDS = {"void", "if", "return", "auto", "enum", "class", "unsigned", "int", "const"}
TYPES = {"Database", "Perm", "SemanticVersion", "Result", "std", "string"}
TOKEN = re.compile(
    r'(?P<comment>//.*)|(?P<string>"[^"]*")|(?P<word>[A-Za-z_]\w*)|(?P<number>\d+)|(?P<space>\s+)|(?P<punct>.)')

# The logo: the F and the mold it fits in, on a 256 unit canvas.
MARK_F = ("M72 32H184A40 40 0 0 1 224 72V77A3 3 0 0 1 221 80H105A13 13 0 0 0 92 93V111A13 13 0 0 0 105 124H161"
          "A3 3 0 0 1 164 127V165A3 3 0 0 1 161 168H105A13 13 0 0 0 92 181V221A3 3 0 0 1 89 224H72"
          "A40 40 0 0 1 32 184V72A40 40 0 0 1 72 32Z")
MARK_MOLD = ("M105 90H221A3 3 0 0 1 224 93V184A40 40 0 0 1 184 224H105A3 3 0 0 1 102 221V181A3 3 0 0 1 105 178H161"
             "A13 13 0 0 0 174 165V127A13 13 0 0 0 161 114H105A3 3 0 0 1 102 111V93A3 3 0 0 1 105 90Z")


def num(value):
    return f"{value:.1f}".rstrip("0").rstrip(".")


def fetch(path):
    with urllib.request.urlopen(FONTS + path, timeout=30) as response:
        return response.read()


class Label:
    """Outlines interface text in Space Grotesk, with kerning."""

    def __init__(self, data):
        self.glyphs = TTFont(io.BytesIO(data)).getGlyphSet(location={"wght": 500})
        self.names = TTFont(io.BytesIO(data)).getGlyphOrder()
        self.font = hb.Font(hb.Face(data))
        self.font.set_variations({"wght": 500})

    def outline(self, text, size, x, y):
        """Returns the path of text with its ink starting at x, and its right edge."""
        buffer = hb.Buffer()
        buffer.add_str(text)
        buffer.guess_segment_properties()
        hb.shape(self.font, buffer, {"kern": True, "liga": False})
        scale, pen, right, cursor = size / 1000, SVGPathPen(self.glyphs, ntos=num), x, None
        for info, position in zip(buffer.glyph_infos, buffer.glyph_positions):
            glyph = self.glyphs[self.names[info.codepoint]]
            bounds = BoundsPen(self.glyphs)
            glyph.draw(bounds)
            if cursor is None:
                cursor = x - bounds.bounds[0] * scale
            glyph.draw(TransformPen(pen, (scale, 0, 0, -scale, cursor, y)))
            if bounds.bounds:
                right = cursor + bounds.bounds[2] * scale
            cursor += position.x_advance * scale
        return pen.getCommands(), right


class Code:
    """Places JetBrains Mono glyphs, storing each outline once."""

    def __init__(self, data):
        font = TTFont(io.BytesIO(data))
        self.glyphs, self.cmap, self.used = font.getGlyphSet(location={"wght": 450}), font.getBestCmap(), {}

    def use(self, char):
        if char not in self.used:
            pen, scale = SVGPathPen(self.glyphs, ntos=num), SIZE / 1000
            self.glyphs[self.cmap[ord(char)]].draw(TransformPen(pen, (scale, 0, 0, -scale, 0, 0)))
            self.used[char] = (f"g{len(self.used)}", pen.getCommands())
        return self.used[char][0]

    def draw(self, runs, x, y):
        return "".join(
            f'<g fill="{color}">' + "".join(
                f'<use href="#{self.use(c)}" x="{num(x + (column + i) * ADVANCE)}" y="{num(y)}"/>'
                for i, c in enumerate(text) if c != " ") + "</g>"
            for color, column, text in runs)


def highlight(line):
    """Splits a line into (color, column, text) runs."""
    runs = []
    for match in TOKEN.finditer(line):
        text, kind = match.group(), match.lastgroup
        if kind == "space":
            continue
        if kind == "word":
            kind = ("keyword" if text in KEYWORDS else "macro" if text.startswith("FOUNDRY_")
                    else "type" if text in TYPES else "call" if line[match.end():match.end() + 1] == "(" else "word")
        if runs and runs[-1][0] == COLORS[kind] and runs[-1][1] + len(runs[-1][2]) == match.start():
            runs[-1][2] += text
        else:
            runs.append([COLORS[kind], match.start(), text])
    return runs


def render(label, mono, mobile):
    code = Code(mono)
    left, right = (24, 24) if mobile else (40, 34)
    width, height = (400, 422) if mobile else (800, 402)
    columns = int((width - left - 12) / ADVANCE)
    total, share = SECONDS * len(SCENES), 100 / len(SCENES)
    tab_widths = [label.outline(scene[0], 14.5, 0, 0)[1] for scene in SCENES]
    prompt = lambda y: (f'<path d="M{left} {y - 10}l5.5 5.5-5.5 5.5" fill="none" stroke="#fb7a24" stroke-width="2.4" '
                        'stroke-linecap="round" stroke-linejoin="round"/>')
    tabs, scenes = [], []
    for n, (name, program, desktop_code, mobile_code, output) in enumerate(SCENES):
        lines = (mobile_code if mobile else desktop_code).split("\n")
        assert max(map(len, lines)) <= columns, f"{program}: a line is longer than {columns} columns"
        # Desktop shows every tab; mobile only has room for the active one.
        tab_x = width - right - (tab_widths[n] if mobile else sum(tab_widths[n:]) + 30 * (len(SCENES) - 1 - n))
        tab = label.outline(name, 14.5, tab_x, HEADER)[0]
        if not mobile:
            tabs.append(f'<path fill="#8794a8" d="{tab}"/>')
        parts = [prompt(TOP) + code.draw([("#dbe3ee", 2, "cat"), ("#8fb3dc", 6, program + ".cpp")], left, TOP)]
        parts += [code.draw(highlight(line), left, TOP + LINE * (k + 1) + 4) for k, line in enumerate(lines)]
        y, command = TOP + LINE * (len(lines) + 1) + 16, "./" + program
        x, typed = left + 2 * ADVANCE, len(command) * ADVANCE
        parts.append(prompt(y) + code.draw([("#dbe3ee", 2, command)], left, y))
        # A cover the color of the background slides right to reveal the command.
        parts.append(
            f'<g class="ty" style="--w:{typed:.2f}px;animation-timing-function:steps({len(command)})">'
            f'<rect x="{x - 1:.1f}" y="{y - 15}" width="{typed + 12:.1f}" height="21" fill="#0f141b"/>'
            f'<rect class="cur" x="{x + 2:.1f}" y="{y - 12.5}" width="8" height="16" rx="2" fill="#fb7a24"/></g>')
        out_y = y + LINE + 3
        parts.append(
            f'<g class="out"><rect x="{left}" y="{out_y - 15}" width="3.5" height="{LINE * len(output) - 5}" rx="1.75" '
            'fill="url(#hot)"/>'
            + "".join(code.draw([("#ffd9b0", 2, line)], left, out_y + LINE * k) for k, line in enumerate(output)) + "</g>")
        # Negative delays start the loop inside the first scene, never on a blank frame.
        delay = n * SECONDS - total - 0.4 if n else -0.4
        bar = f'x="{tab_x:.1f}" y="50" width="{tab_widths[n]:.1f}" height="3" rx="1.5"'
        scenes.append(
            f'  <g class="s{"" if n else " first"}" style="--d:{delay:g}s">\n    <path fill="#f8fafc" d="{tab}"/>\n'
            f'    <rect {bar} fill="#30363d"/><rect class="bar" {bar} fill="url(#hotx)"/>\n    '
            + "\n    ".join(parts) + "\n  </g>")

    at = lambda fraction: f"{share * fraction:.2f}%"
    glyphs = "".join(f'<path id="{name}" d="{path}"/>' for name, path in code.used.values())
    brand = label.outline("Foundry", 17, left + 28, HEADER)[0]
    glow = 130 if mobile else 330  # must not reach the cover over the typed command
    frame = f'x="2" y="2" width="{width - 4}" height="{height - 4}" rx="20"'
    return f'''<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {width} {height}" role="img" aria-labelledby="t">
  <title id="t">Foundry terminal demo: Scope Guard, Result, Flags and SemanticVersion with their output</title>
  <defs>
    <linearGradient id="hot" x1="0" y1="0" x2="0" y2="1"><stop stop-color="#fbbf24"/><stop offset="1" stop-color="#f9651a"/></linearGradient>
    <linearGradient id="hotx"><stop stop-color="#fbbf24"/><stop offset="1" stop-color="#f9651a"/></linearGradient>
    <linearGradient id="edge" x1="0" y1="0" x2="0" y2="1"><stop stop-color="#475569"/><stop offset="1" stop-color="#252d38"/></linearGradient>
    <radialGradient id="heat"><stop stop-color="#f9651a" stop-opacity=".15"/><stop offset="1" stop-color="#f9651a" stop-opacity="0"/></radialGradient>
    <clipPath id="win"><rect {frame}/></clipPath>
    {glyphs}
  </defs>
  <style>
    .s {{ opacity: 0; animation: scene {total}s linear var(--d) infinite; }}
    .ty {{ transform: translateX(var(--w)); animation: type {total}s linear var(--d) infinite; }}
    .out {{ animation: out {total}s ease-out var(--d) infinite; }}
    .bar {{ transform-box: fill-box; transform-origin: left; animation: fill {total}s linear var(--d) infinite; }}
    .cur {{ animation: blink 1.1s step-end infinite; }}
    @keyframes scene {{ 0% {{ opacity: 0; }} {at(.05)}, {at(.95)} {{ opacity: 1; }} {at(1)}, 100% {{ opacity: 0; }} }}
    @keyframes type {{ 0%, {at(.22)} {{ transform: translateX(0); }} {at(.38)}, 100% {{ transform: translateX(var(--w)); }} }}
    @keyframes out {{ 0%, {at(.44)} {{ opacity: 0; }} {at(.5)}, 100% {{ opacity: 1; }} }}
    @keyframes fill {{ 0% {{ transform: scaleX(0); }} {at(.95)}, 100% {{ transform: scaleX(1); }} }}
    @keyframes blink {{ 50% {{ opacity: 0; }} }}
    @media (prefers-reduced-motion: reduce) {{ .s, .ty, .out, .bar, .cur {{ animation: none; }} .first {{ opacity: 1; }} }}
  </style>
  <g clip-path="url(#win)">
    <rect width="{width}" height="{height}" fill="#0f141b"/>
    <rect width="{width}" height="52" fill="#161d27"/>
    <rect y="51" width="{width}" height="1" fill="#252d38"/>
    <ellipse cx="{width - 90}" cy="{height}" rx="{glow}" ry="190" fill="url(#heat)"/>
  </g>
  <rect {frame} fill="none" stroke="url(#edge)" stroke-width="1.5"/>
  <g transform="translate({left - 5.5} 10.9) scale(.1172)"><path fill="url(#hot)" d="{MARK_F}"/><path fill="#64748b" d="{MARK_MOLD}"/></g>
  <path fill="#f1f5f9" d="{brand}"/>
{"".join(f"  {tab}{chr(10)}" for tab in tabs)}{chr(10).join(scenes)}
</svg>
'''


def main():
    strip = lambda code: re.sub(r"\s+", "", re.sub(r"//.*", "", code))
    for _, program, desktop_code, mobile_code, _ in SCENES:
        assert strip(desktop_code) == strip(mobile_code), f"{program}: desktop and mobile code differ"
    label = Label(fetch("spacegrotesk/SpaceGrotesk%5Bwght%5D.ttf"))
    mono = fetch("jetbrainsmono/JetBrainsMono%5Bwght%5D.ttf")
    for name, mobile in (("foundry-workbench.svg", False), ("foundry-workbench-mobile.svg", True)):
        (IMAGES / name).write_text(render(label, mono, mobile), encoding="utf-8", newline="\n")
        print("wrote", IMAGES / name)


if __name__ == "__main__":
    main()
