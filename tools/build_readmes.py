#!/usr/bin/env python3
"""Build every README in this repo, and the pages in Lists/.

    python3 tools/build_readmes.py           write the pages
    python3 tools/build_readmes.py --check   change nothing; exit 1 if a page is
                                             stale, a link is broken or data is missing

Needs only Python 3, no network. The data is in tools/:
    problems.json  title, difficulty and topics; for newer problems also the idea,
                   approaches and insights
    videos.json    public videos only
    lists.json     the study lists
A new problem folder that is not in problems.json is read from its file header.
"""
import json
import os
import re
import sys
from collections import defaultdict
from urllib.parse import quote, unquote

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PROBLEMS = os.path.join(ROOT, "Problems")
CHANNEL = "https://www.youtube.com/@skystone1000"
LANGUAGES = {".cpp": "C++", ".java": "Java", ".py": "Python", ".kt": "Kotlin", ".sql": "SQL"}
DOTS = {"Easy": "🟢", "Medium": "🟡", "Hard": "🔴"}

# README sections. A problem goes in the first one that matches its topics, so
# the more specific topics come first.
SECTIONS = [
    ("Dynamic Programming", {"Dynamic Programming", "Memoization"}),
    ("Trees", {"Tree", "Binary Tree", "Binary Search Tree"}),
    ("Graphs and Grids", {"Graph Theory", "Union-Find", "Topological Sort", "Breadth-First Search", "Depth-First Search", "Shortest Path"}),
    ("Sliding Window", {"Sliding Window"}),
    ("Binary Search", {"Binary Search"}),
    ("Stack", {"Stack", "Monotonic Stack"}),
    ("Heap and Ordered Data", {"Heap (Priority Queue)", "Segment Tree", "Binary Indexed Tree", "Ordered Set"}),
    ("Two Pointers", {"Two Pointers"}),
    ("Greedy", {"Greedy"}),
    ("Prefix Sum", {"Prefix Sum"}),
    ("Hash Table", {"Hash Table"}),
    ("Math and Bits", {"Math", "Bit Manipulation", "Number Theory", "Combinatorics", "Geometry"}),
    ("Strings", {"String"}),
    ("Arrays", {"Array"}),
]


def load(name):
    with open(os.path.join(ROOT, "tools", name), encoding="utf-8") as f:
        return json.load(f)


# ---------- small helpers ----------

def md(text):
    """Escape plain text for Markdown. Text already in `backticks` stays code."""
    parts = text.split("`")
    if len(parts) % 2 == 0:  # an unpaired backtick
        parts = [text.replace("`", "'")]
    for i in range(0, len(parts), 2):
        parts[i] = re.sub(r"([\\*_\[\]<>|~])", r"\\\1", parts[i])
    return "`".join(parts)


def code(text):
    return "`" + text.replace("|", "\\|") + "`"


def link(label, *path):
    return f"[{label}]({'/'.join(quote(p, safe='') if p != '..' else p for p in path)})"


def leetcode(p):
    return f"https://leetcode.com/problems/{p['slug']}/"


def watch(video):
    return f"https://youtu.be/{video['id']}"


def cover(video):
    return f"https://i.ytimg.com/vi/{video['id']}/maxresdefault.jpg"


def level(p):
    return f"{DOTS[p['difficulty']]}&nbsp;{p['difficulty']}"  # keep the dot beside the word


def video_links(v, sep=" · "):
    names = (("explainer", "Explainer"), ("short", "Short"))
    return sep.join(f"[▶ {name}]({watch(v[key])})" for key, name in names if key in v)


# ---------- reading the repo ----------

def read_header(path):
    """Problem data from the comment header the newer solution files carry."""
    with open(path, encoding="utf-8") as f:
        lines = [re.sub(r"^#\s?", "", l.strip()) for l in f if l.startswith("#")]
    text = " ".join(lines)
    head = re.search(r"\d+\. (.+?) Difficulty\s*:\s*(\w+)\s+Tags\s*:\s*(.+?)\s+URL\s*:\s*\S*/problems/([\w-]+)", text)
    if not head:
        return None
    title, difficulty, tags, slug = head.groups()
    p = {"title": title, "slug": slug, "difficulty": difficulty, "topics": re.split(r",\s*", tags)}
    found = re.findall(r"Approach \d+ of \d+: (.+?) Time: (.+?) Space: (.+?) -{5,}", text)
    if found:
        p["approaches"] = [{"name": n.replace(" (optimal)", ""), "time": t, "space": s} for n, t, s in found]
    return p


