# Design: restructure for YouTube viewers

Status: merged to `main`, 2026-12-31.

## Why

Most visitors arrive from a video description, which links to one problem's
folder. Today they find three bare files there, and a front page that does not
mention the videos. This change makes both pages useful to that visitor, and
keeps every older solution.

## What changes

    LeetCode/
    ├── README.md                 latest videos, topics, link to all problems
    ├── Problems/
    │   ├── README.md             index of every problem
    │   └── #0002. Add Two Numbers/
    │       ├── README.md
    │       ├── #0002. Add Two Numbers.cpp / .java / .py
    │       └── old/
    │           └── #0002 Add Two Numbers.cpp
    ├── Lists/                    topic and Amazon lists, as linked pages
    └── tools/                    the script and data that build the pages

| Now | After |
|---|---|
| 113 problem folders | the same 113 names; 5 gain an `old/` (2, 3, 4, 1202, 1614) |
| 337 loose files, 330 problems | all in `old/` folders; 325 new problem folders |
| 438 problems | 438 folders, each with a README |

## Rules

1. **The 113 existing folder names do not change.** Video descriptions link to them.
2. **Older solutions keep their filename and every byte.** They are moved with
   `git mv`, in a commit of their own, so `git log --follow` still works.
3. **Older solutions always go in `old/`,** even when they are the only ones. The
   video pipeline writes `#NNNN. Title.cpp` in the folder itself, and would
   overwrite an older file of the same name there.
4. **New folders use LeetCode's current title,** the name the pipeline would use.
   Five differ from the old filename:

   | Old filename | New folder |
   |---|---|
   | `#0017 Letter Combinations Of a Phone Number` | `#0017. Letter Combinations of a Phone Number` |
   | `#0167 Two Sum II - Input array is sorted` | `#0167. Two Sum II - Input Array Is Sorted` |
   | `#0561 Array Partition I` | `#0561. Array Partition` |
   | `#1460 Make Two Arrays Equal by Reversing Sub-arrays` | `#1460. Make Two Arrays Equal by Reversing Subarrays` |
   | `#1529 Bulb Switcher IV` | `#1529. Minimum Suffix Flips` |

5. **Only public videos are linked.** Private drafts are not even in the data file.
6. **No LeetCode problem text is copied.** Pages link to the problem instead.

## The pages

**Problem with a video**

    # 2262. Total Appeal of A String
    Hard · <topics> · LeetCode ↗
    [cover image, opens the full explainer]
    ▶ Full explainer · ▶ Short
    <the idea in one or two sentences>
    | Approach | Time | Space |        brute force → optimal
    Code: C++ · Java · Python
    Key insights
    Older solution: old/…              only when there is one
    ← All problems · YouTube channel

With only a Short public, the Short takes the cover's place. With nothing public,
the video block is left out.

The page says whether the files hold every approach or only the last one: 36 of the
older pipeline files hold only the last.

**Problem with only an older solution:** title, difficulty, topics, LeetCode link,
and a direct link to each older file. No complexity is claimed, because none has
been checked. The page uses the right LeetCode link even where the old file's
header has the wrong one (31, 152, 394).

**Main README** (redesigned 2026-12-31, picked by the owner from three drawn options), top
to bottom: the banner; buttons for YouTube, all problems and the study lists; the
problem map, one square per problem in number order, coloured by difficulty and
brighter where there is a video; a tile per topic; this month's LeetCode dailies in a
collapsible section.

- Two problems have a public video but no code here (1401, 3498), so they are on the
  topic pages and not in the map.
- GitHub removes styling from a README, so everything but text and tables is an image.
  Each has a light and a dark version and GitHub shows the one that matches the
  reader's theme; a README cannot have a switch. Phones get their own sizes.
- The month is the one of the newest daily in `dailies.json`, not the calendar's, so it
  resets with the first daily of a month and is never empty.

**Topics:** one page per tile, listing the topic's problems with a video, each problem
listed once.

**Problems/README.md:** number, title, difficulty, topics, languages and video, in
number order.

**Lists:** each `.txt` becomes a page with the same headings, entries, order and source links,
and a link to the solution where this repo has one. `Card #9 Graphs` is a copy of
the Hash Table card, so it is dropped; `Graph Problems Solved` is the graph list.
The two long Amazon `.java` files move unchanged.

## How the pages are built

`python3 tools/build_readmes.py` writes every README. It needs only Python and no
network. `--check` reports a stale page, a broken link or a folder with no data.

- `tools/problems.json`: title, difficulty, topics and link for all of them; idea,
  approaches, complexity and insights for the ones with a video or newer code. Copied once from the
  video pipeline, because 43 of the solution files do not carry it in a
  readable header.
- `tools/videos.json`: public videos only. At the build: 88 problems, 71 with a full explainer.
- A folder that is not in `problems.json` yet is read from its file header, or
  reported by name if that fails.

- `tools/dailies.json`: which problem was LeetCode's daily on which date, since
  2026-11-14. Every date is kept; the home page shows one month.
- `tools/draw.py` draws the home page's pictures into `assets/` as SVG, so their numbers
  stay right. `tools/glyphs.json` holds the letter shapes (Inter and JetBrains Mono, SIL
  Open Font License), because an image in a README cannot load a font.
- `assets/banner.png` (with the photo) and `banner-small.png` (phones, no photo) are made by hand and
  carry no number that could go out of date.

Covers are YouTube's own images, so they are not stored here.

## Approaches considered

| Older solutions | |
|---|---|
| **`old/` in each folder (chosen)** | safe from the pipeline, and works for Java, Kotlin and SQL |
| Appended to one `.cpp` with a comment | the next export of that problem erases them, and 7 files are not C++ |

| Building the pages | |
|---|---|
| **A script in this repo (chosen)** | works before the Remotion repo changes, and it can call the script later |
| A command in the Remotion repo | that repo is to stay untouched for now |
| By hand | 438 pages would go stale |

## Doing it safely

- Work happens in a separate copy, `LeetCode-restructure`, on the branch
  `restructure`. The daily export keeps using the main checkout as it is.
- Two commits: the moves alone, then the pages, lists and script.
- Before it is offered for merging: all 337 older files are byte-identical, all 113
  folder names are present, every link between pages opens, and no private video
  appears.
- The branch is pushed, so the pages can be looked at on GitHub, only with the
  owner's OK. Merging to `main` is a second OK, at a time when the daily is not
  running, with any new daily problems brought in first.

## Not in this change

- **The Remotion repo.** Done separately, the same day: its daily run now updates the
  two data files, runs the script and pushes, so a new problem gets its README and a
  video appears here once it is public.
- **A licence.** The Amazon `.java` files and some notes pasted into older solutions
  look like other people's work; that needs a decision first.
- **Fixing or reformatting older code.**

## For the owner to paste into GitHub's About box

- Description: `LeetCode solutions in C++, Java and Python, from brute force to
  optimal, with video explanations`
- Website: `https://www.youtube.com/@skystone1000`
- Topics: `leetcode` `algorithms` `data-structures` `dynamic-programming`
  `coding-interviews` `cpp` `java` `python`
