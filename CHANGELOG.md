# Changelog

## Unreleased

## 2.3.3 – 2026-12-07

- FM27 Best XI: players keep their flank between the two line-ups (left stays left, right stays right); only wingers on the attacking-midfield line may swap. Choose Strict, Balanced (default) or Free, or set it per line, under Settings → Squad and analysis → Automatic line-up. Places you set by right-click are not restricted.
- When two line-ups are almost equal (up to 2 DWRS for the whole team, adjustable), the one with more players on their natural positions wins.
- Fixed: the DWRS allowance for shorter paths was saved as at most 1; values up to 20 now stick. The position familiarity preview in the settings is no longer cut off.
- Fixed: some FM27 saves could not be imported ("the save layout … differs from the known builds"). Players created during a career could hide the Unique ID of other players.

## 2.3.2 – 2026-12-06

- New interface languages: Simplified Chinese (简体中文, contributed by the community), French, Italian, Spanish and Russian. Choose them in the Language menu. French, Italian, Spanish and Russian were made with an AI tool and are not yet reviewed by native speakers; corrections are welcome as a Translation issue.
- Texts that are not translated yet show in English.
- Translating the app into more languages is now much easier: see [TRANSLATING.md](desktop/translations/TRANSLATING.md) or open a Translation issue.
- Game terms (attributes, positions, foot strength, personalities, playing time and more) now follow the official texts of each language version of the game.
- FM27 role names and abbreviations follow the interface language, worded as in that language version of the game (German: "Inverser Außenstürmer", "IAS"). Your tactics and settings stay as they are.
- Player values follow the interface language the same way: attributes, personality, foot strength, preferred foot and positions (German: "Erfolgshungrig", "Sehr stark", "V (Z)").
- Money can be shown in pounds, US dollars, euros, Swiss francs, Chinese yuan or Russian rubles (Language → Currency), converted with the game's own exchange rates. By default the currency matches the interface language. Stored values stay as they are.
- For FM27 the import now offers the save game first. HTML/CSV exports still work as before.
- HTML/CSV exports are read in every supported game language (English, German, French, Italian, Simplified Chinese, Russian, Spanish). The language is recognised from the column headers; it can also be set under Settings → Import.
- Optional update check, off by default: the app asks once whether it may look for new versions at startup. It only asks GitHub for the latest version number and sends no data about you or your saves.
- A new version shows as a hint with its changes and a download button that opens the release page. Nothing is installed automatically; a version can be skipped.
- Settings → Saves → Updates: switch the check on or off, include test versions, or check now.
- After an update the app shows what's new once, in the interface language. "Don't show again" switches this off (also under Settings → Saves → Updates); Help → What's new shows it at any time. The update hint shows the changes of the new version in the interface language too.
- FM27 Best XI: a player can stand in on a slot outside his positions in one of the two line-ups, so slots no longer stay empty just because nobody has both positions. The role is shown hatched when his value there is lowered.
- FM27 Best XI uses every player's familiarity with every position from the save (1–20, the coloured dots in the game). From 8 on he counts fully on a place, as FM27 match engine tests show no penalty from there; from 7 down to 5 his value drops a little, below 5 he does not play there. Adjustable under Settings → Squad and analysis. Exports without these values keep the factor 0.80.
- Hidden attributes (Consistency, Important Matches, Pressure, Professionalism, Temperament, Injury Proneness, Dirtiness, Versatility) can be read from an FM27 save on request: Settings → Import, off by default. DWRS rating profiles can then weight them; their weight stays 0 until you change it. Players without these values are rated as before.
- Players are also rated for roles they have not been assigned when the line-up needs them.
- FM27 Best XI: players of the B-Team can be moved by right-click too, like the starting XI.
- The DWRS allowance for shorter paths between the two line-ups now goes up to 20 (previously 1).
- Combined view: a place that is free with and without the ball shows as one box, and free places no longer draw connecting lines.
- FM27 rating profile "DWRS FM27 · harvestgreen22" uses harvestgreen22's new measurements: attribute levels 1 to 20 (previously up to 18), matches against all 19 Premier League sides with their real tactics. Pace and Acceleration still count most; Work Rate counts less, Natural Fitness and Crossing no longer count, Decisions now does.
- Saves using this profile switch to the new data and recalculate once. Edited profiles keep your changes; "Restore original" gives the new data.

## 2.3.1 – 2026-11-20

- FM27 saves from game version 27.1 can be read again (the club table moved with the patch). Saves from 27.0 work as before.

## 2.3.0 – 2026-11-15

**DWRS rating profiles**