def scan(problems, errors):
    """Every problem folder: {number: {folder, new files, old files}}. Adds missing data."""
    folders = {}
    for name in sorted(os.listdir(PROBLEMS)):
        path = os.path.join(PROBLEMS, name)
        m = re.match(r"#(\d{4,})\. ", name)
        if not os.path.isdir(path):
            if name not in ("README.md", ".DS_Store"):
                errors.append(f"Problems/{name}: a loose file; it belongs in its problem's old/ folder")
            continue
        if not m:
            errors.append(f"Problems/{name}: not named '#NNNN. Title'")
            continue
        number = int(m.group(1))
        if number in folders:
            errors.append(f"Problems/{name}: a second folder for {number}")
            continue
        order = list(LANGUAGES)
        rank = lambda f: (order.index(os.path.splitext(f)[1]), f)
        source = lambda d: sorted((f for f in os.listdir(d) if os.path.splitext(f)[1] in LANGUAGES), key=rank)
        old = os.path.join(path, "old")
        entry = {"folder": name, "new": source(path), "old": source(old) if os.path.isdir(old) else []}
        if not entry["new"] and not entry["old"]:
            errors.append(f"Problems/{name}: no solution in it")
        if number not in problems:
            py = next((f for f in entry["new"] if f.endswith(".py")), None)
            p = read_header(os.path.join(path, py)) if py else None
            if not p:
                errors.append(f"Problems/{name}: not in problems.json, and its header could not be read")
                continue
            problems[number] = p
        folders[number] = entry
    return folders


def has_every_approach(entry):
    """Newer files label each approach; a file without labels holds only the last one."""
    with open(os.path.join(PROBLEMS, entry["folder"], entry["new"][0]), encoding="utf-8") as f:
        return bool(re.search(r"Approach \d+ of \d+", f.read()))


# ---------- pages ----------

def problem_page(number, p, entry, v):
    out = [f"# {number}. {md(p['title'])}", ""]
    out += [" · ".join([f"**{level(p)}**", *map(md, p["topics"]), f"[LeetCode ↗]({leetcode(p)})"]), ""]
    if v:
        main = v.get("explainer") or v["short"]
        what = "full explainer" if "explainer" in v else "Short"
        alt = p["title"].replace('"', "&quot;")
        out += [f'<a href="{watch(main)}"><img src="{cover(main)}" alt="Watch the {what}: {alt}" width="560"></a>', ""]
        labels = []
        if "explainer" in v:
            labels.append(f"**[▶ Watch the full explainer]({watch(v['explainer'])})**")
        if "short" in v:
            labels.append(f"**[▶ Watch the Short]({watch(v['short'])})**")
        out += [" · ".join(labels), ""]
    if "idea" in p:
        out += ["## The problem in short", "", md(p["idea"]), ""]
    if entry["new"]:
        out += ["## Code", "", " · ".join(f"**{link(LANGUAGES[os.path.splitext(f)[1]], f)}**" for f in entry["new"]), ""]
    if "approaches" in p:
        many = len(p["approaches"]) > 1
        out += ["## Approaches" + (", brute force to optimal" if many else ""), "", "| | Approach | Time | Space |", "|---|---|---|---|"]
        out += [f"| {i} | {md(a['name'])} | {code(a['time'])} | {code(a['space'])} |" for i, a in enumerate(p["approaches"], 1)]
        out.append("")
        if entry["new"] and many:
            if has_every_approach(entry):
                out += ["Each file has every approach, in this order.", ""]
            else:
                out += [f"The code here is the last one, **{md(p['approaches'][-1]['name'])}**.", ""]
        if not entry["new"] and entry["old"]:
            out += ["These are the approaches in the video. The code here is my older solution, below.", ""]
    if "insights" in p:
        out += ["## Key insights", "", *[f"- {md(t)}" for t in p["insights"]], ""]
    if entry["old"]:
        out += ["## Older solution" + ("s" if len(entry["old"]) > 1 else ""), ""]
        out += ["Solved before the videos, and kept as it was." if entry["new"] or v else "From my earlier practice, kept as it was.", ""]
        out += [f"- {link(md(f), 'old', f)} ({LANGUAGES[os.path.splitext(f)[1]]})" for f in entry["old"]]
        out.append("")
    out += ["---", "", f"[← All problems](../README.md) · [YouTube channel]({CHANNEL})", ""]
    return "\n".join(out)


