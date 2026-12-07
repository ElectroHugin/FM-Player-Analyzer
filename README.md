<div align="center">

<img src="docs/branding/banner.png" alt="FM Player Analyzer" width="100%">

### Stop guessing who should play. Know it.

The free desktop companion for **Football Manager 2024 and 2027** that turns your squad
and scouting exports into clear answers: your provably optimal Best XI, the hidden weak
spot in your team, the wonderkid worth signing and the tactic your squad was
built for.

[![Download for Windows](https://img.shields.io/badge/%E2%AC%87%20Download%20for%20Windows-free-6a1bf5?style=for-the-badge)](https://github.com/ElectroHugin/FM-Player-Analyzer/releases/latest)

[![Latest release](https://img.shields.io/github/v/release/ElectroHugin/FM-Player-Analyzer?label=latest%20version)](https://github.com/ElectroHugin/FM-Player-Analyzer/releases/latest)
[![Downloads](https://img.shields.io/github/downloads/ElectroHugin/FM-Player-Analyzer/total?label=downloads)](https://github.com/ElectroHugin/FM-Player-Analyzer/releases)
[![License: GPL v3](https://img.shields.io/badge/license-GPLv3-blue)](LICENSE)
![Platform](https://img.shields.io/badge/platform-Windows%2010%20%2F%2011-0078d4)
![Football Manager 2024 | 2027](https://img.shields.io/badge/Football%20Manager-2024%20%7C%202027-6f42c1)

**Playing FM27?** Just pick your save file: the analyzer reads the whole
database directly (read-only, no export needed) and picks up the new data every
time you save in the game. Exporting player lists with the free plugin
**[FM View Exporter](https://github.com/ElectroHugin/FM-View-Exporter)** works
too, but is slow for long lists.

**🇬🇧 English** · [🇩🇪 Deutsch](README.de.md)

[Why you'll want it](#-why-youll-want-it) ·
[Feature tour](#-feature-tour) ·
[Get started in 5 minutes](#-get-started-in-5-minutes) ·
[How the rating works](#-how-the-rating-works-dwrs) ·
[FAQ](#-faq)

<img src="docs/screenshots/en/dashboard.png" alt="FM Player Analyzer dashboard: positional strength of the squad on a pitch, squad value and player list" width="100%">

</div>

---

## 🔥 Why you'll want it

You know the feeling. 60 players in the squad, 8,000 on the scouting list, and
FM's star ratings tell you that half of them are "3½ stars". Who is *actually*
your best Inverted Wing-Back? Is the 17-year-old worth a first-team place? Did
you just spend €60M on the wrong position?

FM Player Analyzer answers that with **one honest number per player and role**
and builds everything else on top of it.

| You ask | The app answers |
|---|---|
| *"Who is my best player for this exact role?"* | A 0–100 role-fit score (**DWRS**) for every player in every role, colour-coded, sortable, comparable across positions. |
| *"What is my strongest eleven?"* | The mathematically optimal Best XI on a tactical pitch, for FM27 in and out of possession, plus B-team, youth, second team and squad depth for every absence. |
| *"Where do I really need to buy?"* | A signing advisor that tries the best players your budget affords in your squad and measures how much each one lifts the optimal XI — so you buy the ball-playing defender you lack, not yet another DM. |
| *"Which tactic suits this squad?"* | Every bundled tactic ranked by how well your players fill it. Ideal when you take over a new club. |
| *"Who should I sign?"* | Your whole scouting database ranked for the role you need, with filters for age, value, nationality and personality. |
| *"Is this kid a future star?"* | A talent score that combines current ability, years left to develop, mentality and personality. |
| *"What should he train?"* | The training methods that raise his rating for his role the most, in order. |
| *"Who do I register?"* | A squad-list assistant for league quotas (FM27: eleven leagues) and the Champions / Europa / Conference League. |

> 🧮 **The heart of it: a provably optimal Best XI.** The app doesn't guess, it
> solves exactly: no other line-up of your players has a stronger starting
> eleven, and of all equally strong ones you get the strongest B-team.
> [How it works ↓](#-your-provably-optimal-best-xi--the-heart-of-the-app)

**And it respects your time and your save:**

- 🆓 **Free and open source.** No ads, no account, no subscription.
- 🔌 **Fully offline.** The app never connects to the internet. Your data stays on your PC.
- 🛡️ **Your save game stays untouched.** The app reads exports or your FM27 save file, but never writes to it.
- ⚡ **Fast.** A native Windows app built for huge databases — an 11,000-player scouting export is imported and rated in a few seconds, and it stays smooth with 80,000+ players.
- 🎯 **No cheating.** It shows what you see in the game. Attributes you haven't fully scouted stay ranges like `12–15`, also when reading the FM27 save.

---

## 🎬 Feature tour

### 🏆 Your provably optimal Best XI — the heart of the app

Not the eleven highest numbers, but the eleven that make the strongest *team*.
Starting XI and B-team stand side by side on the pitch in your formation, every
player with his rating, his role and his agreed playing time. Double-click a
player for his profile, right-click for everything else.

<img src="docs/screenshots/en/best-xi.png" alt="Best XI page: the starting eleven in possession and out of possession side by side, each player with rating, role and his place in the other line-up" width="100%">

**Provably optimal, not a rule of thumb.** Most tools walk through the
formation slot by slot and hand each one its best player. That breaks as soon as
a player is the best option for two positions. This app works out the whole
line-up at once and guarantees:

1. **No stronger starting XI exists** among your players.
2. **The best B-team that XI allows.** A versatile centre-back who can also
   play defensive midfield starts where his absence from the B-team costs least.
3. **Your rules always hold:** only players who can really play a slot, optionally
   weighted by playing time and natural positions. A player you pin plays there.

**FM27: two line-ups, the same eleven.** In FM27 every tactic has a line-up in
possession and one out of possession. The analyzer finds the eleven players who
are strongest across both, and you decide how much possession counts. If a
player drops out, **squad depth** shows who comes in and how the others swap
places for it. No suitable cover? Right-click the slot to start a **bridge
search** in scouting: it finds players who can play both roles of that slot.

The youth XI and second-team XI are built the same way. Switch the competition at
the top and everything is rebuilt from the players registered for it.

<details>
<summary><b>How the maths works</b></summary>

<br>

Starting XI and B-team are an **assignment problem**: players on one side,
positions on the other, and the gain of "player X in position Y" is his rating
for that position's role (DWRS). Every player gets at most one position, every
position at most one player. For FM24 the analyzer solves this exactly with the
[Hungarian algorithm](https://en.wikipedia.org/wiki/Hungarian_algorithm)
(Kuhn–Munkres). For the two FM27 line-ups it becomes a minimum-cost flow: every
player gets one place in possession and one out of possession, and his value is
the weighted average of both roles.

As a finishing touch, equally suitable players on mirrored central slots can
swap to their manually preferred side, even with different roles. Footedness
does not decide this. In FM27 the selected eleven are then arranged across
both phases by preferred central sides first, then shorter total paths.
The configurable allowance is **0.1 DWRS points for the whole team** by default,
relative to its original assignment, for both raw and weighted totals. Set it
to zero to allow only ties. Pinned positions and the selected players stay fixed.
The displayed arrangement can therefore trade a small rating gain for shorter paths.

In FM27 the automatic line-up also keeps players on their flank between the two
phases: by default nobody switches from left to right, except wingers on the
attacking-midfield line (Settings → Squad and analysis → Automatic line-up:
Strict, Balanced, Free, or per line). Places set by right-click are not
restricted. When two line-ups are almost equal (up to 2 DWRS for the whole team
by default), the one with more players on their natural positions wins.

*A real case:* a step-by-step picker started a defender at centre-back,
although he was the better defensive midfielder, so the B-team had to field a
49% teenager in midfield. The exact method found the line-up in which **both**
teams are stronger.

<sub>Sources: H. W. Kuhn, *The Hungarian method for the assignment problem*,
Naval Research Logistics Quarterly 2 (1955), 83–97 · J. Munkres, *Algorithms
for the Assignment and Transportation Problems*, Journal of the SIAM 5 (1957),
32–38.</sub>

</details>

### Your FM27 save, directly and live

No export, no scrolling through lists: pick the `.fm` file of your career and
the analyzer reads your squad and every player in the database. Turn on
**Follow save live** under *Settings → Import* and it reads the newest file on
its own after every save in the game. **Attribute masking as in the game** (on
by default) shows exact values only for players you know well; everyone else comes with
attribute ranges, wider the less your scouts know. Switch it off for exact
values everywhere. Details are in
[docs/IMPORT-FM27.md](docs/IMPORT-FM27.md).

### Scout by role, not by reputation

Pick a role and get your own squad and your entire scouting list ranked for it.
Filter by age, value and personality, then read each player's strengths and
weaknesses *for that role* in plain language. In FM27 you switch the role lists
between **In possession** and **Out of possession**, and you choose which
columns the scouting table shows.

<img src="docs/screenshots/en/role-analysis.png" alt="Role coverage: players ranked by their rating as Advanced Centre-Back (IP), with strengths and weaknesses for that role" width="100%">

### Everything about one player on one page

All roles by rating (the roles of your tactic outlined in colour), talent
projection, a training recommendation for your own players, strengths and
weaknesses and the rating history. Right-click any player anywhere in the app to
open his profile, compare him, edit him or put him on the transfer, loan or
shortlist.

<img src="docs/screenshots/en/profile.png" alt="Player profile with top roles, training recommendation and strengths" width="100%">

### Head-to-head comparison

Up to five players side by side: radar charts for playing areas and for the
attributes that matter most, plus a colour-coded attribute table. Settles the
"who starts on Saturday" debate in seconds.

<img src="docs/screenshots/en/comparison.png" alt="Comparison of two players with radar charts and a colour-coded attribute table" width="100%">

### Find the tactic your squad was built for

The tactic comparison (Line-up → Tactic Comparison) rates your squad against every tactic at once — coverage
first (can you fill all eleven positions?), then strength per line. Click a
tactic to see how many suitable players you have for each slot. The bundled
tactics are rebuilt from the
[FM-Arena FM24 Hall of Fame](https://fm-arena.com/table/fm24-hall-of-fame/).
FM27 ships with two example tactics ("Control Press · 4-2-3-1" and "Counter
Surge · 3-4-2-1"), also as game files for FM27. Build your own tactics in the
tactic editor and share them with others as a file.

<img src="docs/screenshots/en/tactic-explorer.png" alt="Tactic Explorer ranking tactics by coverage and median rating per team part" width="100%">

### A training plan that follows the maths

For every player the app works out which training methods raise his rating for
his role the most — and takes his age into account, because pace is trained at
19, not at 29. One table for the first team, one for the second team.

<img src="docs/screenshots/en/training.png" alt="Training plan listing a training role and ordered training methods per player" width="100%">

### Never waste a registration slot again

Home-grown quotas are where good squads lose points. The assistant proposes a
squad list that is legal *and* full: 25 places, non-home-grown limit,
club-trained places, minimum goalkeepers, U21 and list B. It fills free
home-grown places with your best young players instead of leaving them empty,
and shows what the rules cost your starting eleven. With LaLiga, which sets a
wage budget and a minimum wage, you enter both right on the squad
list and the proposal sticks to them. Tick who you really
registered, save, and Best XI works with that list.

<img src="docs/screenshots/en/registration.png" alt="Registration assistant with quota counters and a goalkeeper table with checkboxes" width="100%">

### Watch your squad grow

Every import is a snapshot. The development page ranks your squad by what each
player gained over the last 5, 10 or 20 uploads, with a trend line per player.
It counts uploads, not calendar days; when you read in an FM27 save, every data
point carries its in-game date. Since 2.2.0 the analyzer also keeps a monthly
in-game history for your squad, the shortlist and scouted players: attributes,
average rating, value and wage, stored only when something changed. The player
profile shows it as a table; older seasons are condensed to their end-of-season
state (season start configurable). Click a player to see his roles, Ctrl-click several to compare them.
Recalculations after changed weights are factored out, so only real progress
counts.

<img src="docs/screenshots/en/development.png" alt="Development table with the rating change and a trend line per player next to the squad trend chart" width="100%">

### Make it yours

Dark and light mode, colour presets grouped by league, your own colours and
your club's logo in the header. If you have a graphics folder with crests and
portraits for FM, the analyzer can use it too (optional, off by default).

<img src="docs/screenshots/en/dashboard-light.png" alt="The dashboard in light mode" width="100%">

### And there is more

- **National-team mode** — its own dashboard, squad selection, matrix and Best XI, plus a call-up assistant that tells you who to invite and who to drop.
- **Squad Matrix** — every player against every role of a tactic in one colour-coded table. Under *Scouting* it adds talent, personality and attribute-threshold filters (e.g. Decisions ≥ 15 for an AM(C)), a free-agent search and a Δ to your best player in the chosen role; under *Squad* it shows your first team, second team or youth. CSV export on both.
- **Long-term injuries** — mark a player as out for months and Best XI plans without him: the squad is lined up optimally again, and a table shows slot by slot who takes over.
- **Gap analysis** — in the signing advisor's tab, collapsed: flags slots that drop off against the team and players pulled away from their best position or onto the wrong side.
- **Transfer targets** — the overview suggests the best player within your filters for every role of your tactic. Click the card to shortlist him, open his profile or compare him with your players in that role.
- **Transfers and loans** — suggests promising talents to loan out and surplus players to sell.
- **Your own tactics** — built-in editor, new tactics are available everywhere immediately. For FM24 you can add your own roles too; for FM27 every role of the game is already included.
- **One profile per save** — club, tactics, colours and settings belong to the save. Switch careers and everything switches with it.
- **Smart imports** — newgens keep their identity across exports, departures are detected, and new players get their roles assigned automatically.
- **Small things that matter** — global player search that finds "Müller" when you type "muller", back/forward navigation, English, German, French, Italian, Spanish, Russian and Simplified Chinese interface (Chinese translation contributed by the community).

---

## 🚀 Get started in 5 minutes

**1 · Install the app**

Download the latest `FMPlayerAnalyzer-…-Windows-x64-Setup.exe` from the
[Releases page](https://github.com/ElectroHugin/FM-Player-Analyzer/releases/latest)
and run it. The installer is not code-signed yet, so Windows may show a
SmartScreen notice: choose *More info → Run anyway*. A Linux AppImage is on the
same page.

**2 · Create a save**

On first start you create a save in the analyzer and pick the FM version
(*Football Manager 2027* is preselected).

**3 · Bring in your players**

- **FM27 (recommended): read your save.** Choose your save file when importing
  (`Documents\Sports Interactive\Football Manager 27\games\*.fm`). Best use a
  freshly saved file, not one the game is still writing. Then turn on
  *Settings → Import → Follow save live* and you never import by hand again.
  By default players you don't know well show attribute ranges (*attribute
  masking as in the game*); switch it off under *Settings → Import* for exact
  values everywhere.
- **FM27 with exports (alternative):** with the
  [FM View Exporter](https://github.com/ElectroHugin/FM-View-Exporter) plugin and
  my views (the installer can put them into your FM27 `views` folder) you press
  **F9** on a player list and import the CSV file. Fine for your squad or a
  shortlist; long lists take a while.
- **FM24:** export the list as HTML (*right-click → Print/Export → Web page
  (.html)*) with a view that contains the **UID** column, for example the
  [FM24 views by PlayingSquirrel](https://www.mediafire.com/file/ymf6xhw0bk4enjj/FM24_files.zip/file).

Roles and ratings are calculated automatically on import.

**4 · The welcome assistant**

As soon as the first players are in, a short assistant asks for your club, your
tactics and your colours. You can skip it and open it again any time under
*Help → Welcome assistant*.

**5 · Explore**

Start with **Line-up** (Best XI), then look at **Transfers → Signing Advisor**
and **Line-up → Tactic Comparison**. With a big scouting pool, **Scouting** shows
you who you should really be buying.

> **Tips**
> - In FM27, *Settings → Import → Follow save live* does the importing for you.
> - With exports: re-import whenever you like, once a month in game time is a good rhythm. The app updates known players and builds their rating history.
> - When you import your complete squad as an export, tick *"File is a complete squad export of my club"* and the app asks what happened to the players who are gone.
> - The installer can copy the FM27 example tactics into your FM27 `tactics` folder; later this is under *Settings → Import*.
> - Switch between English, German, French, Italian, Spanish, Russian and Simplified Chinese in the **Language** menu. Want the app in your language? See [TRANSLATING.md](desktop/translations/TRANSLATING.md).

---

## 🧠 How the rating works (DWRS)

**DWRS** — the *Dynamic Weighted Role Score* — is one number from 0 to 100 that
says how well a player fits a specific role. No black box: every weight is
visible and adjustable.

1. **Not all attributes are equal.** Following community research (notably
   [u/florin133's meta-attribute guide](https://www.reddit.com/r/footballmanagergames/comments/16fuksi/a_not_so_short_guide_to_meta_player_attributes/)),
   attributes are grouped into importance tiers. Pace and Acceleration weigh
   far more than Teamwork.
2. **The role decides what counts.** Attributes that are *key* for the role are
   boosted ×1.5, *preferred* ones ×1.2 — Passing and Vision matter more for a
   Ball-Playing Defender, Crossing and Dribbling for a Winger.
3. **Normalised to 0–100 %.** 0 % is a player with 1 everywhere, 100 % a player
   with 20 in everything that matters for the role. That makes scores
   comparable across roles and positions.

<details>
<summary><b>The full formula and the default weights</b></summary>

<br>

| Tier | Default weight | Examples |
|---|---|---|
| Extremely Important | 8.0 | Pace, Acceleration |
| Important | 4.0 | Jumping Reach, Anticipation, Balance, Agility, Concentration, Finishing |
| Good | 2.0 | Work Rate, Dribbling, Stamina, Strength, Passing, Determination, Vision |
| Decent | 1.0 | Long Shots, Marking, Decisions, First Touch |
| Almost Irrelevant | 0.2 | Off the Ball, Tackling, Teamwork, Composure, Technique, Positioning |

For the role being scored, every attribute is multiplied by its role factor
(key ×1.5, preferred ×1.2, otherwise ×1). Within each tier the app averages
these values and multiplies by the tier weight; the sum over all tiers is the
"absolute" score. It is then scaled between the same calculation for a player
with 1 in every attribute (0 %) and one with 20 in every attribute (100 %).

Goalkeepers have their own tiers and weights, derived from the season
statistics of 335 keepers: which attributes go with more goals prevented than
expected (xGP/90), even at the same overall level. This weighting predicts
goalkeeper performance clearly better than the previous one (correlation 0.58
instead of 0.43).

| Tier | Default weight | Attributes |
|---|---|---|
| Top Importance | 3.0 | Positioning, Aerial Reach, Handling |
| High Importance | 2.0 | Agility, Anticipation, Kicking |
| Medium Importance | 1.0 | Reflexes, Command of Area, Concentration, Throwing |
| Key | 0.5 | other key attributes of the role (e.g. Composure for a Sweeper Keeper) |
| Preferable | 0.25 | other preferred attributes of the role (e.g. Passing, Vision) |
| Other | 0.2 | Bravery, One vs One, Rushing Out |

This calculation is called **DWRS Classic** from 2.3.0 on and stays the FM24 default.

</details>

**Rating profiles (from 2.3.0).** Every save calculates with exactly one
profile, shown under **Settings → DWRS Rating**. Profiles can be edited, saved
as new, exported and imported; "Use for this save" recalculates once.

- **DWRS FM27 · harvestgreen22** (default for new FM27 saves): per-attribute
  curves from [harvestgreen22's FM27 attribute test](https://sortitoutsi.net/content/78219/fm27-attribute-test-tactical-understanding-training-system-preset-tactics-ai-reverse-engineering-engine-for-test), shown with one
  decimal. Provisional until the measurement is repeated with the full game.
  Background in [issue #17](https://github.com/ElectroHugin/FM-Player-Analyzer/issues/17).
- **Goalkeepers (FM27 profile):** their weights are our own analysis of FM27
  season statistics (goals prevented per shot on target), not part of
  harvestgreen22's measurements. Reflexes, Anticipation, Handling and Positioning
  count most; Punching, Eccentricity and Rushing Out are tendencies and do not
  count as skill. A 20 % goalkeeper role share only uses the attributes in which
  a goalkeeper role differs from the others.
- **Role share** (optional, 33 % in the FM27 profile): part of the rating comes
  from the role's key and preferable attributes. Without it many roles would be
  nearly identical, because the measurement rates attributes in general.
- **Missing attributes** no longer count as 0; they are left out. If more than
  30 % of the weight is missing, there is no rating.
- **Colours:** under **Settings → DWRS colouring**. "Original" (the rainbow
  scale) stays the default; there are more schemes such as "Rarity", and you can
  pick your own colours, thresholds (field and goalkeeper) and soft borders and
  save them as your own scheme.

Existing saves keep their numbers. Your own changed weights become the
personal profile "My weights".

---

## ❓ FAQ

**Is it really free?**
Yes. Open source under GPLv3, no ads, no paid tier.

**Can it damage my save game?**
No. Exports and the FM27 save file are only read, never changed. The app keeps
its own database in `%LOCALAPPDATA%\FM24PlayerAnalyzer`. Updating or
uninstalling the app leaves that folder alone.

**Is this cheating?**
Not with the default settings. The app uses only what the game shows you:
attributes of players you have not fully scouted stay ranges. With the FM27
save, *attribute masking as in the game* takes care of that. Hidden values
such as potential are never read. If you turn masking off, you see every player
with exact values. That is your call.

**The F9 export is slow and only handles small lists. Is there another way?**
Yes, in FM27 read your save file instead: it brings in the whole database in
one go, no filtering needed. See [Get started](#-get-started-in-5-minutes),
step 3, and turn on *Settings → Import → Follow save live*.

**Why do many players from my FM27 save show ranges like 8-12?**
That's *attribute masking as in the game* (on by default): your squad, very
well-known and well-scouted players are exact, everyone else gets ranges, wider
the less your scouts know. Switch it off under *Settings → Import* and read the
save again for exact values everywhere. (Before 2.3.0, masking left unscouted
players out completely.)

**Which Football Manager versions are supported?**
Football Manager 2024 and Football Manager 2027 (since version 2.0.0, the save
file since 2.1.0). The import layout is defined per game version, so other
versions can be added.

**Mac or Linux?**
Windows 10 / 11 (64-bit), plus a Linux AppImage on the releases page. No macOS.

**I play in a league that is not listed in the registration rules.**
Choose *Default (no restriction)*. For FM24 the Premier League is modelled; for
FM27 eleven leagues are (Bundesliga, Premier League, LaLiga, Serie A, Ligue 1,
Liga Portugal, Swiss Super League, Austrian Bundesliga, Russian Premier Liga,
Ukrainian Premier League, Süper Lig, details in
[docs/REGISTRATION-FM27.md](docs/REGISTRATION-FM27.md)). The UEFA list works
with any league. Checked are squad size and players trained in the country and
at the club; limits for foreign or non-EU players are not.

**Want another league?** I cannot collect every league's rules myself. Please
[open an issue](https://github.com/ElectroHugin/FM-Player-Analyzer/issues/new)
with the league's name and country and a screenshot of its *Squad Selection
Rules* screen in FM.

**I used the older Streamlit version.**
A one-time migration wizard (Settings → Database → *Import legacy database*)
converts your old databases and settings.

---

<details>
<summary><b>📋 Export columns the app understands (Football Manager 2024)</b></summary>

<br>

Only **UID** and **Name** are required. Every other column improves the
ratings; a missing attribute is simply treated as unknown.

- **Identity & info:** `UID`, `Name`, `Age`, `Nat`, `2nd Nat`, `Club`,
  `Position`, `Personality`, `Media Handling`, `Preferred Foot`, `Left Foot`,
  `Right Foot`, `Height`, `Wage`, `Transfer Value`, `Av Rat`,
  `Agreed Playing Time`
- **Technical:** `Cor`, `Cro`, `Dri`, `Fin`, `Fir`, `Hea`, `Lon`, `Mar`,
  `Pas`, `Tck`, `Tec`
- **Mental:** `Agg`, `Ant`, `Bra`, `Cmp`, `Cnt`, `Dec`, `Det`, `Fla`, `Ldr`,
  `OtB`, `Pos`, `Tea`, `Vis`, `Wor`
- **Physical:** `Acc`, `Agi`, `Bal`, `Jum`, `Pac`, `Sta`, `Str`
- **Goalkeeping:** `1v1`, `Aer`, `Cmd`, `Han`, `Kic`, `Ref`, `TRO`, `Thr`

The mapping lives in
[`desktop/src/core/Constants.cpp`](desktop/src/core/Constants.cpp)
(`fm24AttributeMapping`).

</details>

<details>
<summary><b>🛠️ For developers: repository layout and building from source</b></summary>

<br>

| Directory | Implementation | Status |
|---|---|---|
| [`desktop/`](desktop/) | **C++ 20 / Qt 6 Widgets** — the native Windows app | Active |
| [`legacy/`](legacy/) | **Python / Streamlit** — the original web-UI version | Kept as behavioural reference |

Requirements: Visual Studio 2022 (C++, x64), CMake ≥ 3.28, Ninja and Qt 6.8 LTS
with the Qt Charts add-on.

```powershell
cd desktop
.\scripts\build.ps1 -Preset msvc-release -Test   # build + run tests
.\scripts\package.ps1                             # windeployqt + installer
```

See [`desktop/README.md`](desktop/README.md) for details. Ideas and the
technical backlog live in [`desktop/IDEAS.md`](desktop/IDEAS.md) and
[`desktop/BACKLOG.md`](desktop/BACKLOG.md).

</details>

---

## 🙏 Standing on the shoulders of the FM community

- The meta-attribute weighting was inspired by the research of
  **[u/florin133](https://www.reddit.com/r/footballmanagergames/comments/16fuksi/a_not_so_short_guide_to_meta_player_attributes/)**.
- The FM24 export views are the work of
  **[PlayingSquirrel](https://x.com/playingsquirrel)**.
- The bundled tactics are replicated from the
  **[FM-Arena FM24 Hall of Fame](https://fm-arena.com/table/fm24-hall-of-fame/)** —
  full credit to their authors and the FM-Arena team.
- Early data-view ideas were inspired by the
  **[FM Client App](https://fm-client-app.vercel.app/)**.

Found a bug or have an idea?
[Open an issue](https://github.com/ElectroHugin/FM-Player-Analyzer/issues) — and
if the app helps your save, a ⭐ on GitHub helps others find it.

## Code signing

Signing of the Windows downloads has been applied for with SignPath
Foundation (free code signing provided by [SignPath.io](https://about.signpath.io/),
certificate by [SignPath Foundation](https://signpath.org/)). Until it is
approved the downloads are unsigned. Read the
[Code signing policy](CODE_SIGNING.md) for who builds and approves each
release and how your privacy is protected.

## License & disclaimer

Licensed under **GPLv3** — see [LICENSE](LICENSE).

This is an unofficial, fan-made tool and is not endorsed by or affiliated with
Sports Interactive or SEGA. *Football Manager*, the Football Manager logo and
Sports Interactive are trademarks of Sports Interactive Limited; SEGA and the
SEGA logo are trademarks of SEGA Corporation. All in-game data is the property
of Sports Interactive and/or SEGA. The screenshots show a fictional saved game.
The software is provided "as is", without warranty of any kind.