- Each save calculates with exactly one rating profile, shown in Settings → DWRS Rating. Profiles can be edited, saved as new, exported and imported.
- New FM27 profile "DWRS FM27 · harvestgreen22", based on harvestgreen22's attribute measurements (thank you!). Provisional: values can change after their re-test with the full game. New FM27 saves use it automatically.
- FM27 goalkeepers get their own weights from our own analysis of FM27 match statistics, plus a 20 % goalkeeper role share.
- Optional role share: part of the rating comes from the role's key and preferable attributes (33 % in the FM27 profile).
- FM24 keeps the familiar calculation ("DWRS Classic"). Existing saves keep their numbers and ask once whether to switch; your own changed weights become a personal profile.
- Missing attributes no longer count as zero: they are left out. Below 70 % known weight there is no rating.
- Curve profiles show DWRS with one decimal; Classic stays whole numbers.
- Switching the profile recalculates once and marks it in the history; development does not count it as progress.
- New settings page "DWRS colouring": the original rainbow stays the default; more schemes (e.g. Rarity), own colours, thresholds and soft borders.

**FM27 save as the main way in**

- New save asks for the save file first (exports stay optional) and can follow it live; the welcome assistant offers following the save; the Overview shows whether the save is followed, and a large export suggests the save once.
- Attribute masking no longer leaves players out: everyone with a club is read in. Players you have not scouted (enough) show every attribute as a range, 2-4 points with prior knowledge and 4-7 without scouting.
- When the game renames clubs, your club and second team follow automatically instead of showing an empty squad.

**More**

- Training: your own training profile per save (bands, age windows, weights), importable and exportable as JSON.
- Leagues without a squad list (e.g. Bundesliga): mark a player as "Not registered"; Best XI and the Overview leave him out.
- Overview: colour positional strength by level or by comparison with the squad; the squad comparison uses grey for the median, a legend and the distance in the tooltip.
- DWRS development chart: the hover panel stays open, and the in-game date replaces "−1/−2".
- Personalities: a save only shows and edits the classification of its own FM version.
- Large saves: saving ratings is about twice as fast, the database about two thirds smaller, and the progress dialog shows the saving step instead of sitting at 98 %.
- No web links inside the app; sources are linked in the README.
- Fixed: settings explanations were cut off; the default colour preset showed in German in the English UI.
- Player databases migrate to schema 19; 2.2.3 cannot open the upgraded database. A backup is made first.

## 2.2.3 – 2026-11-09

**Best XI and tactics (FM27)**
- New tactical views: Combined, In Possession, Out of Possession or Both, on Best XI and Overview.
- Starting XI and B-Team side by side when there is room. Player portraits also in Combined.
- Smarter position assignment across both phases. Your central-side preferences come first, pinned players stay put.
- Manual swaps now move a player in both phases.
- Missing starter: see who comes in and who moves.
- Overview: positional strength shows each starter's rating and what the XI loses without him.

**FM27 save import**
- Natural positions and personality are imported for fully known players. Your manual choices win.
- A damaged scouting block is ignored completely.
- An older save imported later no longer overwrites newer player history.

**Squad Registration (LaLiga)**
- Mark players where the minimum wage does not apply (e.g. loans).
- EU players aged 18 or younger need no slot (U18 EU) instead of the U21 rule.
- Suggested list with a wage budget is much faster.

**Settings and other**
- Personality categories can be edited separately for FM24 and FM27.
- Talent Score handles hidden attributes better.
- New save with copied settings no longer takes over the old live save, logo or flag.
- Faster save switching and scouting filters.
- Fixed a crash when switching saves with the Squad Matrix open.
- Databases are upgraded. Back them up before going back to an older version.

## 2.2.2 – 2026-11-07

- Squad Registration: wage budget and minimum wage now only appear for LaLiga. Other leagues have no such rule.
- Squad Registration: mark players as non-EU. Only shown where the league limits them (LaLiga 3, Swiss Super League 10). The suggested list respects the limit.
- Squad Registration: mark a player as "cannot be registered", separately for league and European competitions. He is never suggested.
- Best XI (Swiss Super League): at most 5 non-EU players in the starting XI, with a warning if there are more.
- Squad Registration: for leagues without a squad list (Bundesliga, Ligue 1, Austria) the page explains why there is nothing to suggest. Ligue 1 also mentions its non-EU limit.
- Release notes are now in English.
- Settings redesigned: a section list on the left, short pages with clear cards, explanations folded away. All options are still there.
- In English the Squad List page is now called Squad Registration.

## 2.2.1 – 2026-11-06

- Squad Registration (LaLiga): set a wage budget and a minimum wage (per week, month or year).
- The suggested list never picks players below the minimum wage and stays within the budget.
- With a budget, players with promised playing time come first. Your starting XI is never weakened.
- Counters, warnings and the wage column show where your selected list stands.

## 2.2.0 – 2026-11-06