def index_page(problems, folders, videos):
    out = ["# All problems", "", f"{len(folders)} problems, in number order. "
           "Open a problem for its code, approaches and video. [← Home](../README.md)", "",
           "| # | Problem | Difficulty | Topics | Code | Video |", "|---:|---|---|---|---|---|"]
    for n, entry in sorted(folders.items()):
        p = problems[n]
        langs = []
        for f in entry["new"] + entry["old"]:
            name = LANGUAGES[os.path.splitext(f)[1]]
            if name not in langs:
                langs.append(name)
        v = videos.get(n, {})
        main = v.get("explainer") or v.get("short")
        out.append(f"| {n} | {link(md(p['title']), entry['folder'], 'README.md')} | {level(p)} | {md(', '.join(p['topics'][:3]))} | "
                   f"{', '.join(langs)} | {f'[▶ Watch]({watch(main)})' if main else ''} |")
    return "\n".join(out) + "\n"


def home_page(problems, folders, videos, lists):
    newest = sorted((n for n in videos if "explainer" in videos[n]),
                    key=lambda n: (videos[n]["explainer"]["date"], n), reverse=True)[:3]
    title = lambda n: (link(md(problems[n]["title"]), "Problems", folders[n]["folder"], "README.md")
                       if n in folders else md(problems[n]["title"]))
    out = ["# LeetCode Solutions, Explained", "",
           "LeetCode problems solved in **C++, Java and Python**, from brute force to optimal, with a video for the newer ones.", "",
           f"**[▶ YouTube channel]({CHANNEL})** · **[All {len(folders)} problems](Problems/README.md)** · **[Study lists](Lists/README.md)**", "",
           "## Latest explainers", "", "<table>", "<tr>"]
    for n in newest:
        video, p = videos[n]["explainer"], problems[n]
        alt = p["title"].replace('"', "&quot;")
        out += ['<td width="33%" valign="top">', "",
                f'<a href="{watch(video)}"><img src="{cover(video)}" alt="Watch: {alt}"></a>', "",
                f"**{n}. {title(n)}**<br>{level(p)}", "", "</td>"]
    out += ["</tr>", "</table>", "", "## Problems with a video, by topic", "",
            f"{len(videos)} problems, each listed once. Open a topic to see them.", ""]
    groups = defaultdict(list)
    for n in sorted(videos):
        topics = set(problems[n]["topics"])
        groups[next((name for name, tags in SECTIONS if tags & topics), "More")].append(n)
    for name in sorted(groups, key=lambda g: (g == "More", -len(groups[g]), g)):
        out += ["<details>", f"<summary><b>{name}</b> ({len(groups[name])})</summary>", "",
                "| # | Problem | Difficulty | Video |", "|---:|---|---|---|"]
        out += [f"| {n} | {title(n)} | {level(problems[n])} | {video_links(videos[n])} |" for n in groups[name]]
        out += ["", "</details>", ""]
    counts = defaultdict(int)
    for n in folders:
        counts[problems[n]["difficulty"]] += 1
    out += ["## Everything else", "",
            f"- **[All {len(folders)} problems](Problems/README.md):** "
            + " · ".join(f"{DOTS[d]} {counts[d]} {d}" for d in DOTS),
            f"- **[Study lists](Lists/README.md):** {len(lists['lists'])} lists by topic and for Amazon interviews", "",
            "## What is in a problem folder", "", "```",
            "Problems/#0002. Add Two Numbers/",
            "├── README.md      the video, the approaches and their complexity",
            "├── *.cpp, *.java, *.py",
            "└── old/           my earlier solution, where there is one", "```", "",
            "The newer files can be pasted into LeetCode. Where a file has several approaches, paste one of them.", ""]
    return "\n".join(out)


def list_page(item, info, folders, videos):
    out = [f"# {md(item['title'])}", "", "[← Study lists](README.md)", ""]
    if item["sources"]:
        out += ["Source: " + " · ".join(f"<{u}>" for u in item["sources"]), ""]
    if "file" in item:
        out += [f"Java notes for this list: {link(md(item['file']), 'amazon', item['file'])}", ""]
    asked = any("text" in e or "links" in e for s in item["sections"] for e in s["entries"])
    for s in item["sections"]:
        if "heading" in s:
            out += [f"## {md(s['heading'])}", ""]
        out += (["| | Question | On LeetCode | Solution |", "|---|---|---|---|"] if asked
                else ["| | Problem | Difficulty | Solution |", "|---|---|---|---|"])
        for e in s["entries"]:
            ids = e.get("ids", [])
            names = [f"[{n}. {md(info[str(n)]['title'])}]({leetcode(info[str(n)])})" for n in ids]
            solved = []
            for n in ids:
                if n in folders:
                    solved.append(link(f"Solution {n}" if len(ids) > 1 else "Solution", "..", "Problems", folders[n]["folder"], "README.md")
                                  + (" ▶" if n in videos else ""))
            if asked:
                question = " ".join(filter(None, [md(e.get("text", "")), *[f"[link {i}]({u})" if len(e["links"]) > 1 else f"[link]({u})"
                                                                         for i, u in enumerate(e.get("links", []), 1)]]))
                cells = [question, "<br>".join(names), "<br>".join(solved)]
            else:
                cells = ["<br>".join(names), "<br>".join(level(info[str(n)]) for n in ids), "<br>".join(solved)]
            out.append(f"| {e['n']} | " + " | ".join(cells) + " |")
        out.append("")
    return "\n".join(out)


def lists_index(lists, folders):
    out = ["# Study lists", "", "Lists I have worked through, by topic and for Amazon interviews. [← Home](../README.md)", "",
           "| List | LeetCode problems | Solved here |", "|---|---:|---:|"]
    for item in lists["lists"]:
        ids = {n for s in item["sections"] for e in s["entries"] for n in e.get("ids", [])}
        out.append(f"| [{md(item['title'])}]({item['slug']}.md) | {len(ids)} | {len(ids & set(folders))} |")
    return "\n".join(out) + "\n\nIn a list, ▶ means the solution has a video.\n"


def build(errors):
    problems = {int(k): v for k, v in load("problems.json").items()}
    videos = {int(k): v for k, v in load("videos.json").items()}
    lists = load("lists.json")
    folders = scan(problems, errors)
    for n in sorted(set(videos) - set(problems)):
        errors.append(f"videos.json: {n} is not in problems.json")
        del videos[n]
    pages = {"README.md": home_page(problems, folders, videos, lists),
             "Problems/README.md": index_page(problems, folders, videos),
             "Lists/README.md": lists_index(lists, folders)}
    for n, entry in folders.items():
        pages[f"Problems/{entry['folder']}/README.md"] = problem_page(n, problems[n], entry, videos.get(n))
    for item in lists["lists"]:
        pages[f"Lists/{item['slug']}.md"] = list_page(item, lists["problems"], folders, videos)
    return pages


def broken_links(pages):
    for page, text in pages.items():
        for target in re.findall(r"\]\(([^)\s]+)\)", text):
            if "://" in target:
                continue
            path = os.path.normpath(os.path.join(os.path.dirname(page), unquote(target)))
            if path not in pages and not os.path.exists(os.path.join(ROOT, path)):
                yield f"{page}: broken link to {path}"


def main():
    check = "--check" in sys.argv[1:]
    errors = []
    pages = build(errors)
    errors += broken_links(pages)
    changed = []
    for page, text in pages.items():
        path = os.path.join(ROOT, page)
        current = open(path, encoding="utf-8").read() if os.path.exists(path) else None
        if current != text:
            changed.append(page)
            if not check:
                os.makedirs(os.path.dirname(path), exist_ok=True)
                with open(path, "w", encoding="utf-8") as f:
                    f.write(text)
    if check:
        errors += [f"{page}: out of date; run python3 tools/build_readmes.py" for page in changed]
    for e in errors:
        print(f"✗ {e}")
    print(f"{len(pages)} pages, {len(changed)} {'stale' if check else 'written'}, {len(errors)} problems found")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