- In-game date is saved with every import.
- Player history: monthly snapshots from FM27 saves, shown in the player profile.
- By default only your squad, shortlist and scouted players are tracked. Switch on "all players" if you want more.
- Season start can be set per save (default 1 July). Find it under Settings → Club.
- Overview: new tile with the in-game date and season.
- New player profile header: portrait (or club crest), club, market value, wage and average rating with change since last month.
- Player profile shows left and right foot strength.
- Comparison: no longer stays empty when a player's first role isn't in the tactic.

## 2.1.0 – 2026-11-06

- Read FM27 save files directly (read-only), with attributes hidden just like in the game.
- Follow a running save live.
- Save profiles: settings, tactics and colours are kept per save.
- Welcome assistant after your first import.
- Tactic editor, plus two example tactics: Control Press and Counter Surge.
- Squad depth: see who replaces whom when a player is out.
- Bridge search: find players who cover two positions.
- Club header with crest, colour presets and an optional graphics folder for portraits and crests.
- Reworked start screen.
- Role lists: switch between in possession and out of possession.
- Scouting: choose which columns to show.
- Squad menu in the player profile, right-click menu on transfer targets.
- Fixed: the app no longer freezes after importing.
- Many smaller fixes.

## 2.0.4 – 2026-11-02

- FM27 roles are now complete everywhere: in and out of possession (scouting, matrix, comparison, overview, training).
- Roles are labelled the same way everywhere: -IP (in possession) and -OOP (out of possession).
- Player profile: all roles as tiles, with a filter for in / out of possession.
- Comparison: shows each player's best four roles, the rest in a tooltip.
- Transfer advice and gap analysis respect your manual line-up changes.

## 2.0.3 – 2026-11-01

- Default tactic: DLF instead of CFD up front. New FM27 tactic file included.

## 2.0.2 – 2026-11-01

- Default tactic: DLP instead of BBP on the left of defensive midfield. New FM27 tactic file included.

## 2.0.1 – 2026-11-01

- New default tactic: 4-2-3-1 Bavarian Blitz.
- The default tactic is included as an FM27 tactic file. Install it from the installer or from Settings.

## 2.0.0 – 2026-11-01

- Football Manager 2027 support.
- Import FM27 data via FM View Exporter.
- Two line-ups per tactic: in possession and out of possession.
- New pitch view and tactic editor.
- Squad registration rules for 11 FM27 leagues.
- FM27 views included.
- New look, new logo.

## 1.6.2 – 2026-10-21

- New About dialog (Help → About) with version, licence and support info.
- "Copy system info" button for bug reports.
- Version shown at the bottom of the sidebar.

## 1.6.1 – 2026-10-21

- Player tables: long text columns (club, position, personality) are shortened so role columns stay visible. Full text in the tooltip.

## 1.6.0 – 2026-10-18

- Import CSV files, not just HTML.
- Clear message when columns are missing in an import.
- Linux version (AppImage).
- Best XI: DL/DR now need position D (L)/D (R), like in the game. Pure wing-backs only play WBL/WBR.

## 1.5.0 – 2026-10-11

- New sidebar: pages grouped, with tabs on top. Fewer entries, easier to find.

## 1.4.x – 2026-09-29 to 2026-10-11

- Squad registration assistant: builds a full, rule-compliant squad list for the Premier League and UEFA (List A and B), Bundesliga selectable.
- Tick who you actually registered. Best XI then uses that list per competition.
- U21 status ends at 22. Changes since your last save are shown.
- Best XI and B team are now provably optimal (Hungarian method).
- Long-term injured players can be taken out of the Best XI. The squad rebalances.
- Transfer advice: gap analysis shows where buying really pays off.
- Squad matrix: tabs for Scouting and My squad, attribute thresholds, difference to your best own player.
- DWRS development: based on imports instead of dates, ranking with history, role taken from your favourite tactic's Best XI.
- Goalkeeper DWRS fixed and re-weighted from real match statistics.
- Only full exports age players. Outdated players are hidden.
- Name columns sort by surname, like in the game.
- Charts readable in night mode.
- Tables no longer cut off the longest text in a column.
- Save profiles per FM version (preparation for FM27).

## 1.3.x – 2026-08-03 to 2026-09-29

- English translation for the free agent and nationality filters.
- National team mode: upload national flags.
- Nomination assistant for your national squad.
- Training advice per player and a training plan page, based on training methods.
- Data freshness tracking. Retired players are detected and left out of all suggestions.
- Back, forward and home navigation on every page.
- Much faster import and DWRS recalculation. The app freezes less.
- Search in tables ignores umlauts. CSV export works with German Excel. £ and $ market values supported.
- Home-grown, club-grown and U21 status can be edited, with a setting for the rule set.
